#pragma once
#include "message.hpp"

class Button
{
private:
    bool isActive;
    int fd;
    int gpio;

    //my added thing
    int value_;

public:
    explicit Button(std::string path_name, int gpio);
    ~Button();
    void ButtonThread();
};
