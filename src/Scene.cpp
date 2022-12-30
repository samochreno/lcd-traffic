#include "Scene.hpp"
     
#include <Arduino.h>
#include <new.h>

namespace Traffic
{
    static Scene Current{};

    Scene::Scene()
        : m_Camera{ *this }, m_MillisLast{ millis() }
    {
    }

    Scene::~Scene()
    {
        for (size_t i = 0; i < m_ComponentBuffer.GetCount(); i++)
        {
            delete m_ComponentBuffer.At(i);
        }

        m_ComponentBuffer.Clear();
        m_RenderableBuffer.Clear();
        m_CollidableBuffer.Clear();
    }

    auto Scene::Reset() -> void
    {
        m_Camera.~Camera();
        new (&m_Camera) Camera(*this);

        m_MillisLast = millis();
        m_DeltaTime = 0.0f;

        for (size_t i = 0; i < m_ComponentBuffer.GetCount(); i++)
        {
            delete m_ComponentBuffer.At(i);
        }

        m_ComponentBuffer.Clear();
        m_RenderableBuffer.Clear();
        m_CollidableBuffer.Clear();
    }

    auto Scene::Update() -> void
    {
        const auto millisCurrent = millis();
        const auto millisDelta = millisCurrent - m_MillisLast;
        m_MillisLast = millisCurrent;
        m_DeltaTime = millisDelta / 1000.0f;        

        m_Camera.FrameBegin();

        for (size_t i = 0; i < m_ComponentBuffer.GetCount(); i++)
        {
            m_ComponentBuffer.At(i)->OnUpdate(*this);
        }

        for (size_t i = 0; i < m_ComponentBuffer.GetCount(); i++)
        {
            m_ComponentBuffer.At(i)->OnUpdateLate(*this);
        }

        m_Camera.FrameEnd();
    }

    auto Scene::AddComponent(IComponent *const t_value) -> void
    {
        m_ComponentBuffer.Add(t_value);
    }

    auto Scene::AddRenderable(IRenderable *const t_value) -> void
    {
        size_t i = 0;

        for (; i < m_RenderableBuffer.GetCount(); i++)
        {
            if (m_RenderableBuffer.At(i)->GetVisualDrawOrder() > t_value->GetVisualDrawOrder())
                break;
        }

        if (i == m_RenderableBuffer.GetCount())
        {
            m_RenderableBuffer.Add(t_value);
        }
        else
        {
            m_RenderableBuffer.Insert(i, t_value);
        }
    }

    auto Scene::AddCollidable(ICollidable *const t_value) -> void
    {
        m_CollidableBuffer.Add(t_value);
    }
}
