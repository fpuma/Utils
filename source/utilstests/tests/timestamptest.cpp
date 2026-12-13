#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <utils/time/timestamp.h>

#include <string>
#include <time.h>

using namespace puma;

TEST( Timestamp, SetUsesRealYear )
{
    Timestamp timestamp;

    timestamp.set( 30, 15, 12, 10, 1, 2026 ); //10th of January
    EXPECT_EQ( timestamp.getYear(), 2026 );
    EXPECT_EQ( timestamp.getMonth(), 1 );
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
        timestamp.set( 0, 0, 12, 4 + i, 1, 2026 ); //The 4th of January of 2026 is Sunday
        EXPECT_EQ( timestamp.getWeekday(), weekdays[i] );
    }
}

TEST( Timestamp, Default )
{
    Timestamp timestamp;
    EXPECT_EQ( timestamp.getYear(), 1900 );
    EXPECT_EQ( timestamp.getMonth(), 1 );
    EXPECT_EQ( timestamp.getMonthDay(), 1 );
    EXPECT_EQ( timestamp.getYearDay(), 1 );
    EXPECT_EQ( timestamp.getWeekday(), Weekday::Monday );
    EXPECT_FALSE( timestamp.isDaylightSaving() );
}

TEST( Timestamp, DaylightSavingKeepsHour )
{
    Timestamp timestamp;
    timestamp.set( 0, 0, 12, 15, 7, 2026 );
    EXPECT_EQ( timestamp.getHour(), 12 );
    timestamp.set( 0, 0, 12, 15, 1, 2026 );
    EXPECT_EQ( timestamp.getHour(), 12 );
    timestamp.setMonth( 7 );
    EXPECT_EQ( timestamp.getHour(), 12 );
}

TEST( Timestamp, Setters )
{
    Timestamp timestamp;
    timestamp.setYear( 2024 );
    timestamp.setMonth( 12 );
    timestamp.setMonthDay( 31 );
    timestamp.setHour( 23 );
    timestamp.setMinute( 58 );
    timestamp.setSecond( 59 );
    EXPECT_EQ( timestamp.toString(), "Tue Dec 31 23:58:59 2024\n" );
    EXPECT_EQ( timestamp.getYearDay(), 366 ); //Leap year

    timestamp.setMinute( 60 );
    EXPECT_EQ( timestamp.toString(), "Wed Jan 01 00:00:59 2025\n" );

    timestamp.set( 0, 0, 0, 0, 1, 2025 );
    EXPECT_EQ( timestamp.toString(), "Tue Dec 31 00:00:00 2024\n" );
}

TEST( Timestamp, CurrentTime )
{
    Timestamp local;
    Timestamp gmt;
    time_t now;
    do //Repeat if the second changes in between
    {
        now = time( nullptr );
        local.setToCurrentLocalTime();
        gmt.setToCurrentGMTTime();
    } while (now != time( nullptr ));

    tm expected;
    char buffer[26];

    localtime_s( &expected, &now );
    asctime_s( buffer, &expected );
    EXPECT_EQ( local.toString(), std::string( buffer ) );
    EXPECT_EQ( local.isDaylightSaving(), expected.tm_isdst == 1 );

    gmtime_s( &expected, &now );
    asctime_s( buffer, &expected );
    EXPECT_EQ( gmt.toString(), std::string( buffer ) );
    EXPECT_FALSE( gmt.isDaylightSaving() );

    const int hour = gmt.getHour();
    gmt.setMonth( 7 );
    EXPECT_EQ( gmt.getHour(), hour );
    EXPECT_FALSE( gmt.isDaylightSaving() );
}
