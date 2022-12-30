#ifndef TRAFFIC_GAME_ROADSPACEMANAGER_HPP
#define TRAFFIC_GAME_ROADSPACEMANAGER_HPP

#include <Arduino.h>

#include "Component.hpp"
#include "Buffer.hpp"
#include "Game/RoadSpace.hpp"
#include "Camera.hpp"

namespace Traffic::Game
{
    class RoadSpaceGroup
    {
    public:
        RoadSpaceGroup() = default;
        RoadSpaceGroup(Scene& t_scene, const float& t_positionX);

        auto AddPositionX(const float& t_value) -> void;
        auto IsOnScreen(Scene& t_scene) const -> bool;

    private:
        float m_PositionX{};
        RoadSpace* m_RoadSpaces[Camera::Resolution::Y];
    };

    class RoadSpaceManager : public virtual IComponent
    {
    public:
        static constexpr size_t Rate = 6; 
        static constexpr size_t GroupCount = Camera::Resolution::X / static_cast<float>(Rate) + 1;

        RoadSpaceManager(Scene& t_scene);
        virtual ~RoadSpaceManager() = default;

        auto OnUpdateLate(Scene& t_scene) -> void override; 

    private:
        size_t MostLeftGroupIndex = 0; 
        Buffer<RoadSpaceGroup, GroupCount> m_Groups{};
    };
}

#endif
