#include "LCD.hpp"

#include <Arduino.h>
#include <LiquidCrystal_I2C.h>

#include "Constant.hpp"

namespace Traffic
{
    static LiquidCrystal_I2C Display{ 0x27, LCD::Resolution::X, LCD::Resolution::Y };

    static uint8_t Buffer[LCD::Resolution::X][LCD::Resolution::Y];

    auto LCD::Start() -> void
    {
        Display.init();
        Display.backlight();

        for (size_t i = 0; i < 8; i++)
        {
            Display.createChar(i, const_cast<uint8_t*>(Constant::CustomCharacter::All[i]));
        }
    }

    auto LCD::Clear() -> void
    {
        for (size_t y = 0; y < Resolution::Y; y++)
        {
            for (size_t x = 0; x < Resolution::X; x++) 
            {
                Buffer[x][y] = static_cast<uint8_t>(' ');
            }
        }
    }

    auto LCD::SetBufferAt(const size_t &t_x, const size_t &t_y, const uint8_t &t_value) -> void
    {
        Buffer[t_x][t_y] = t_value;
    }

    auto LCD::Draw() -> void
    {
        Buffer[0][0] = 219;
        Buffer[1][0] = 220;

        for (size_t y = 0; y < Resolution::Y; y++)
        {
            for (size_t x = 0; x < Resolution::X; x++)
            {
                Display.setCursor(x, Resolution::Y - 1 - y);
                Display.write(Buffer[x][y]);
            }
        }
    }
}
