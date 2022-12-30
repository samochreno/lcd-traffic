#include "Input.hpp"

#include <Arduino.h>

namespace Traffic
{
    namespace Pin 
    { 
        namespace Joystick 
        {
            static constexpr uint8_t X = A0;
            static constexpr uint8_t Y = A1;
        }
    }

    namespace LastFrame
    {
        static bool Up = false;
        static bool Down = false;
        static bool Left = false;
        static bool Right = false;
    }

    static float JoystickX = 0.0f;
    static float JoystickY = 0.0f;

    static float Tolerance = 0.2f;

    auto Input::Start() -> void
    {
        pinMode(Pin::Joystick::X, INPUT);
        pinMode(Pin::Joystick::Y, INPUT);
    }

    auto Input::Update() -> void
    {
        LastFrame::Up       = Input::Up();
        LastFrame::Down     = Input::Down();
        LastFrame::Left     = Input::Left();
        LastFrame::Right    = Input::Right();

        JoystickX = (1.0 - analogRead(Pin::Joystick::X) / 1023.0 - 0.5) * 2.0;
        JoystickY =       (analogRead(Pin::Joystick::Y) / 1023.0 - 0.5) * 2.0;
    }

    auto Input::Up() -> bool
    {
        return JoystickY > Tolerance;
    }

    auto Input::Down() -> bool
    {
        return JoystickY < -Tolerance;
    }

    auto Input::Left() -> bool
    {
        return JoystickX < -Tolerance;
    }

    auto Input::Right() -> bool
    {
        return JoystickX > Tolerance;
    }

    auto Input::OnDown::Up() -> bool
    {
        return !LastFrame::Up && Input::Up();
    }

    auto Input::OnDown::Down() -> bool
    {
        return !LastFrame::Down && Input::Down();
    }

    auto Input::OnDown::Left() -> bool
    {
        return !LastFrame::Left && Input::Left();
    }

    auto Input::OnDown::Right() -> bool
    {
        return !LastFrame::Right && Input::Right();
    }
}
