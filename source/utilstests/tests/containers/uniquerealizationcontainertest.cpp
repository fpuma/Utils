#include "misccontainertest.h"

TEST( UniqueRealizationContainer, Register )
{
    UniqueRealizationContainer<ITestBase> container;
    const UniqueRealizationContainer<ITestBase>& constContainer = container;

#ifdef _DEBUG
    EXPECT_DEATH( container.add<ITestInterface>(), "itRegisteredClass != m_registeredClasses.end" );
    EXPECT_DEATH( container.remove<ITestInterface>(), "itRegisteredClass != m_registeredClasses.end" );
    EXPECT_DEATH( container.get<TestRealization0>(), "itRegisteredClass != m_registeredClasses.end" );
    EXPECT_DEATH( container.getSafely<TestRealization1>(), "itRegisteredClass != m_registeredClasses.end" );
    EXPECT_DEATH( constContainer.get<TestRealization0>(), "itRegisteredClass != m_registeredClasses.end" );
    EXPECT_DEATH( constContainer.getSafely<TestRealization1>(), "itRegisteredClass != m_registeredClasses.end" );

#else
   auto ptr0 = container.add<ITestInterface>();
   container.remove<ITestInterface>();
   auto ptr1 = container.get<TestRealization0>();
   auto ptr2 = container.getSafely<TestRealization1>();
   auto ptr3 = constContainer.get<ITestInterface>();
   auto ptr4 = constContainer.getSafely<ITestInterface>();

   EXPECT_EQ( ptr0, nullptr );
   EXPECT_EQ( ptr1, nullptr );
   EXPECT_EQ( ptr2, nullptr );
   EXPECT_EQ( ptr3, nullptr );
   EXPECT_EQ( ptr4, nullptr );
#endif

    EXPECT_FALSE( container.isRegistered<ITestInterface>() );
    EXPECT_FALSE( container.isRegistered<TestRealization0>() );
    EXPECT_FALSE( container.isRegistered<TestRealization1>() );

    EXPECT_FALSE( container.contains<ITestInterface>() );
    EXPECT_FALSE( container.contains<TestRealization0>() );
    EXPECT_FALSE( container.contains<TestRealization1>() );

    container.registerInterface<ITestInterface, TestRealization0>();
    container.registerClass<TestRealization1>();

    EXPECT_TRUE( container.isRegistered<ITestInterface>() );
    EXPECT_TRUE( container.isRegistered<TestRealization0>() );
    EXPECT_TRUE( container.isRegistered<TestRealization1>() );

    EXPECT_FALSE( container.contains<ITestInterface>() );
    EXPECT_FALSE( container.contains<TestRealization0>() );
    EXPECT_FALSE( container.contains<TestRealization1>() );
}

TEST( UniqueRealizationContainer, Add )
{
    TestUniqueRealizationContainer container;

    container.registerInterface<ITestInterface, TestRealization0>();
    container.registerClass<TestRealization1>();

    EXPECT_FALSE( container.contains<ITestInterface>() );
    EXPECT_FALSE( container.contains<TestRealization0>() );
    EXPECT_FALSE( container.contains<TestRealization1>() );

    EXPECT_CALL( container.MockTest, onAdded() ).Times( 2 );

    EXPECT_EQ( container.size(), 0 );
    container.add<ITestInterface>();
    EXPECT_EQ( container.size(), 1 );
    container.add<TestRealization1>();
    EXPECT_EQ( container.size(), 2 );
#ifdef _DEBUG
    EXPECT_DEATH( container.add<TestRealization0>(), "contains" );
#else
    auto ptr = container.add<TestRealization0>();
    EXPECT_EQ( ptr, nullptr );
#endif
    EXPECT_TRUE( container.contains<ITestInterface>() );
    EXPECT_TRUE( container.contains<TestRealization0>() );
    EXPECT_TRUE( container.contains<TestRealization1>() );
}

TEST( UniqueRealizationContainer, Gets )
{
    TestUniqueRealizationContainer container;

    container.registerInterface<ITestInterface, TestRealization0>();
    container.registerClass<TestRealization1>();
#ifdef _DEBUG
    EXPECT_DEATH( container.get<TestRealization0>(), "itElement != m_elements.end" );
    EXPECT_DEATH( container.getSafely<TestRealization0>(), "itElement != m_elements.end" );
#else
    auto ptr = container.get<TestRealization0>();
    auto shrdPtr = container.getSafely<TestRealization0>();
    EXPECT_EQ( ptr, nullptr );
    EXPECT_EQ( shrdPtr, nullptr );
#endif
    EXPECT_CALL( container.MockTest, onAdded() ).Times( 1 );
    container.add<TestRealization0>();

    TestRealization0* ptr0 = container.get<TestRealization0>();
    const ITestInterface* ptr1 = container.get<ITestInterface>();
    
    std::shared_ptr<TestRealization0> ptr2 = container.getSafely<TestRealization0>();
    std::shared_ptr<const ITestInterface> ptr3 = container.getSafely<ITestInterface>();

#ifdef _DEBUG
    EXPECT_DEATH( container.clear(), "2 == elementPtr.second.use_count" );
#endif

    EXPECT_EQ( ptr0, ptr1 );
    EXPECT_EQ( ptr2, ptr3 );
    EXPECT_EQ( ptr1, ptr2.get() );

    ITestBase* ptr4 = container.get( std::type_index( typeid(TestRealization0) ) );
    const ITestBase* ptr5 = container.get( std::type_index( typeid(ITestInterface) ) );

    std::shared_ptr<ITestBase> ptr6 = container.getSafely( std::type_index( typeid(TestRealization0) ) );
    std::shared_ptr<const ITestBase> ptr7 = container.getSafely( std::type_index( typeid(ITestInterface) ) );

    EXPECT_EQ( ptr4, ptr0 );
    EXPECT_EQ( ptr4, ptr5 );
    EXPECT_EQ( ptr6, ptr7 );
    EXPECT_EQ( ptr5, ptr6.get() );
}

TEST( UniqueRealizationContainer, Remove )
{
    TestUniqueRealizationContainer container;

    container.registerInterface<ITestInterface, TestRealization0>();
    container.registerClass<TestRealization1>();
#ifdef _DEBUG
    EXPECT_DEATH( container.remove<TestRealization1>(), "itElement != m_elements.end");
#else
    container.remove<TestRealization1>();
#endif

    EXPECT_CALL( container.MockTest, onAdded() ).Times( 2 );
    EXPECT_EQ( container.size(), 0 );
    container.add<ITestInterface>();
    EXPECT_EQ( container.size(), 1 );
#ifdef _DEBUG
    EXPECT_DEATH( container.remove<TestRealization1>(), "itElement != m_elements.end" );
#else
    container.remove<TestRealization1>();
#endif
    EXPECT_CALL( container.MockTest, onRemoved() ).Times( 2 );
    container.remove<TestRealization0>();
    EXPECT_EQ( container.size(), 0 );
    EXPECT_FALSE( container.contains<TestRealization1>() );
    
    container.add<TestRealization0>();
    container.remove<ITestInterface>();
    EXPECT_EQ( container.size(), 0 );
}

TEST( UniqueRealizationContainer, Visit )
{
    TestUniqueRealizationContainer container;

    container.registerInterface<ITestInterface, TestRealization0>();
    container.registerClass<TestRealization1>();

    EXPECT_CALL( container.MockTest, onAdded() ).Times( 2 );

    int controlNumber = 0;

    container.add<TestRealization0>();

    container.visit( [&controlNumber]( std::shared_ptr<ITestBase> _element )
        {
            controlNumber = _element->addOne( controlNumber );
        } );

    EXPECT_EQ( controlNumber, 1 );

    container.add<TestRealization1>();

    container.visit( [&controlNumber]( std::shared_ptr<ITestBase> _element )
        {
            controlNumber = _element->addOne( controlNumber );
        } );

    EXPECT_EQ( controlNumber, 3 );
}

TEST( UniqueRealizationContainer, MoveConstructor )
{
    UniqueRealizationContainer<ITestBase> source;
    source.registerInterface<ITestInterface, TestRealization0>();
    source.add<ITestInterface>();
    const ITestInterface* element = source.get<ITestInterface>();

    UniqueRealizationContainer<ITestBase> destination( std::move( source ) );

    EXPECT_EQ( source.size(), 0 );
    EXPECT_EQ( destination.size(), 1 );
    EXPECT_EQ( destination.get<ITestInterface>(), element );
}

TEST( UniqueRealizationContainer, MoveAssignment )
{
    UniqueRealizationContainer<ITestBase> source;
    source.registerInterface<ITestInterface, TestRealization0>();
    source.add<ITestInterface>();
    const ITestInterface* element = source.get<ITestInterface>();

    UniqueRealizationContainer<ITestBase> destination;
    destination.registerClass<TestRealization1>();
    destination.add<TestRealization1>();

    destination = std::move( source );

    EXPECT_EQ( source.size(), 0 );
    EXPECT_FALSE( source.isRegistered<ITestInterface>() );

    EXPECT_EQ( destination.size(), 1 );
    EXPECT_EQ( destination.get<ITestInterface>(), element );
    EXPECT_FALSE( destination.isRegistered<TestRealization1>() );

    //Both containers can still be used
    source.registerClass<TestRealization1>();
    source.add<TestRealization1>();
    EXPECT_EQ( source.size(), 1 );

    destination.remove<ITestInterface>();
    EXPECT_EQ( destination.size(), 0 );
}

namespace
{
    class CallbackRecorder : public UniqueRealizationContainer<ITestBase>
    {
    public:

        ~CallbackRecorder() { clear(); }

        std::vector<std::type_index>* removedTypes = nullptr;
        bool removeOtherOnCallback = false;

    protected:

        void onRemoved( std::shared_ptr<ITestBase> _element, std::type_index _typeIndex ) override
        {
            EXPECT_NE( _element, nullptr );
            removedTypes->push_back( _typeIndex );

            if (removeOtherOnCallback)
            {
                removeOtherOnCallback = false;
                const bool isType0 = _typeIndex == std::type_index( typeid(TestRealization0) );
                remove( isType0 ? std::type_index( typeid(TestRealization1) ) : std::type_index( typeid(TestRealization0) ) );
            }
        }
    };
}

TEST( UniqueRealizationContainer, ClearCallsOnRemoved )
{
    const std::type_index type0( typeid(TestRealization0) );
    const std::type_index type1( typeid(TestRealization1) );
    std::vector<std::type_index> removedTypes;

    {
        CallbackRecorder container;
        container.removedTypes = &removedTypes;
        container.registerInterface<ITestInterface, TestRealization0>();
        container.registerClass<TestRealization1>();

        container.add<ITestInterface>();
        container.add<TestRealization1>();
        container.clear();

        EXPECT_EQ( container.size(), 0 );
        EXPECT_THAT( removedTypes, ::testing::UnorderedElementsAre( type0, type1 ) );

        //Removing another element from the callback is safe
        removedTypes.clear();
        container.add<ITestInterface>();
        container.add<TestRealization1>();
        container.removeOtherOnCallback = true;
        container.clear();

        EXPECT_EQ( container.size(), 0 );
        EXPECT_THAT( removedTypes, ::testing::UnorderedElementsAre( type0, type1 ) );

        removedTypes.clear();
        container.add<TestRealization1>();
    }

    //The destructor of CallbackRecorder calls clear()
    EXPECT_THAT( removedTypes, ::testing::ElementsAre( type1 ) );
}
