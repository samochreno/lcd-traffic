#ifndef TRAFFIC_COMPONENT_HPP
#define TRAFFIC_COMPONENT_HPP

namespace Traffic
{
    class Scene;

    class IComponent
    {
    public:
        virtual ~IComponent() = default;

        virtual auto OnUpdate(Scene& t_scene) -> void {}
        virtual auto OnUpdateLate(Scene& t_scene) -> void {}
    };
}

#endif
