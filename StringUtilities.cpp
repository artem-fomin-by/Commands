#include "StringUtilities.h"

#include <algorithm>

std::vector<std::string> split(const std::string &str, const std::string& sep)
{
    auto res = std::vector<std::string>();
    std::size_t start = 0;

    do {
        auto end = str.find(sep, start);
        res.push_back(str.substr(start, end - start));
        start = end + sep.size();
    } while (start != std::string::npos + sep.size());

    return res;
}

std::vector<std::string> split(const std::string &str, char sep)
{
    return split(str, std::string(1, sep));
}

bool tryConvertToInt(const std::string &str, int &out)
{
    if (!std::all_of(str.begin(), str.end(), isdigit))
        return false;

    try {
        out = std::stoi(str);
    }
    catch (...) {
        return false;
    }

    return true;
}
