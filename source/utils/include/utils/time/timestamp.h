#pragma once

#include <chrono>
#include <format>
#include <string>

namespace puma
{

    enum class Weekday
    {
        Sunday,
        Monday,
        Tuesday,
        Wednesday,
        Thursday,
        Friday,
        Saturday
    };

    //Calendar date and time. Values out of range move on to the next unit, e.g. the 32nd of January is the 1st of February
    class Timestamp
    {
    public:

        Timestamp()
        {
            set( 0, 0, 0, 1, 1, 1900 );
        }

        virtual ~Timestamp() = default;

        int getSecond()     const { return static_cast<int>(getTimeOfDay().seconds().count()); }
        int getMinute()     const { return static_cast<int>(getTimeOfDay().minutes().count()); }
        int getHour()       const { return static_cast<int>(getTimeOfDay().hours().count()); }
        int getMonthDay()   const { return static_cast<int>(static_cast<unsigned int>(getDate().day())); }
        int getMonth()      const { return static_cast<int>(static_cast<unsigned int>(getDate().month())); } //January is 1
        int getYear()       const { return static_cast<int>(getDate().year()); }

        Weekday getWeekday() const
        {
            return static_cast<Weekday>(std::chrono::weekday( getDays() ).c_encoding());
        }

        int getYearDay() const //The 1st of January is 1
        {
            const std::chrono::local_days firstDay( getDate().year() / std::chrono::January / 1 );
            return static_cast<int>((getDays() - firstDay).count()) + 1;
        }

        bool isDaylightSaving() const
        {
            if (m_isUtc) return false;
            return std::chrono::current_zone()->get_info( m_time ).first.save != std::chrono::minutes( 0 );
        }

        void set( int _second, int _minute, int _hour, int _monthDay, int _month, int _year )
        {
            const std::chrono::year_month month = std::chrono::year( _year ) / std::chrono::January + std::chrono::months( _month - 1 );

            m_time = std::chrono::local_days( month / 1 )
                + std::chrono::days( _monthDay - 1 )
                + std::chrono::hours( _hour )
                + std::chrono::minutes( _minute )
                + std::chrono::seconds( _second );
        }

        void setSecond( int _second )       { set( _second, getMinute(), getHour(), getMonthDay(), getMonth(), getYear() ); }
        void setMinute( int _minute )       { set( getSecond(), _minute, getHour(), getMonthDay(), getMonth(), getYear() ); }
        void setHour( int _hour )           { set( getSecond(), getMinute(), _hour, getMonthDay(), getMonth(), getYear() ); }
        void setMonthDay( int _monthDay )   { set( getSecond(), getMinute(), getHour(), _monthDay, getMonth(), getYear() ); }
        void setMonth( int _month )         { set( getSecond(), getMinute(), getHour(), getMonthDay(), _month, getYear() ); }
        void setYear( int _year )           { set( getSecond(), getMinute(), getHour(), getMonthDay(), getMonth(), _year ); }

        void setToCurrentLocalTime()
        {
            m_time = std::chrono::current_zone()->to_local( getCurrentTime() );
            m_isUtc = false;
        }

        void setToCurrentGMTTime()
        {
            m_time = std::chrono::local_seconds( getCurrentTime().time_since_epoch() );
            m_isUtc = true;
        }

        std::string toString() const
        {
            return std::format( "{:%a %b %d %H:%M:%S %Y}\n", m_time );
        }

    private:

        static std::chrono::sys_seconds getCurrentTime()
        {
            return std::chrono::floor<std::chrono::seconds>( std::chrono::system_clock::now() );
        }

        std::chrono::local_days getDays() const { return std::chrono::floor<std::chrono::days>( m_time ); }
        std::chrono::year_month_day getDate() const { return std::chrono::year_month_day( getDays() ); }
        std::chrono::hh_mm_ss<std::chrono::seconds> getTimeOfDay() const { return std::chrono::hh_mm_ss<std::chrono::seconds>( m_time - getDays() ); }

        std::chrono::local_seconds m_time; //What the calendar and the clock show, without time zone
        bool m_isUtc = false;
    };
}
