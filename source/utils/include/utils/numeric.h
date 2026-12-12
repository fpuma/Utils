#pragma once

#include <cmath>
#include <limits>
#include <type_traits>

namespace puma
{
    using u8    = unsigned char;
    using u16   = unsigned short;
    using u32   = unsigned int;
    using u64   = unsigned long long;

    using s8    = char;
    using s16   = short;
    using s32   = int;
    using s64   = long long;

    constexpr u8  kMaxU8  = std::numeric_limits<u8>::max();
    constexpr u16 kMaxU16 = std::numeric_limits<u16>::max();
    constexpr u32 kMaxU32 = std::numeric_limits<u32>::max();
    constexpr u64 kMaxU64 = std::numeric_limits<u64>::max();

    constexpr s8  kMaxS8  = std::numeric_limits<s8>::max();
    constexpr s16 kMaxS16 = std::numeric_limits<s16>::max();
    constexpr s32 kMaxS32 = std::numeric_limits<s32>::max();
    constexpr s64 kMaxS64 = std::numeric_limits<s64>::max();

    //The tolerance is absolute for values up to 1 and relative to the biggest value above that
    template <class T>
    inline bool isNearlyEqual( T _a, T _b, T _tolerance = static_cast<T>(1e-5) )
    {
        static_assert(std::is_floating_point<T>::value);

        if (std::isnan( _a ) || std::isnan( _b )) return false; //Must be explicit, with /fp:fast NaN == x is true
        if (_a == _b) return true;
        if (!std::isfinite( _a ) || !std::isfinite( _b )) return false; //Scaling the tolerance does not work with infinity

        const T absA = std::abs( _a );
        const T absB = std::abs( _b );
        const T biggest = absA > absB ? absA : absB;
        const T scale = biggest > static_cast<T>(1) ? biggest : static_cast<T>(1);

        return std::abs( _a - _b ) <= _tolerance * scale;
    }
}
