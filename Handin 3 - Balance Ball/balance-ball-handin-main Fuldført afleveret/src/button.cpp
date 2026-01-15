#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <thread>
#include <iostream>
#include "broker.hpp"
#include "button.hpp"

char buffer[1024];
Button::Button(std::string path_name, int gpio) : gpio(gpio)
{
  
    fd = open(path_name.c_str(), O_RDONLY);
    if (fd == -1){
        return;
    }
    isActive = true;
    // open the file descriptor for out device node and do error handling
    // the arguemnt i open takes a cstring, therefor the pathname is converted with s_str().
}

Button::~Button()
{
    isActive = false;
    
    if (fd >= 0){
        close(fd);
        return;
    }
    // we close file descriptor
}

void Button::ButtonThread()
{
    while (isActive)
    {
        // run at a fixed intervall
        std::this_thread::sleep_for(std::chrono::milliseconds(200));

        /*
         * TODO:
         * Read value from button device node (Posix)
         * Encode value to message data string
         * Create a message
         * Publish the message
         */
        // 1. Read the button value using Posix read().
        char buffer[1];
        ssize_t bytesRead = read(fd, buffer, sizeof(buffer));
        if(bytesRead == -1){
            close(fd);
            return;
        }

        // Create a Button message, with topic btn and data encoded with Message::encodeButtonData().
        // Use the value read from the gpio.
        
        std::string message = Message::encodeButtonData(gpio, std::stoi(buffer));
        // Publish the button message to the Broker.
        //broker publish takes a unique_ptr therefor we need to make the message a uniqueptr with make_unique.
        std::unique_ptr<Message> msg = std::make_unique<Message>("btn",std::move(message));
        //publish
        Broker::getInstance().publish(std::move(msg));
        //works.
    }
}
