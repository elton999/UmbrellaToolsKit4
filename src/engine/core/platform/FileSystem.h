#pragma once

#include <string>

namespace Umbrella
{
    class FileSystem
    {
        public:
            static std::string Read(std::string path);
            static void Write(std::string path, std::string content);
            static bool HasPath(std::string path);
    };
}; // namespace Umbrella
