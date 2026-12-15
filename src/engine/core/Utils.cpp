#include <iostream>
#include <istream>
#include <sstream>
#include <string>
#include <vector>

std::vector<std::string> utils_splitString(std::string value, std::string delim)
{
    std::vector<std::string> result = {};
    std::stringstream ss(value);
    std::string token;
    char delim_char = *delim.c_str();

    while (std::getline(ss, token, delim_char))
    {
        result.push_back(token);
    }

    return result;
}
