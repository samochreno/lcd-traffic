#ifndef TRAFFIC_CONSTANT_HPP
#define TRAFFIC_CONSTANT_HPP

#include <Arduino.h>

namespace Traffic::Constant 
{
    namespace DrawOrder
    {
        constexpr uint8_t Road = 0;
        constexpr uint8_t RoadSpace = 1;
        constexpr uint8_t Vehicle = 2;
    }

    namespace Speed
    {
        constexpr float Car = 3.0f;
        constexpr float Enemy = 1.5f;
    }

    namespace CustomCharacter
    {
        static constexpr uint8_t Road = 0;

        static constexpr uint8_t All[][8] = {
            // 0 - Road.
            {
                B11111,
                B00000,
                B00000,
                B00000,
                B00000,
                B00000,
                B00000,
                B11111
            },
            // 1 - Vehicle::Car::Race::Back.
            {
                B00000,
                B11111,
                B11000,
                B11110,
                B11110,
                B11000,
                B11111,
                B00000
            },
            // 2 - Vehicle::Car::Race::Front.
            {
                B01000,
                B11110,
                B01101,
                B00111,
                B00111,
                B01101,
                B11110,
                B01000
            },
            // 3 - Vehicle::Car::Normal::Back.
            {
                B00000,
                B00111,
                B01100,
                B01011,
                B01011,
                B01100,
                B00111,
                B00000
            },
            // 4 - Vehicle::Car::Normal::Front.
            {
                B10000,
                B11100,
                B11010,
                B01110,
                B01110,
                B11010,
                B11100,
                B10000
            },
            // 5 - Vehicle::Truck::Back.
            {
                B00000,
                B11111,
                B11111,
                B11111,
                B11111,
                B11111,
                B11111,
                B00000
            },
            // 6 - Vehicle::Truck::Middle.
            {
                B10001,
                B10111,
                B11111,
                B10111,
                B10111,
                B11111,
                B10111,
                B10001
            },
            // 7 - Vehicle::Truck::Front.
            {
                B00000,
                B11110,
                B01101,
                B00111,
                B00111,
                B01101,
                B11110,
                B00000
            },
        };
    }

    constexpr float TimescaleMultiplierPerS = 0.1f;
}

#endif
