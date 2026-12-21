#include <vector>
#include <string>
#include <array>
#include <ranges>
#include <charconv>
#include <cmath>
#include <string_view>
#include <sstream>

class CpuMonitor
{
public:
    double calculateUsage(
        const std::string &stat1,
        const std::string &stat2,
        double elapsed_time,
        double hertz)
    {
        std::array<int, 2> stat1Time = extractTime(stat1);
        std::array<int, 2> stat2Time = extractTime(stat2);

        if (stat2Time[0] < stat1Time[0] || stat2Time[1] < stat1Time[1])
            throw std::runtime_error("Invalid CPU counter delta");

        int deltaU = std::abs(stat1Time[0] - stat2Time[0]);
        int deltaS = std::abs(stat1Time[1] - stat2Time[1]);
        return ((deltaU + deltaS) / (hertz * elapsed_time)) * 100;
    }

private:
    int toInt(std::string_view str)
    {
        int result {};
        auto [ptr, ec] = std::from_chars(
            str.data(),
            str.data() + str.size(),
            result
        );

        if (ec != std::errc{} || ptr != str.data() + str.size())
            throw std::invalid_argument("invalid integer");

        return result;
    }

    std::array<int, 2> extractTime(const std::string& stat)
    {
        auto pos = stat.find_last_of(")");
        if (pos == std::string::npos)
            throw std::runtime_error("Invalid Stat");
        
        std::stringstream stream(stat.substr(pos + 1));
        std::string field;

        for (int i = 0; i < 11; ++i)
        {
            stream >> field;
        }

        int utime, stime;
        if (!(stream >> utime >> stime))
            throw std::runtime_error("Invalid CPU counters");
            
        return {utime, stime};
    }
};
