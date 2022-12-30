#ifndef TRAFFIC_SCENE_HPP
#define TRAFFIC_SCENE_HPP

#include <Arduino.h>

#include "Buffer.hpp"
#include "Component.hpp"
#include "Renderable.hpp"
#include "Collidable.hpp"
#include "Camera.hpp"

namespace Traffic
{
    namespace BufferSize
    {
        constexpr size_t Component = 32;
        constexpr size_t Renderable = 32;
        constexpr size_t Collidable = 16;
    }

    class Scene 
    {
    public:
        Scene();
        Scene(const Scene&) = delete;
        Scene(Scene&&) = delete;
        ~Scene();

        auto operator=(const Scene&) -> Scene& = delete; 
        auto operator=(Scene&&) -> Scene& = delete; 

        auto Reset() -> void;
        auto Update() -> void;

        auto GetCamera() -> Camera& { return m_Camera; }
        auto GetCamera() const -> const Camera& { return m_Camera; }

        auto GetDeltaTime() const -> const float& { return m_DeltaTime; }

        auto AddComponent(IComponent* const t_value) -> void; 
        auto AddRenderable(IRenderable* const t_value) -> void;
        auto AddCollidable(ICollidable* const t_value) -> void;

        auto GetComponentBuffer() const -> const Buffer<IComponent*, BufferSize::Component>& { return m_ComponentBuffer; }
        auto GetRenderableBuffer() const -> const Buffer<IRenderable*, BufferSize::Renderable>& { return m_RenderableBuffer; }
        auto GetCollidableBuffer() const -> const Buffer<ICollidable*, BufferSize::Collidable>& { return m_CollidableBuffer; }

    private:
        Camera m_Camera;

        unsigned long m_MillisLast{};
        float m_DeltaTime{};

        Buffer<IComponent*, BufferSize::Component> m_ComponentBuffer{};
        Buffer<IRenderable*, BufferSize::Renderable> m_RenderableBuffer{};
        Buffer<ICollidable*, BufferSize::Collidable> m_CollidableBuffer{};
    };
}

#endif
