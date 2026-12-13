#include "containedvectortest.h"

#include <memory>
#include <string>
#include <utility>

using namespace puma;

TEST( Containers, ContainedVector )
{
    ContainedVector<int, 5> container;

    EXPECT_EQ( container.size(), 0 );

    container.push_back( 0 );
    container.push_back( 1 );
    container.push_back( 2 );

    EXPECT_EQ( container.size(), 3 );

    container.push_back( 3 );
    container.push_back( 4 );

    EXPECT_EQ( container.size(), 5 );
#ifdef _DEBUG
    EXPECT_DEATH( container.push_back( 0 ), "m_currentSize < ContainerSize" );
#endif

    container.erase( container.begin() + 2 );

    EXPECT_EQ( container.size(), 4 );

    EXPECT_EQ( container[0], 0 );
    EXPECT_EQ( container[1], 1 );
    EXPECT_EQ( container[2], 3 );
    EXPECT_EQ( container[3], 4 );

    container.clear();

    EXPECT_EQ( container.size(), 0 );
}

namespace
{
    //Owns a resource, like std::string owns its memory. The counter tells how many owners the resource has
    class ResourceOwner
    {
    public:

        ResourceOwner() = default;
        explicit ResourceOwner( int& _ownerCount ) : m_ownerCount( &_ownerCount ) { acquire(); }
        ResourceOwner( const ResourceOwner& _other ) : m_ownerCount( _other.m_ownerCount ) { acquire(); }
        ~ResourceOwner() { release(); }

        ResourceOwner& operator = ( const ResourceOwner& _other )
        {
            if (this != &_other)
            {
                release();
                m_ownerCount = _other.m_ownerCount;
                acquire();
            }
            return *this;
        }

    private:

        void acquire() { if (nullptr != m_ownerCount) ++(*m_ownerCount); }
        void release() { if (nullptr != m_ownerCount) --(*m_ownerCount); }

        int* m_ownerCount = nullptr;
    };
}

TEST( Containers, ContainedVectorEraseNonTrivialType )
{
    int ownersA = 0;
    int ownersB = 0;
    int ownersC = 0;

    {
        ContainedVector<ResourceOwner, 3> container;
        container.push_back( ResourceOwner( ownersA ) );
        container.push_back( ResourceOwner( ownersB ) );
        container.push_back( ResourceOwner( ownersC ) );

        EXPECT_EQ( ownersA, 1 );
        EXPECT_EQ( ownersB, 1 );
        EXPECT_EQ( ownersC, 1 );

        container.erase( container.begin() );

        EXPECT_EQ( container.size(), 2 );
        EXPECT_EQ( ownersA, 0 ) << "A was erased but never released";
    }

    //The container is gone, everything must have been released exactly once
    EXPECT_EQ( ownersA, 0 ) << "1 means A was never released (memory leak)";
    EXPECT_EQ( ownersB, 0 );
    EXPECT_EQ( ownersC, 0 ) << "-1 means C was released twice (double free)";
}

TEST( Containers, ContainedVectorReleasesRemovedElements )
{
    int ownersA = 0;
    int ownersB = 0;
    int ownersC = 0;

    ContainedVector<ResourceOwner, 3> container;
    container.push_back( ResourceOwner( ownersA ) );
    container.push_back( ResourceOwner( ownersB ) );
    container.push_back( ResourceOwner( ownersC ) );

    container.erase( container.end() - 1 );
    EXPECT_EQ( ownersA, 1 );
    EXPECT_EQ( ownersB, 1 );
    EXPECT_EQ( ownersC, 0 );

    container.erase( container.begin() );
    EXPECT_EQ( ownersA, 0 );
    EXPECT_EQ( ownersB, 1 );

    container.clear();
    EXPECT_EQ( container.size(), 0 );
    EXPECT_EQ( ownersB, 0 );

    //The container can be used again
    container.push_back( ResourceOwner( ownersA ) );
    EXPECT_EQ( container.size(), 1 );
    EXPECT_EQ( ownersA, 1 );
}

TEST( Containers, ContainedVectorMoveOnlyType )
{
    ContainedVector<std::unique_ptr<int>, 3> container;
    container.push_back( std::make_unique<int>( 0 ) );
    container.push_back( std::make_unique<int>( 1 ) );
    container.push_back( std::make_unique<int>( 2 ) );

    container.erase( container.begin() );

    EXPECT_EQ( container.size(), 2 );
    EXPECT_EQ( *container[0], 1 );
    EXPECT_EQ( *container[1], 2 );

    container.clear();
    EXPECT_EQ( container.size(), 0 );
}

TEST( Containers, ContainedVectorPushBack )
{
    const std::string text( 100, 'a' );
    ContainedVector<std::string, 2> container;

    std::string copied = text;
    container.push_back( copied );
    EXPECT_EQ( copied, text );
    EXPECT_EQ( container[0], text );

    std::string moved = text;
    const char* buffer = moved.data();
    container.push_back( std::move( moved ) );
    EXPECT_EQ( container[1], text );
    EXPECT_EQ( container[1].data(), buffer ); //The text was moved, not copied
}
