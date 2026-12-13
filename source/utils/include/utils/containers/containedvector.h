#pragma once

#include <algorithm>
#include <array>
#include <assert.h>
#include <iterator>
#include <utility>

namespace puma
{
    template<class ElementType, std::size_t ContainerSize>
    class ContainedVector
    {
    public:

        using iterator = typename std::array<ElementType, ContainerSize>::iterator;
        using const_iterator = typename std::array<ElementType, ContainerSize>::const_iterator;
        using value_type = typename ElementType;

        ElementType& operator [] ( size_t _index )
        {
            assert( _index < size() );
            return m_container[_index];
        }

        const ElementType& operator [] ( size_t _index ) const
        {
            assert( _index < size() );
            return m_container[_index];
        }

        void push_back( const ElementType& _element )
        {
            assert( m_currentSize < ContainerSize ); //max size of container has been reached
            m_container[m_currentSize] = _element;
            ++m_currentSize;
        }

        void push_back( ElementType&& _element )
        {
            assert( m_currentSize < ContainerSize ); //max size of container has been reached
            m_container[m_currentSize] = std::move( _element );
            ++m_currentSize;
        }

        const ElementType& back() const
        {
            return m_container[m_currentSize - 1];
        }

        ElementType& back()
        {
            return m_container[m_currentSize - 1];
        }

        iterator erase(iterator _element) 
        { 
            assert( _element >= begin() ); // Iterator is outside of the container range
            assert( _element < end() ); // Iterator is outside of the container range

            size_t elementDistance = std::distance( m_container.begin(), _element );

            std::move( _element + 1, end(), _element );
            --m_currentSize;
            m_container[m_currentSize] = ElementType(); //Release the element left in the freed slot

            return m_container.begin() + elementDistance;
        }

        iterator begin() { return m_container.begin(); }
        const_iterator begin() const { return m_container.begin(); }

        iterator end() { return m_container.begin() + m_currentSize; }
        const_iterator end() const { return m_container.begin() + m_currentSize; }

        size_t size() const { return m_currentSize; }
        
        void clear()
        {
            for (ElementType& element : *this)
            {
                element = ElementType(); //Release the element
            }
            m_currentSize = 0;
        }

    private:

        std::array<ElementType, ContainerSize> m_container;
        size_t m_currentSize = 0;

    };
}