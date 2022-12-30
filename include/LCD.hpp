#ifndef TRAFFIC_LCD_HPP
#define TRAFFIC_LCD_HPP

#include <Arduino.h>

namespace Traffic
{
    class LCD
    {
    public:
        struct Resolution
        {
            Resolution() = delete;

            static constexpr size_t X = 20;
            static constexpr size_t Y = 4;
        };
        
        LCD() = delete;

        static auto Start() -> void;
        static auto Clear() -> void;
        static auto SetBufferAt(const size_t& t_x, const size_t& t_y, const uint8_t& t_value) -> void;
        static auto Draw() -> void;
    };
}

#endif
