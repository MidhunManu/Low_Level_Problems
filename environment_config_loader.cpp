
#include <algorithm>
#include <string>
#include <unordered_map>
#include <vector>
#include <optional>
#include <charconv>
#include <cctype>

class ConfigLoader
{
private:
    std::unordered_map<std::string, std::string> m_map;

    template <typename T>
    std::optional<T> get(const std::string &key)
    {
        auto it = m_map.find(key);

        if (it == m_map.end())
            return std::nullopt;

        T result{};

        auto [ptr, ec] = std::from_chars(
            it->second.data(),
            it->second.data() + it->second.size(),
            result);

        if (ec != std::errc{} ||
            ptr != it->second.data() + it->second.size())
            return std::nullopt;

        return result;
    }

    std::string lowercase(const std::string &str)
    {
        std::string result = str;

        std::transform(result.begin(), result.end(), result.begin(),
                       [](unsigned char c)
                       {
                           return std::tolower(c);
                       });

        return result;
    }

public:
    void load(const std::vector<std::string> &env_data)
    {
        for (const auto &entry : env_data)
        {
            const auto pos = entry.find('=');

            if (pos == std::string::npos)
                continue;

            m_map[entry.substr(0, pos)] = entry.substr(pos + 1);
        }
    }

    int get_int(const std::string &key, int default_val)
    {
        auto val = get<int>(key);
        return val.value_or(default_val);
    }

    double get_double(const std::string &key, double default_val)
    {
        auto val = get<double>(key);
        return val.value_or(default_val);
    }

    bool get_bool(const std::string &key, bool default_val)
    {
        auto it = m_map.find(key);

        if (it == m_map.end())
            return default_val;

        const std::string val = lowercase(it->second);

        if (val == "true" || val == "1")
            return true;

        if (val == "false" || val == "0")
            return false;

        return default_val;
    }

    std::string get_string(const std::string &key,
                           const std::string &default_val)
    {
        auto it = m_map.find(key);

        return it != m_map.end() ? it->second : default_val;
    }
};
