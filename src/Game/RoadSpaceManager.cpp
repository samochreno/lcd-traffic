#include "Game/RoadSpaceManager.hpp"

#include <Arduino.h>

#include "Game/RoadSpace.hpp"
#include "Scene.hpp"
#include "Camera.hpp"
#include "Buffer.hpp"
#include "Maths.hpp"

namespace Traffic::Game
{
    RoadSpaceGroup::RoadSpaceGroup(Scene& t_scene, const float& t_positionX)
        : m_PositionX{ t_positionX }
    {
        for (size_t i = 0; i < Camera::Resolution::Y; i++)
        {
            constexpr float baseY = 0.0f - Camera::Resolution::Y / 2.0f + 0.5f;
            auto* const roadSpace = new Game::RoadSpace(Vec2<float>{ t_positionX, baseY + i });
            t_scene.AddComponent(roadSpace);
            t_scene.AddRenderable(roadSpace);
            m_RoadSpaces[i] = roadSpace;
        }
    }

    auto RoadSpaceGroup::AddPositionX(const float &t_value) -> void
    {
        m_PositionX += t_value;

        for (size_t i = 0; i < Camera::Resolution::Y; i++) 
        {
            m_RoadSpaces[i]->SetPositionX(m_PositionX);
        }
    }

    auto RoadSpaceGroup::IsOnScreen(Scene &t_scene) const -> bool
    {
        return AABB<float>::DoIntersect(
            t_scene.GetCamera().GetAABB(),
            AABB<float>
            { 
                Vec2<float>{ m_PositionX, 0.0f }, 
                Vec2<float>{ 1.0f, Camera::Resolution::Y } 
            }
        );
    }

    RoadSpaceManager::RoadSpaceManager(Scene& t_scene)
    {
        for (size_t i = 0; i < GroupCount; i++)
        {
            m_Groups.Add(RoadSpaceGroup
            { 
                t_scene, 
                i * Rate - (Camera::Resolution::X / 2.0f) 
            });
        }
    }

    auto RoadSpaceManager::OnUpdateLate(Scene &t_scene) -> void
    {
        while (!m_Groups.At(MostLeftGroupIndex).IsOnScreen(t_scene)) 
        {
            Serial.println("Loop.");

            m_Groups.At(MostLeftGroupIndex).AddPositionX(Rate * GroupCount);
            MostLeftGroupIndex++;
            MostLeftGroupIndex %= GroupCount;
        }
    }
}
