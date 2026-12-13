#include "misccontainertest.h"

TEST(MappedRealizationContainer, Register)
{
    MappedRealizationContainer<int, ITestBase> container;
    const MappedRealizationContainer<int, ITestBase>& constContainer = container;
#ifdef _DEBUG
    EXPECT_DEATH( container.add<ITestInterface>(0), "itRegisteredClass != m_registeredClasses.end" );
    EXPECT_DEATH( container.remove<ITestInterface>(1), "itElement != m_elements.end" );
    EXPECT_DEATH( container.get<TestRealization0>(2), "itElement != m_elements.end" );
    EXPECT_DEATH( container.getSafely<TestRealization1>(3), "itElement != m_elements.end" );
    EXPECT_DEATH( constContainer.get<TestRealization0>( 2 ), "itElement != m_elements.end" );
    EXPECT_DEATH( constContainer.getSafely<TestRealization1>( 3 ), "itElement != m_elements.end" );
#else
    auto ptr0 = container.add<ITestInterface>(0);
    container.remove<ITestInterface>(1);
    auto ptr1 = container.get<TestRealization1>(2);
    auto ptr2 = constContainer.getSafely<TestRealization1>( 3 );

    EXPECT_EQ( ptr0, nullptr );
    EXPECT_EQ( ptr1, nullptr );
    EXPECT_EQ( ptr2, nullptr );
#endif

    EXPECT_FALSE( container.isRegistered<ITestInterface>() );
    EXPECT_FALSE( container.isRegistered<TestRealization0>() );
    EXPECT_FALSE( container.isRegistered<TestRealization1>() );

    EXPECT_FALSE( container.contains<ITestInterface>(0) );
    EXPECT_FALSE( container.contains<TestRealization0>(1) );
    EXPECT_FALSE( container.contains<TestRealization1>(2) );

    container.registerInterface<ITestInterface, TestRealization0>();
    container.registerClass<TestRealization1>();

    EXPECT_TRUE( container.isRegistered<ITestInterface>() );
    EXPECT_TRUE( container.isRegistered<TestRealization0>() );
    EXPECT_TRUE( container.isRegistered<TestRealization1>() );

    EXPECT_FALSE( container.contains<ITestInterface>(0) );
    EXPECT_FALSE( container.contains<TestRealization0>(1) );
    EXPECT_FALSE( container.contains<TestRealization1>(2) );
}

TEST( MappedRealizationContainer, Add )
{
    MappedRealizationContainer<int, ITestBase> container;

    container.registerInterface<ITestInterface, TestRealization0>();
    container.registerClass<TestRealization1>();

    EXPECT_FALSE( container.contains<ITestInterface>(0) );
    EXPECT_FALSE( container.contains<TestRealization0>(1) );
    EXPECT_FALSE( container.contains<TestRealization1>(2) );

    container.add<ITestInterface>(0);

    EXPECT_TRUE( container.contains<ITestInterface>( 0 ) );
    EXPECT_TRUE( container.contains<TestRealization0>( 0 ) );
    EXPECT_FALSE( container.contains<TestRealization1>( 1 ) );

    container.add<TestRealization1>(1);

    EXPECT_TRUE( container.contains<ITestInterface>( 0 ) );
    EXPECT_TRUE( container.contains<TestRealization0>( 0 ) );
    EXPECT_TRUE( container.contains<TestRealization1>( 1 ) );

#ifdef _DEBUG
    EXPECT_DEATH( container.add<ITestInterface>( 0 ), "contains" );
    EXPECT_DEATH( container.add<TestRealization0>( 0 ), "contains" );
    EXPECT_DEATH( container.add<TestRealization1>( 1 ), "contains" );
#else
    auto ptr = container.add<TestRealization0>(0);
    EXPECT_EQ( ptr, nullptr );
#endif
}

TEST( MappedRealizationContainer, Gets )
{
    MappedRealizationContainer<int, ITestBase> container;

    container.registerInterface<ITestInterface, TestRealization0>();
    container.registerClass<TestRealization1>();
#ifdef _DEBUG
    EXPECT_DEATH( container.get<TestRealization0>(0), "itElement != m_elements.end" );
    EXPECT_DEATH( container.getSafely<TestRealization0>(0), "itElement != m_elements.end" );
#else
    auto ptr = container.get<TestRealization0>(0);
    auto shrdPtr = container.getSafely<TestRealization0>(0);
    EXPECT_EQ( ptr, nullptr );
    EXPECT_EQ( shrdPtr, nullptr );
#endif
    
    container.add<TestRealization0>(1);
    container.add<ITestInterface>( 0 );

    TestRealization0* ptr0 = container.get<TestRealization0>(0);
    const ITestInterface* ptr1 = container.get<ITestInterface>(1);

    std::shared_ptr<TestRealization0> ptr2 = container.getSafely<TestRealization0>(1);
    std::shared_ptr<const ITestInterface> ptr3 = container.getSafely<ITestInterface>(0);

#ifdef _DEBUG
    EXPECT_DEATH( container.clear(), "2 == elementPtr.second.use_count" );
#endif

    EXPECT_NE( ptr0, ptr2.get() );
    EXPECT_EQ( ptr1, ptr2.get() );
    EXPECT_EQ( ptr0, ptr3.get() );
    EXPECT_NE( ptr1, ptr3.get() );
}

TEST( MappedRealizationContainer, Remove )
{
    MappedRealizationContainer<int, ITestBase> container;

    container.registerInterface<ITestInterface, TestRealization0>();
    container.registerClass<TestRealization1>();
#ifdef _DEBUG
    EXPECT_DEATH( container.remove<TestRealization1>( 0 ), "itElement != m_elements.end" );
#else
    container.remove<TestRealization1>( 0 );
#endif

    container.add<ITestInterface>( 0 );

    EXPECT_TRUE( container.contains<TestRealization0>( 0 ) );

#ifdef _DEBUG
    EXPECT_DEATH( container.remove<ITestInterface>(1), "itElement != m_elements.end" );
#else
    container.remove<TestRealization1>( 0 );
#endif

    container.remove<TestRealization0>( 0 );

    EXPECT_FALSE( container.contains<TestRealization0>( 0 ) );
    EXPECT_FALSE( container.contains<TestRealization1>( 0 ) );
}

TEST( MappedRealizationContainer, Visit )
{
    MappedRealizationContainer<int, ITestBase> container;

    container.registerInterface<ITestInterface, TestRealization0>();
    container.registerClass<TestRealization1>();

    int controlNumber = 0;

    container.add<TestRealization0>(0);

    container.visit( 0, [&controlNumber]( std::shared_ptr<ITestBase> _element )
        {
            controlNumber = _element->addOne( controlNumber );
        } );

    EXPECT_EQ( controlNumber, 1 );

    container.add<TestRealization0>( 1 );

    container.visit( 1, [&controlNumber]( std::shared_ptr<ITestBase> _element )
        {
            controlNumber = _element->addOne( controlNumber );
        } );

    EXPECT_EQ( controlNumber, 2 );

    container.add<TestRealization1>( 1 );

    container.visit( 1, [&controlNumber]( std::shared_ptr<ITestBase> _element )
        {
            controlNumber = _element->addOne( controlNumber );
        } );

    EXPECT_EQ( controlNumber, 4 );
}

TEST( MappedRealizationContainer, AddUnregistered )
{
    MappedRealizationContainer<int, ITestBase> container;
    container.registerClass<TestRealization1>();

#ifdef _DEBUG
    EXPECT_DEATH( container.add<TestRealization0>( 0 ), "itRegisteredClass != m_registeredClasses.end" );
#else
    EXPECT_EQ( container.add<TestRealization0>( 0 ), nullptr );
    EXPECT_FALSE( container.contains( 0 ) );
    EXPECT_EQ( container.size(), 0 );

    //A failed add must not affect the elements that the key already has
    container.add<TestRealization1>( 1 );
    EXPECT_EQ( container.add<TestRealization0>( 1 ), nullptr );
    EXPECT_TRUE( container.contains<TestRealization1>( 1 ) );
    EXPECT_EQ( container.size(), 1 );
#endif
}

TEST( MappedRealizationContainer, MoveConstructor )
{
    MappedRealizationContainer<int, ITestBase> source;
    source.registerInterface<ITestInterface, TestRealization0>();
    source.add<ITestInterface>( 0 );
    const ITestInterface* element = source.get<ITestInterface>( 0 );

    MappedRealizationContainer<int, ITestBase> destination( std::move( source ) );

    EXPECT_EQ( source.size(), 0 );
    EXPECT_EQ( destination.size(), 1 );
    EXPECT_EQ( destination.get<ITestInterface>( 0 ), element );

    //The registered classes are moved too
    destination.add<ITestInterface>( 1 );
    EXPECT_EQ( destination.size(), 2 );
}

TEST( MappedRealizationContainer, MoveAssignment )
{
    MappedRealizationContainer<int, ITestBase> source;
    source.registerInterface<ITestInterface, TestRealization0>();
    source.add<ITestInterface>( 0 );
    const ITestInterface* element = source.get<ITestInterface>( 0 );

    MappedRealizationContainer<int, ITestBase> destination;
    destination.registerClass<TestRealization1>();
    destination.add<TestRealization1>( 5 );

    destination = std::move( source );

    EXPECT_EQ( source.size(), 0 );
    EXPECT_FALSE( source.isRegistered<ITestInterface>() );

    EXPECT_EQ( destination.size(), 1 );
    EXPECT_EQ( destination.get<ITestInterface>( 0 ), element );
    EXPECT_FALSE( destination.contains( 5 ) );
    EXPECT_FALSE( destination.isRegistered<TestRealization1>() );
}

namespace
{
    class MappedCallbackRecorder : public MappedRealizationContainer<int, ITestBase>
    {
    public:

        std::vector<std::pair<int, std::type_index>> removed;

    protected:

        void onRemoved( int _key, std::shared_ptr<ITestBase> _element, std::type_index _typeIndex ) override
        {
            EXPECT_NE( _element, nullptr );
            removed.push_back( { _key, _typeIndex } );
        }
    };
}

TEST( MappedRealizationContainer, RemoveMissingType )
{
    MappedCallbackRecorder container;
    container.registerClass<TestRealization0>();
    container.registerClass<TestRealization1>();
    container.add<TestRealization0>( 0 );

#ifdef _DEBUG
    EXPECT_DEATH( container.remove<TestRealization1>( 0 ), "itElement != m_elements.end" );
#else
    container.remove<TestRealization1>( 0 );
    EXPECT_TRUE( container.removed.empty() );
    EXPECT_TRUE( container.contains<TestRealization0>( 0 ) );
#endif

    container.remove<TestRealization0>( 0 );
    EXPECT_EQ( container.removed.size(), 1 );
    EXPECT_EQ( container.size(), 0 );
}

TEST( MappedRealizationContainer, ClearCallsOnRemoved )
{
    const std::type_index type0( typeid(TestRealization0) );
    const std::type_index type1( typeid(TestRealization1) );

    MappedCallbackRecorder container;
    container.registerInterface<ITestInterface, TestRealization0>();
    container.registerClass<TestRealization1>();

    container.add<ITestInterface>( 0 );
    container.add<TestRealization1>( 0 );
    container.add<TestRealization1>( 1 );
    container.clear();

    EXPECT_EQ( container.size(), 0 );
    EXPECT_THAT( container.removed, ::testing::UnorderedElementsAre( std::make_pair( 0, type0 ), std::make_pair( 0, type1 ), std::make_pair( 1, type1 ) ) );
}
