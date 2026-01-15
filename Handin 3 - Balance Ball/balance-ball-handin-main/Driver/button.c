// button.c
#include <linux/module.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/gpio/consumer.h>
#include <linux/wait.h>
#include <linux/interrupt.h>

#define DRIVER_NAME "mygpio" // Must start with "my"
#define DEVICE_NAME "but0"   // Name of specific device

static dev_t dev_num;
static struct cdev gpio_cdev;
static struct class *gpio_class;
static struct gpio_desc *gpio_btn;
static struct gpio_desc *gpio_led;

static int flag = 0;
static DECLARE_WAIT_QUEUE_HEAD(wq);

#define BNT2 577
#define BNT3 576
#define LED0 597

static irqreturn_t my_isr(int, void *)
{
    flag = 1;
    wake_up(&wq);
    printk(KERN_ALERT "In ISR \n");
    return IRQ_HANDLED;
}

static ssize_t gpio_read(struct file *file, char __user *buf, size_t len, loff_t *off)
{

    // int gpiod_get_value(const struct gpio_desc *desc)
    // int gpiod_set_value(struct gpio_desc *desc, int value)

    char kbuf[16]; // Buffer allocated in kernel
    int value;
    wait_event_interruptible(wq, flag == 1); // Wait until woken up...
    // If flag == 1 then continue...
    flag = 0;

    // Set value (Hardcoded)
    // value = 23;
    int minor = iminor(file->f_inode);
    switch (minor)
    {
    case 0:
        value = gpiod_get_value(gpio_btn);
        break;
    case 1:
        value = gpiod_get_value(gpio_led);
        break;
    default:
        break;
    }

    // Format string
    int n = snprintf(kbuf, sizeof(kbuf), "%d\n", value);

    // Copy string to user space
    if (copy_to_user(buf, kbuf, n))
        return -EFAULT;

    return n; // Return length of string
}
static ssize_t gpio_write(struct file *file, const char __user *buf, size_t len, loff_t *off)
{
    char kbuf[16];
    int value;
    int minor = iminor(file->f_inode);

    // Return error if data written is bigger than kernel buffer
    if (len >= sizeof(kbuf - 1))
        return -EINVAL;

    // Copy data from user space to kernel space
    if (copy_from_user(kbuf, buf, len))
        return -EFAULT;

    // Append a zero-termination to ascii buffer (C-string)
    kbuf[len] = '\0';

    // Convert string to int value (aut base)
    if (kstrtoint(kbuf, 0, &value))
        return -EINVAL;

    // Use value for something...
    printk(KERN_INFO "Recieved %d from user_space\n", value);

    switch (minor)
    {
    case 0:
        break;
    case 1:
        gpiod_set_value(gpio_led, value);
        break;
    default:

        break;
    }

    // Return that written length = requested write length => Everything ok
    return len;
}

// old write
//  static ssize_t gpio_write(struct file *file, const char __user *buf, size_t len, loff_t *off)
//  {
//      char kbuf[16];
//      int value;
//      // Return error if data written is bigger than kernel buffer
//      if (len >= sizeof(kbuf-1))
//          return -EINVAL;
//      // Copy data from user space to kernel space
//      if (copy_from_user(kbuf, buf, len))
//          return -EFAULT;
//      // Append a zero-termination to ascii buffer (C-string)
//      kbuf[len] = '\0';
//      // Convert string to int value (aut base)
//      if (kstrtoint(kbuf, 0, &value))
//          return -EINVAL;
//      // Use value for something...
//      printk(KERN_INFO "Recieved %d from user_space\n", value);
//      int minor = iminor(file->f_inode);
//      gpiod_set_value(gpio_led, value);
//      int gpiod_get_direction(struct gpio_desc *desc)
//      // Return that written length = requested write length => Everything ok
//      return len;
//  }

// Define which file functions to use for file operations
static struct file_operations gpio_fops = {
    .owner = THIS_MODULE,
    .read = gpio_read,
    .write = gpio_write,
};

/* Button init
   This is boiler-plate code for a character driver.
   It allocates an available Major number and
   reserves minor numbers 0-255.
   Creates a class and one device for minor number 0
*/
static int gpio_init(void)
{
    int ret = 0;

    gpio_led = gpio_to_desc(LED0);
    if (!gpio_led)
    {
        pr_err("Failed to allocate GPIO %d\n", LED0);
        return -ENODEV; // failed to get the GPIO
    }

    ret = gpiod_direction_output(gpio_led, 0);

    // allocation
    gpio_btn = gpio_to_desc(BNT2);
    if (!gpio_btn)
    {
        pr_err("Failed to allocate GPIO %d\n", BNT2);
        return -ENODEV; // failed to get the GPIO
    }

    gpio_btn = gpio_to_desc(BNT3);
    if (!gpio_btn)
    {
        pr_err("Failed to allocate GPIO %d\n", BNT3);
        return -ENODEV; // failed to get the GPIO
    }

    ret = gpiod_direction_input(gpio_btn);

    // Request an available Major number and Minor numbers [0..255]
    ret = alloc_chrdev_region(&dev_num, 0, 255, DRIVER_NAME);
    if (ret)
        return ret;

    // Initialize and add Character Driver that uses fileoperations in
    cdev_init(&gpio_cdev, &gpio_fops);
    ret = cdev_add(&gpio_cdev, dev_num, 255);
    if (ret)
        goto unregister_region;

    // Create a class in /sys/class (needed for devices)
    gpio_class = class_create(DRIVER_NAME);
    if (IS_ERR(gpio_class))
    {
        ret = PTR_ERR(gpio_class);
        goto del_cdev;
    }

    // Create a device:
    // Major = the one allocated with `alloc_chrdev_region`
    // Minor = 0
    // Name = <DRIVER_NAME>-<DEVICE_NAME> eg /dev/mygpio-but0
    device_create(gpio_class, NULL, MKDEV(MAJOR(dev_num), MINOR(0)), NULL, "%s-%s", DRIVER_NAME, DEVICE_NAME);
    device_create(gpio_class, NULL, MKDEV(MAJOR(dev_num), MINOR(1)), NULL, "%s-%s", DRIVER_NAME, "led");

    ret = request_irq(gpiod_to_irq(gpio_btn), my_isr, IRQF_TRIGGER_FALLING,
                      "mygpio IRQ", NULL);

    printk(KERN_INFO "%s: loaded (major=%d)\n", DRIVER_NAME, MAJOR(dev_num));

    return 0;

    device_destroy(gpio_class, dev_num);
    class_destroy(gpio_class);
del_cdev:
    cdev_del(&gpio_cdev);
unregister_region:
    unregister_chrdev_region(dev_num, 255);

    return ret;
}

static void gpio_exit(void)
{
    // free_irq(gpiod_to_irq(mygpio), NULL);

    // Reverse-order cleanup!!!
    device_destroy(gpio_class, dev_num);
    device_destroy(gpio_class, dev_num + 1);
    class_destroy(gpio_class);
    cdev_del(&gpio_cdev);
    unregister_chrdev_region(dev_num, 255);
    printk(KERN_INFO "%s: unloaded\n", DRIVER_NAME);
}

module_init(gpio_init);
module_exit(gpio_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Peter HM <phm@ece.au.dk>");
MODULE_DESCRIPTION("Minimal gpio char driver");
