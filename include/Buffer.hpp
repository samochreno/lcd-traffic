#ifndef TRAFFIC_BUFFER_HPP
#define TRAFFIC_BUFFER_HPP

#include <Arduino.h>
#include <assert.h>

namespace Traffic
{
    template<typename T, size_t TSize>
    class Buffer
    {
    public:
        Buffer() = default;
        ~Buffer() = default;

        auto Add(const T& t_value) -> void
        {
            assert(m_Count < TSize);

            m_Buffer[m_Count] = t_value;
            m_Count++;
        }

        auto Insert(const size_t& t_index, const T& t_value) -> void
        {
            assert(t_index < m_Count);
            assert(m_Count < TSize);

            const int index = static_cast<int>(t_index);
            for (int i = m_Count - 1; i >= index; i--)
            {
                m_Buffer[i + 1] = m_Buffer[i];
            }

            m_Count++;
            m_Buffer[t_index] = t_value;
        }

        auto Remove(const T& t_value) -> void
        {
            for (size_t i = 0; i < m_Count; i++)
            {
                if (m_Buffer[i] == t_value)
                {
                    for (size_t j = i; j < m_Count - 1; j++)
                    {
                        m_Buffer[j] = m_Buffer[j + 1];
                    }

                    m_Count--;
                    return;
                }
            }

            assert(false);
        }

        auto Clear() -> void
        {
            m_Count = 0;
        }

        auto GetCount() const -> size_t
        {
            return m_Count;
        }

        auto At(size_t t_index) -> T&
        {
            assert(t_index < m_Count);
            return m_Buffer[t_index];
        } 

        auto At(size_t t_index) const -> const T&
        {
            assert(t_index < m_Count);
            return m_Buffer[t_index];
        } 

    private:
        T m_Buffer[TSize];
        size_t m_Count{};
    };
}

#endif
