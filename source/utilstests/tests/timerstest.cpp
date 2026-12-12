#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <utils/time/timers/countdowntimer.h>
#include <utils/time/timers/timer.h>

#include <chrono>
#include <thread>

using namespace puma;

namespace
{
    constexpr float kMinElapsedSeconds = 0.04f;

    void waitForTimer()
    {
        std::this_thread::sleep_for( std::chrono::milliseconds( 50 ) );
    }
}

TEST( Timers, TimerPause )
{
    Timer timer;
    timer.play();
    waitForTimer();
    timer.pause(); //The time must count even if the timer was not read before pausing

    const float pausedTime = timer.getCurrentTime();
    EXPECT_GE( pausedTime, kMinElapsedSeconds );

    waitForTimer();
    EXPECT_FLOAT_EQ( timer.getCurrentTime(), pausedTime );

    timer.play();
    waitForTimer();
    timer.pause();
    EXPECT_GE( timer.getCurrentTime(), pausedTime + kMinElapsedSeconds );
}

TEST( Timers, CountdownTimerPause )
{
    CountdownTimer timer;
    timer.setTimeLimit( 60.0f );
    timer.play();
    waitForTimer();
    timer.pause(); //The time must count even if the timer was not read before pausing

    const float pausedTime = timer.getCurrentTime();
    EXPECT_GE( pausedTime, kMinElapsedSeconds );

    waitForTimer();
    EXPECT_FLOAT_EQ( timer.getCurrentTime(), pausedTime );
    EXPECT_FLOAT_EQ( timer.getRemainingTime(), 60.0f - pausedTime );
}
