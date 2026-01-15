#include "buttons.hpp"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <thread>
#include <linux/gpio.h>
#include <iostream>

#include <iostream>

// Define path to GPIO chip device
#define GPIO_CHIP_PATH "/dev/gpiochip0"

// Define GPIO lines
#define GPIO_BTN_A 27
#define GPIO_BTN_B 22

#define GPIO_BTN_UP 12
#define GPIO_BTN_DOWN 16
#define GPIO_BTN_LEFT 5
#define GPIO_BTN_RIGHT 6

/* Buttons Layout
 *                     0
 * 5  4              3   2
 *                     1
 */

/* GPIOs
 *                     12
 * 27  22            5    6
 *                     16
 */

/* Buttons are ACTIVE LOW */

Buttons::Buttons(GameState *game) : game(game)
{
    /* TODO: Request GPIO inputs
     * 1) Open gpio device
     * 2) Request inputs (IOCTL)
     */
    // Open gpiochip0 as read-only device
    chip_fd = open(GPIO_CHIP_PATH, O_RDONLY);

    if (chip_fd < 0)
    {
        perror("open");
        return;
    }

    // Polulate structure to be safe
    memset(&req_in, 0, sizeof(req_in));

    // Specify GPIO lines we want to access
    req_in.lineoffsets[0] = GPIO_BTN_A;
    req_in.lineoffsets[1] = GPIO_BTN_B;
    req_in.lineoffsets[2] = GPIO_BTN_UP;
    req_in.lineoffsets[3] = GPIO_BTN_DOWN;
    req_in.lineoffsets[4] = GPIO_BTN_LEFT;
    req_in.lineoffsets[5] = GPIO_BTN_RIGHT;
    // Access all lines as inputs
    req_in.flags = GPIOHANDLE_REQUEST_INPUT;
    // Number of lines we want to access
    req_in.lines = 6;
    // Set a name to be shown when gpioinfo is called
    strcpy(req_in.consumer_label, "GPIO read example");

    // Use ioctl to get GPIO line handle from kernel
    int ret_val = ioctl(chip_fd,
                        GPIO_GET_LINEHANDLE_IOCTL,
                        &req_in);
    if (ret_val < 0)
    {
        perror("ioctl");
        close(chip_fd);
        return;
    }
}

Buttons::~Buttons()
{
    if (req_in.fd >= 0)
    {
        close(req_in.fd);
        return;
    }

    // Close GPIO chip device
    if (chip_fd >= 0)
    {
        close(chip_fd);
        return;
    }
}

Vec2 Buttons::readMoveButtons()
{
    int x = 0;
    int y = 0;
    // button up
    if (data_in.values[2] == 0)
    {
        y--;
    }
    // button down
    if (data_in.values[3] == 0)
    {
        y++;
    }
    // button left
    if (data_in.values[4] == 0)
    {
        x--;
    }
    // button right

    if (data_in.values[5] == 0)
    {
        x++;
    }
    return {x, y};
}

class EdgeDetector
{
private:
    int lastValue = 1;

public:
    EdgeDetector(int initialValue) : lastValue(initialValue) {};
    bool valueChanged(int value)
    {
        bool falling = (value != lastValue && value == 0);
        lastValue = value;
        return falling;
    }
};

void Buttons::buttonsThread()
{
    // run at a fixed intervall
    std::this_thread::sleep_for(std::chrono::milliseconds(25));

    // egde detectors
    EdgeDetector pauseDetector(1);
    EdgeDetector shotDetector(1);

    while (game->running)
    {

        readGPIOs();

        // for (int i = 0; i < 6; ++i)
        // {
        //     if (data_in.values[i] == 0)
        //     {
        //         std::cout << "Button " << i << " pressed\n";
        //     }
        // }
        if (shotDetector.valueChanged(data_in.values[1]))
        {
            game->shootButton_cv.notify_one();
        }
        if (pauseDetector.valueChanged(data_in.values[0]))
        {
            std::lock_guard<std::mutex> lock(game->gameMutex);
            game->pause = !game->pause;
        }
    }
}

void Buttons::readGPIOs()
{
    /* TODO: Read GPIOs
     * 1) Update input data buffer with current GPIO state
     */
    int ret_val = ioctl(req_in.fd, GPIOHANDLE_GET_LINE_VALUES_IOCTL, &data_in);
    if (ret_val < 0)
    {
        perror("ioctl");
        close(req_in.fd);
        close(chip_fd);
        return;
    }
}