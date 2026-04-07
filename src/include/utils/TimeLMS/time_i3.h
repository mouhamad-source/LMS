#ifndef _TIME_I3_
#define _TIME_I3_
#include <sstream>
#include <ctime>
#include <chrono>
#include "LMG/constants_lmg.h"
#include <limits> 
#include <string>
namespace MouSoun
{
    namespace LMS
    {
        typedef struct
        {
            int day;
            int month;
            int year;
        }m_time;
        class Timecount
        {
        private:
            std::uint16_t count_date;
            std::string str_date;
        public:
            Timecount(const std::string& str_date)
            {
                this->str_date = str_date;
            }
            Timecount() = default;
            uint16_t GetCount() const
            {
                return this->count_date;
            }
            std::string Get_str_count(std::uint16_t count_time)
            {
                std::tm startDate{};
                startDate.tm_year = StartYear - 1900; // Year since 1900
                startDate.tm_mon = StartMonth - 1;            // January (0-based)
                startDate.tm_mday = StartDay;           // Day 1

                // Convert startDate to time_t
                std::time_t start_time = std::mktime(&startDate);

                // Add the days to the start time (in seconds)
                std::time_t target_time = start_time + count_time * 24 * 60 * 60;

                // Convert target_time back to tm structure using localtime_s (safe)
                std::tm targetDate{};
#ifdef _MSC_VER // For MSVC
                localtime_s(&targetDate, &target_time);
#else // For other compilers
                localtime_r(&target_time, &targetDate);
#endif

                // Format the date as DD/MM/YYYY
                char dateString[11]; // Buffer for "DD/MM/YYYY\0"
                std::strftime(dateString, sizeof(dateString), "%d/%m/%Y", &targetDate);

                return std::string(dateString);

            }
            void conv_str_bits_date()
            {
                std::string data_str = this->str_date;
                const int start_year = StartYear;
                const int start_month = StartMonth;
                const int start_day = StartDay;

                int day, month, year;
                char delimiter1, delimiter2;
                std::istringstream date_stream(data_str);
                if (!(date_stream >> day >> delimiter1 >> month >> delimiter2 >> year) ||
                    delimiter1 != '/' || delimiter2 != '/') {
                    throw std::invalid_argument("Invalid date format. Use day/month/year (e.g., 1/1/2025).");
                }

                std::tm start_date = {};
                start_date.tm_year = start_year - 1900;
                start_date.tm_mon = start_month - 1;
                start_date.tm_mday = start_day;

                std::tm input_date = {};
                input_date.tm_year = year - 1900;
                input_date.tm_mon = month - 1;
                input_date.tm_mday = day;

                std::time_t start_time = std::mktime(&start_date);
                std::time_t input_time = std::mktime(&input_date);

                if (start_time == -1 || input_time == -1) {
                    throw std::runtime_error("Failed to compute time for the given dates.");
                }

                constexpr int seconds_per_day = 24 * 60 * 60;
                int days_diff = static_cast<int>(std::difftime(input_time, start_time) / seconds_per_day) + 1;

                if (days_diff <= 0) {
                    throw std::out_of_range("Date must be on or after 1/1/2025.");
                }

                if (days_diff > std::numeric_limits<std::uint16_t>::max()) {
                    throw std::overflow_error("Date exceeds the maximum range of uint16_t.");
                }

                this->count_date = static_cast<std::uint16_t>(days_diff);

            }
            std::uint16_t Get_current_count()
            {
                // Get current time as a time_t object
                std::time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());

                // Convert to tm structure safely using localtime_s
                std::tm localTime{};
#ifdef _MSC_VER // For MSVC
                localtime_s(&localTime, &now);
#else // For other compilers
                localtime_r(&now, &localTime);
#endif

                // Calculate the elapsed days since January 1, 2025
                std::tm startTime{};
                startTime.tm_year = StartYear - 1900; // Year since 1900
                startTime.tm_mon = StartMonth - 1;            // January
                startTime.tm_mday = StartDay;           // Day 1

                // Convert start time to time_t
                std::time_t start = std::mktime(&startTime);

                // Calculate the difference in seconds and convert to days
                uint16_t elapsedDays = static_cast<uint16_t>(std::difftime(now, start) / (60 * 60 * 24));

                return elapsedDays;

            }
            m_time GetCurrentTime()
            {
                auto now = std::chrono::system_clock::now();
                std::time_t current_time = std::chrono::system_clock::to_time_t(now);
                std::tm local_time{};  // Allocate a std::tm structure on the stack

                // Use secure local time functions based on the platform
#ifdef _WIN32
    // On Windows, use localtime_s
                if (localtime_s(&local_time, &current_time) != 0) {
                    throw std::runtime_error("Failed to get local time.");
                }
#else
    // On POSIX, use localtime_r
                if (localtime_r(&current_time, &local_time) == nullptr) {
                    throw std::runtime_error("Failed to get local time.");
                }
#endif

                m_time result{};
                result.day = local_time.tm_mday;
                result.month = local_time.tm_mon + 1;
                result.year = local_time.tm_year + 1900;

                return result;
            }
            m_time GetTime(const std::string& str_date)
            {
                m_time time{};

                // Use a stringstream to parse the date
                std::stringstream ss(str_date);
                char delimiter;

                // Extract day, month, and year from the string
                if (!(ss >> time.day >> delimiter && delimiter == '/' && ss >> time.month >> delimiter && delimiter == '/' && ss >> time.year)) {
                    throw std::invalid_argument("Invalid date format. Expected format: DD/MM/YYYY.");
                }

                // Validate the day, month, and year
                if (time.day < 1 || time.day > 31 || time.month < 1 || time.month > 12 || time.year < 1) {
                    throw std::invalid_argument("Invalid date values.");
                }

                return time;
            }
        };
    }
}
#endif // !TIME_I3