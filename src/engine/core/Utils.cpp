#include "Utils.h"
#include <sstream>

std::vector<std::string> Umbrella::Utils_SplitString(std::string value, std::string delim)
{
    std::vector<std::string> result = {};
    std::stringstream ss(value);
    std::string token;
    char delim_char = *delim.c_str();

    while (std::getline(ss, token, delim_char))
    {
        if (!token.empty() && token.compare("") != 0)
        {
            result.push_back(token);
        }
    }

    return result;
}
