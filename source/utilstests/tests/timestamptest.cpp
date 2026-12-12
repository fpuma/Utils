#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <utils/time/timestamp.h>

using namespace puma;

TEST( Timestamp, SetUsesRealYear )
{
    Timestamp timestamp;

    timestamp.set( 30, 15, 12, 10, 0, 2026 ); //10th of January, months start at 0
    EXPECT_EQ( timestamp.getYear(), 2026 );
    EXPECT_EQ( timestamp.getMonth(), 0 );
    EXPECT_EQ( timestamp.getMonthDay(), 10 );
    EXPECT_EQ( timestamp.getHour(), 12 );
    EXPECT_EQ( timestamp.getMinute(), 15 );
    EXPECT_EQ( timestamp.getSecond(), 30 );

    timestamp.setYear( 2025 );
    EXPECT_EQ( timestamp.getYear(), 2025 );

    timestamp.setYear( timestamp.getYear() );
    EXPECT_EQ( timestamp.getYear(), 2025 );
}

TEST( Timestamp, Weekdays )
{
    const Weekday weekdays[] = { Weekday::Sunday, Weekday::Monday, Weekday::Tuesday, Weekday::Wednesday,
                                 Weekday::Thursday, Weekday::Friday, Weekday::Saturday };

    Timestamp timestamp;
    for (int i = 0; i < 7; ++i)
    {
        timestamp.set( 0, 0, 12, 4 + i, 0, 2026 ); //The 4th of January of 2026 is Sunday
        EXPECT_EQ( timestamp.getWeekday(), weekdays[i] );
    }
}
