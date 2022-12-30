#include "Camera.hpp"

#include <Arduino.h>

#include "LCD.hpp"
#include "Scene.hpp"
#include "Vec2.hpp"
#include "Maths.hpp"

namespace Traffic
{
    Camera::Camera(Scene &t_scene)
        : m_Scene{ t_scene }
    {
    }

    auto Camera::Start() -> void
    {
        LCD::Start();
    }

    auto Camera::FrameBegin() -> void
    {
        LCD::Clear();
    }

    auto Camera::FrameEnd() -> void
    {
        const auto renderableBuffer = m_Scene.GetRenderableBuffer();

        const AABB<float> cameraAABB
        { 
            Vec2<float>{}, 
            Vec2<float>{ static_cast<float>(Resolution::X), static_cast<float>(Resolution::Y) } 
        };

        for (size_t i = 0; i < renderableBuffer.GetCount(); i++)
        {
            auto* const renderable = renderableBuffer.At(i);
            const auto string = renderable->GetVisualString();
            const auto position = renderable->GetVisualPosition() - m_Position; 

            const bool isStringLengthEven = string.Length % 2 == 0;
            const Vec2<float> roundedPosition
            {
                isStringLengthEven ? Math::Round(position.X) : (Math::Round(position.X - 0.5f) + 0.5f),
                Math::Round(position.Y - 0.5f) + 0.5f
            };

            const AABB<float> renderableAABB
            { 
                roundedPosition, 
                Vec2<float>{ static_cast<float>(string.Length), 1.0f } 
            };

            if (!AABB<float>::DoIntersect(cameraAABB, renderableAABB))
                continue;

            const int16_t finalPositionY = Math::FloorToInt<int16_t>(roundedPosition.Y);
            const int16_t finalPositionXBase = Math::FloorToInt<int16_t>(roundedPosition.X - (string.Length / 2.0f));
            for (size_t j = 0; j < string.Length; j++)
            {
                const int16_t finalPositionX = finalPositionXBase + j;

                constexpr int16_t HalfResolutionX = static_cast<int16_t>(Resolution::X / 2);
                constexpr int16_t HalfResolutionY = static_cast<int16_t>(Resolution::Y / 2);

                const Vec2<int16_t> displayPosition
                { 
                    finalPositionX + HalfResolutionX, 
                    finalPositionY + HalfResolutionY 
                };

                if (
                    (displayPosition.X < 0) ||
                    (displayPosition.X >= static_cast<int16_t>(Resolution::X))
                    )
                    continue;

                LCD::SetBufferAt(
                    displayPosition.X, 
                    displayPosition.Y, 
                    string.String[j]
                    );
            }

        }

        LCD::Draw();
    }

    auto Camera::GetAABB() const -> AABB<float>
    {
        return AABB<float>
        { 
            m_Position, 
            Vec2<float>{ Resolution::X, Resolution::Y } 
        };
    }
}
