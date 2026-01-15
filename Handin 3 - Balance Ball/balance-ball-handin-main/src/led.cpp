#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <thread>
#include <iostream>
#include "broker.hpp"
#include "button.hpp"
#include "led.hpp"

Led::Led(std::string path_name)
{
    // open file descriptor and do error handling
    fd = open(path_name.c_str(), O_WRONLY);
    if (fd == -1)
    {
        return;
    }
}

Led::~Led()
{
    // close file descriptor and do error handling
    if (fd >= 0)
    {
        close(fd);
        return;
    }
}

void Led::onMessage(const Message &msg)
{
    // make out onmessage for led, turning on the led if the ball is outside of the screen.
    if (msg.topic.compare("boundary") == 0)
    {
        int content = std::stoi(msg.data);
        if (content == 1)
        {
            on();
        }
        else
        {
            off();
        }
    }
}

void Led::on()
{
    // turnign on LED
    const char *buffer = "1";
    ssize_t bytesWritten = write(fd, buffer, strlen(buffer));
    if (bytesWritten == -1)
    {
        close(fd);
        return;
    }
}

void Led::off()
{
    // turnign off LED
    const char *buffer = "0";
    ssize_t bytesWritten = write(fd, buffer, strlen(buffer));
    if (bytesWritten == -1)
    {
        close(fd);
        return;
    }
}
