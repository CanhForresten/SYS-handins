#include <thread>
#include <iostream>
#include "display.hpp"
#include "bitmaps.hpp"
#include "message.hpp"
#include "broker.hpp"
#include "game_control.hpp"
#include "game_state.hpp"

static const int ballCenterPosX = 64;
static const int ballCenterPosY = 16;

GameControl::GameControl(Display &display) : display(&display)
{
    gameState.ball_x = ballCenterPosX;
    gameState.ball_y = ballCenterPosY;
    gameState.score = 0;
    display.drawDisplay(gameState);
}

void GameControl::handleAccelerometer(const std::string &data)
{
    // we define the speed, and the locations variables for out game.
    // we then decode the accelerometer data and assign out xyz doubles to the data.

    double x, y, z;
    Message::decodeAccelerometerData(data, &x, &y, &z);

    const int speed = 5;
    // Hysteresis to get around unwanted movement when laying still.
    double hys = 0.25;

    // update ball position from givin accelormeter data.
    if (y > hys)
    {
        gameState.ball_x -= speed;
    }
    if (y < -hys)
    {
        gameState.ball_x += speed;
    }
    if (x > hys)
    {
        gameState.ball_y -= speed;
    }
    if (x < -hys)
    {
        gameState.ball_y += speed;
    }

    // bool for is inside screen, so we get around long if statements
    bool ballInFrame =
        gameState.ball_x >= 0 && gameState.ball_x <= 127 &&
        gameState.ball_y >= 0 && gameState.ball_y <= 31;

    // give points if inside the screen
    if ((std::abs(x) > hys || std::abs(y) > hys) && ballInFrame)
    {
        gameState.score += ((std::abs(x) + std::abs(y)) * 100);
    }
    // we make a message, set to 1 or 0, when inside and outside the screen.
    std::string message;
    if (!ballInFrame)
    {
        message = "1";
    }
    else
    {
        message = "0";
    }
    // convoert message and publish boundary.
    std::unique_ptr<Message> msg = std::make_unique<Message>("boundary", std::move(message));
    Broker::getInstance().publish(std::move(msg));

    // display our updated infomation to gamestate
    display->drawDisplay(gameState);
}

void GameControl::handleButton(const std::string &data)
{

    // here we handle out button data, and make it so that when the button is pressed the ball centers and resets the gamescore.
    int gpio, value;
    Message::decodeButtonData(data, &gpio, &value);
    if (value == 0)
    {
        std::cout << "RESET" << std::endl;
        gameState.ball_x = ballCenterPosX;
        gameState.ball_y = ballCenterPosY;
        gameState.score = 0;
    }
}

void GameControl::handleBoundary(const std::string &data)
{
    // be handle boundary message so that if we recive a 1, meaning the ball is outside the screen, 1000 points i deducted form the score.
    int content = std::stoi(data);
    if (content == 1)
    {
        gameState.score -= 1000;
    }
}

void GameControl::onMessage(const Message &msg)
{

    // here we call out handle functions if a topic is == 0
    if (msg.topic.compare("accl") == 0)
    {
        handleAccelerometer(msg.data);
    }

    if (msg.topic.compare("btn") == 0)
    {
        handleButton(msg.data);
    }

    if (msg.topic.compare("boundary") == 0)
    {
        handleBoundary(msg.data);
    }
}