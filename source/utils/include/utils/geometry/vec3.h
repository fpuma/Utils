#pragma once

#include <utils/numeric.h>

#include <assert.h>
#include <math.h>

namespace puma
{

    class Vec3
    {
    public: 
        Vec3() : x( 0.0f ), y( 0.0f ), z( 0.0f ) {}
        
        Vec3( float _x, float _y )
            : x( _x )
            , y( _y )
            , z( 0.0f ) {}

        Vec3( float _x, float _y, float _z )
            : x( _x )
            , y( _y ) 
            , z( _z ){}
                
        Vec3 operator + ( const Vec3& _other ) const
        {
            return Vec3( x + _other.x, y + _other.y, z + _other.z );
        }

        Vec3 operator - ( const Vec3& _other ) const
        {
            return Vec3( x - _other.x, y - _other.y, z - _other.z );
        }

        Vec3 operator - () const
        {
            return Vec3( -x, -y, -z );
        }

        Vec3 operator * ( float _scale ) const
        {
            return Vec3( x * _scale, y * _scale, z * _scale );
        }

        Vec3 operator / ( float _scale ) const
        {
            assert( _scale != 0.0f ); //Division by zero
            return Vec3( x / _scale, y / _scale, z / _scale );
        }

        Vec3& operator *= ( float _scale )
        {
            x *= _scale;
            y *= _scale;
            z *= _scale;
            return *this;
        }

        Vec3& operator /= ( float _scale )
        {
            assert( _scale != 0.0f ); //Division by zero
            x /= _scale;
            y /= _scale;
            z /= _scale;
            return *this;
        }

        Vec3& operator += ( const Vec3& _other )
        {
            x += _other.x;
            y += _other.y;
            z += _other.z;
            return *this;
        }

        Vec3& operator -= ( const Vec3& _other )
        {
            x -= _other.x;
            y -= _other.y;
            z -= _other.z;
            return *this;
        }

        //Uses the default tolerance of isNearlyEqual
        bool operator == ( const Vec3& _other ) const
        {
            return isNearlyEqual( x, _other.x ) && isNearlyEqual( y, _other.y ) && isNearlyEqual( z, _other.z );
        }

        Vec3& operator = ( const Vec3& _other )
        {
            x = _other.x;
            y = _other.y;
            z = _other.z;
            return *this;
        }

        float dot( const Vec3& _other ) const
        {
            return (x * _other.x) + (y * _other.y) + (z * _other.z);
        }

        float squaredLength() const
        {
            return (x * x) + (y * y) + (z * z);
        }

        float length() const
        {
            return sqrtf( squaredLength() );
        }

        Vec3 normalize() const
        {
            float vecLength = length();
            Vec3 result;
            if ( vecLength > 0.0f )
            {
                result = { x / vecLength, y / vecLength, z / vecLength };
            }
            return result;
        }

        float x = 0;
        float y = 0;
        float z = 0;
    };
}