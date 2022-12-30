#ifndef TRAFFIC_APPLICATION_HPP
#define TRAFFIC_APPLICATION_HPP

namespace Traffic
{
    class Application
    {
    public:
        Application() = delete;

        static auto Start() -> void;
        static auto Update() -> void;

        struct SwitchToScene
        {
            SwitchToScene() = delete;

            static auto Menu() -> void;
            static auto Game() -> void;
            static auto GameOver() -> void;
        };
    };
}

#endif
