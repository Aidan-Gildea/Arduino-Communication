#include <Arduino.h>
#define MAX_LENGTH 4
#define address 0
enum class CommandType
{
    RGBLED = 42,
    NEOPIXEL = 43
};

enum class COLOR
{
    RED,
    GREEN,
    BLUE
};

struct Command 
{
    byte id;
    CommandType commandType;
    byte length;
    byte data[MAX_LENGTH];

    short delay;
};

Command commands[8]
{
    {0, CommandType::RGBLED, 2, {(byte)COLOR::RED, 255}, 500},
    {0, CommandType::RGBLED, 2, {(byte)COLOR::GREEN, 255}, 500},
    {0, CommandType::RGBLED, 2, {(byte)COLOR::BLUE, 255}, 500},
    {0, CommandType::NEOPIXEL, 1, {(byte)COLOR::RED}, 500},
    {1, CommandType::NEOPIXEL, 1, {(byte)COLOR::GREEN}, 500},
    {0, CommandType::NEOPIXEL, 1, {(byte)COLOR::BLUE}, 500},
    {1, CommandType::NEOPIXEL, 1, {(byte)COLOR::BLUE}, 500},
    {0, CommandType::NEOPIXEL, 4, {1, 255, 255, 0}, 500} // No data command
};