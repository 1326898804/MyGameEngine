//
// Created by Konodoki on 2025/8/12.
//

#ifndef MYGAMEENGINE_MYMATH_H
#define MYGAMEENGINE_MYMATH_H
#include <type_traits>
#include <cmath>
namespace MyMath {
    template<typename T>
    T cyclic_clamp(T value, T min, T max) {
        if (min >= max)
            return min; // 无效范围

        if constexpr (std::is_integral_v<T>) {
            T range = max - min + 1;
            return min + ((value - min) % range + range) % range;
        } else {
            T range = max - min;
            return min + std::fmod(std::fmod(value - min, range) + range, range);
        }
    }
} // namespace MyMath
#endif // MYGAMEENGINE_MYMATH_H
