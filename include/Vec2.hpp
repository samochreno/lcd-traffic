#ifndef TRAFFIC_VEC2_HPP
#define TRAFFIC_VEC2_HPP

namespace Traffic
{
    template<typename T>
    struct Vec2
    {
        Vec2()
            : X{ 0 }, Y{ 0 }
        {
        }
        Vec2(const T& t_value)
            : X{ t_value }, Y{ t_value }
        {
        }
        Vec2(const T& t_x, const T& t_y)
            : X{ t_x }, Y{ t_y }
        {
        }

        T X{};
        T Y{};
    };

    template<typename T>
    auto operator+(const Vec2<T>& t_lhs, const Vec2<T>& t_rhs) -> Vec2<T>
    {
        return Vec2<T>{ t_lhs.X + t_rhs.X, t_lhs.Y + t_rhs.Y };
    }

    template<typename T>
    auto operator-(const Vec2<T>& t_lhs, const Vec2<T>& t_rhs) -> Vec2<T>
    {
        return Vec2<T>{ t_lhs.X - t_rhs.X, t_lhs.Y - t_rhs.Y };
    }
}

#endif
