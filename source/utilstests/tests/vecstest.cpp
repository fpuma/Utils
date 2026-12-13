#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <utils/geometry/vec2.h>
#include <utils/geometry/vec2i.h>
#include <utils/geometry/vec3.h>
#include <utils/numeric.h>

#include <limits>

using namespace puma;

TEST( Geometry, Vecs )
{
    Vec2 vec2;
    Vec3 vec3;

    vec2 = { 5.0f, 4.0f };
    vec3 = { 4.0f, 3.0f, 2.0f };

    vec2 = vec2 - Vec2( { 1.0f, 1.0f } );

    EXPECT_FLOAT_EQ( vec2.x, 4.0f );
    EXPECT_FLOAT_EQ( vec2.y, 3.0f );

    vec3 = vec3 - Vec3( { 1.0f, 1.0f, 1.0f } );

    EXPECT_FLOAT_EQ( vec3.x, 3.0f );
    EXPECT_FLOAT_EQ( vec3.y, 2.0f );
    EXPECT_FLOAT_EQ( vec3.z, 1.0f );

    EXPECT_FLOAT_EQ( vec2.normalize().length(), 1.0f );
    EXPECT_FLOAT_EQ( vec3.normalize().length(), 1.0f );

    EXPECT_TRUE(Vec2i(1,2) == Vec2i(1,2));
    EXPECT_TRUE(Vec2i(1,2) < Vec2i(2,3));

    EXPECT_FALSE(Vec2i(1, 2) == Vec2i(2, 3));
}

TEST( Geometry, VecOperators )
{
    Vec2 vec2 = { 2.0f, 4.0f };
    EXPECT_TRUE( (vec2 / 2.0f) == Vec2( { 1.0f, 2.0f } ) );
    vec2 += { 1.0f, 2.0f };
    EXPECT_TRUE( vec2 == Vec2( { 3.0f, 6.0f } ) );
    vec2 -= { 2.0f, 3.0f };
    EXPECT_TRUE( vec2 == Vec2( { 1.0f, 3.0f } ) );
    EXPECT_FALSE( vec2 == Vec2( { 1.0f, 4.0f } ) );

    Vec2i vec2i = { 2, 4 };
    EXPECT_TRUE( (vec2i / 2) == Vec2i( 1, 2 ) );
    vec2i += { 1, 2 };
    EXPECT_TRUE( vec2i == Vec2i( 3, 6 ) );
    vec2i -= { 2, 3 };
    EXPECT_TRUE( vec2i == Vec2i( 1, 3 ) );

    Vec3 vec3 = { 2.0f, 4.0f, 6.0f };
    EXPECT_TRUE( (vec3 / 2.0f) == Vec3( 1.0f, 2.0f, 3.0f ) );
    vec3 += { 1.0f, 2.0f, 3.0f };
    EXPECT_TRUE( vec3 == Vec3( 3.0f, 6.0f, 9.0f ) );
    vec3 -= { 2.0f, 3.0f, 4.0f };
    EXPECT_TRUE( vec3 == Vec3( 1.0f, 3.0f, 5.0f ) );
    EXPECT_FALSE( vec3 == Vec3( 1.0f, 3.0f, 6.0f ) );
}

TEST( Geometry, VecScaleAssign )
{
    Vec2 vec2 = { 2.0f, 4.0f };
    vec2 *= 3.0f;
    EXPECT_TRUE( vec2 == Vec2( { 6.0f, 12.0f } ) );
    vec2 /= 2.0f;
    EXPECT_TRUE( vec2 == Vec2( { 3.0f, 6.0f } ) );

    Vec2i vec2i = { 2, 4 };
    vec2i *= 3;
    EXPECT_TRUE( vec2i == Vec2i( 6, 12 ) );
    vec2i /= 2;
    EXPECT_TRUE( vec2i == Vec2i( 3, 6 ) );

    Vec3 vec3 = { 2.0f, 4.0f, 6.0f };
    vec3 *= 3.0f;
    EXPECT_TRUE( vec3 == Vec3( 6.0f, 12.0f, 18.0f ) );
    vec3 /= 2.0f;
    EXPECT_TRUE( vec3 == Vec3( 3.0f, 6.0f, 9.0f ) );

#ifdef _DEBUG
    //volatile so the compiler does not see a constant division by zero (warning C4723)
    volatile float zero = 0.0f;
    volatile int zeroInt = 0;
    EXPECT_DEATH( vec2 / zero, "_scale != 0" );
    EXPECT_DEATH( vec2 /= zero, "_scale != 0" );
    EXPECT_DEATH( vec2i / zeroInt, "_scale != 0" );
    EXPECT_DEATH( vec2i /= zeroInt, "_scale != 0" );
    EXPECT_DEATH( vec3 / zero, "_scale != 0" );
    EXPECT_DEATH( vec3 /= zero, "_scale != 0" );
#endif
}

TEST( Numeric, IsNearlyEqual )
{
    const float inf = std::numeric_limits<float>::infinity();
    const float nan = std::numeric_limits<float>::quiet_NaN();

    EXPECT_TRUE( isNearlyEqual( 0.0f, 0.000001f ) );
    EXPECT_FALSE( isNearlyEqual( 0.0f, 0.001f ) );
    EXPECT_TRUE( isNearlyEqual( 0.0f, 0.001f, 0.01f ) );
    EXPECT_TRUE( isNearlyEqual( 1000000.0f, 1000001.0f ) );
    EXPECT_FALSE( isNearlyEqual( 1000000.0f, 1000100.0f ) );
    EXPECT_FALSE( isNearlyEqual( 1.0f, -1.0f ) );
    EXPECT_TRUE( isNearlyEqual( 0.1 + 0.2, 0.3 ) );
    EXPECT_TRUE( isNearlyEqual( inf, inf ) );
    EXPECT_FALSE( isNearlyEqual( inf, 1.0f ) );
    EXPECT_FALSE( isNearlyEqual( nan, nan ) );
    EXPECT_FALSE( isNearlyEqual( nan, 1.0f ) );
    EXPECT_FALSE( isNearlyEqual( 1.0f, nan ) );
}

TEST( Geometry, VecNearlyEqual )
{
    const float inf = std::numeric_limits<float>::infinity();

    const Vec2 vec2 = { 1.0f, 2.0f };
    EXPECT_TRUE( vec2 == Vec2( { 1.000001f, 2.0f } ) );
    EXPECT_FALSE( vec2 != Vec2( { 1.000001f, 2.0f } ) );
    EXPECT_FALSE( vec2 == Vec2( { 1.1f, 2.0f } ) );
    EXPECT_FALSE( vec2 == Vec2( { 1.0f, 2.1f } ) );
    EXPECT_TRUE( Vec2( { inf, inf } ) == Vec2( { inf, inf } ) );
    EXPECT_FALSE( Vec2( { inf, inf } ) == Vec2( { 1.0f, 1.0f } ) );

    const Vec3 vec3 = { 1.0f, 2.0f, 3.0f };
    EXPECT_TRUE( vec3 == Vec3( 1.0f, 2.0f, 3.000001f ) );
    EXPECT_FALSE( vec3 != Vec3( 1.0f, 2.0f, 3.000001f ) );
    EXPECT_FALSE( vec3 == Vec3( 1.1f, 2.0f, 3.0f ) );
    EXPECT_FALSE( vec3 == Vec3( 1.0f, 2.1f, 3.0f ) );
    EXPECT_FALSE( vec3 == Vec3( 1.0f, 2.0f, 3.1f ) );
}

TEST( Geometry, VecNormalizeZero )
{
    EXPECT_TRUE( Vec2().normalize() == Vec2() );
    EXPECT_TRUE( Vec3().normalize() == Vec3() );
    EXPECT_TRUE( Vec3( 0.0f, 3.0f, 4.0f ).normalize() == Vec3( 0.0f, 0.6f, 0.8f ) );
}
