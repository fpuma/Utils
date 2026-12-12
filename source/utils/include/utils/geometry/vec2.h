#pragma once

#include <utils/numeric.h>

#include <assert.h>
#include <math.h>

namespace puma
{

    struct Vec2
    {
        Vec2 operator + ( const Vec2& _other ) const
        {
            return { x + _other.x, y + _other.y };
        }

        Vec2 operator - ( const Vec2& _other ) const
        {
            return { x - _other.x, y - _other.y };
        }

        Vec2 operator - () const
        {
            return { -x, -y };
        }

        Vec2 operator * ( float _scale ) const
        {
            return { x * _scale, y * _scale };
        }

        Vec2 operator / ( float _scale ) const
        {
            assert( _scale != 0.0f ); //Division by zero
            return { x / _scale, y / _scale };
        }

        Vec2& operator *= ( float _scale )
        {
            x *= _scale;
            y *= _scale;
            return *this;
        }

        Vec2& operator /= ( float _scale )
        {
            assert( _scale != 0.0f ); //Division by zero
            x /= _scale;
            y /= _scale;
            return *this;
        }

        Vec2& operator += ( const Vec2& _other )
        {
            x += _other.x;
            y += _other.y;
            return *this;
        }

        Vec2& operator -= ( const Vec2& _other )
        {
            x -= _other.x;
            y -= _other.y;
            return *this;
        }

        //Uses the default tolerance of isNearlyEqual
        bool operator == ( const Vec2& _other ) const
        {
            return isNearlyEqual( x, _other.x ) && isNearlyEqual( y, _other.y );
        }

        Vec2& operator = ( const Vec2& _other )
        {
            x = _other.x;
            y = _other.y;
            return *this;
        }

        float dot( const Vec2& _other ) const
        {
            return (x * _other.x) + (y * _other.y);
        }

        float squaredLength() const
        {
            return (x * x) + (y * y);
        }

        float length() const
        {
            return sqrtf( squaredLength() );
        }

        Vec2 normalize() const
        {
            float vecLength = length();
            Vec2 result;
            if ( vecLength > 0.0f )
            {
                result = { x / vecLength, y / vecLength };
            }
            return result;
        }

        float x = 0.0f;
        float y = 0.0f;
    };
}