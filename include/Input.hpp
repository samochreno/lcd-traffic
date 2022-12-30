#ifndef TRAFFIC_INPUT_HPP
#define TRAFFIC_INPUT_HPP

namespace Traffic
{
    class Input
    {
    public:
        Input() = delete;

        static auto Start() -> void;
        static auto Update() -> void;

        static auto Up() -> bool;
        static auto Down() -> bool;
        static auto Left() -> bool;
        static auto Right() -> bool;

        struct OnDown
        {
            OnDown() = delete;

            static auto Up() -> bool;
            static auto Down() -> bool;
            static auto Left() -> bool;
            static auto Right() -> bool;
        };
    };
}

#endif
