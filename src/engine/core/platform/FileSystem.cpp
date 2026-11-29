#include "FileSystem.h"
#include <filesystem>
#include <fstream>
#include <iostream>

std::string Umbrella::FileSystem::Read(std::string path)
{
    std::string result;
    std::string resultfinal = "";
    std::ifstream File(path);
    bool isFirstLine = true;

    if (!HasPath(path))
    {
        return resultfinal;
    }

    while (std::getline(File, result))
    {
        if (isFirstLine)
            resultfinal = result;
        else
            resultfinal += "\n" + result;

        isFirstLine = false;
    }

    File.close();

    return resultfinal;
}

void Umbrella::FileSystem::Write(std::string path, std::string content)
{
    std::ofstream File(path);

    File << content;

    File.close();
}

bool Umbrella::FileSystem::HasPath(std::string path)
{
    std::filesystem::path filePath = path;

    return std::filesystem::exists(filePath);
}
