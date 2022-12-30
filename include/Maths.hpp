#ifndef TRAFFIC_MATHS_HPP
#define TRAFFIC_MATHS_HPP

#include <math.h>

#include "Vec2.hpp"

namespace Traffic
{
    template<typename T>
    struct AABB
    {
        AABB(
            const Vec2<T>& t_position,
            const Vec2<T>& t_size
        ) : Position{ t_position },
            Size{ t_size }
        {
        }

        auto GetTop() const -> T
        {
            return Position.Y + Size.Y / 2;
        }

        auto GetBottom() const -> T
        {
            return Position.Y - Size.Y / 2;
        }

        auto GetLeft() const -> T
        {
            return Position.X - Size.X / 2;
        }

        auto GetRight() const -> T
        {
            return Position.X + Size.X / 2;
        }

        static auto DoIntersect(const AABB<T>& t_a, const AABB<T>& t_b) -> bool
        {
            if (t_a.GetBottom() > t_b.GetTop())
                return false;

            if (t_a.GetTop() < t_b.GetBottom())
                return false;

            if (t_a.GetLeft() > t_b.GetRight())
                return false;

            if (t_a.GetRight() < t_b.GetLeft())
                return false;

            return true;
        } 

        Vec2<T> Position{};
        Vec2<T> Size{};
    };
}

namespace Traffic::Math
{
    template<typename T>
    static auto Clamp(T t_value, const T& t_min, const T& t_max) -> T
    {
        if (t_value < t_min)
            return t_min;

        if (t_value > t_max)
            return t_max;

        return t_value;
    }

    static inline auto Round(const float& t_value) -> float
    {
        return roundf(t_value);
    }

    template<typename TInt>
    static auto RoundToInt(const float& t_value) -> TInt
    {
        return static_cast<TInt>(
            (t_value >= 0.0) ? 
                (t_value + 0.5) : 
                (t_value - 0.5)
            );
    } 

    template<typename TInt>
    static auto FloorToInt(const float& t_value) -> TInt 
    {
        return RoundToInt<TInt>(floorf(t_value));
    }
}

#endif
