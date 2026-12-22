#include "FileSystem.h"
#include <boost/filesystem.hpp>
#include <fstream>
#include <sys/stat.h>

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
    boost::filesystem::path pathFile = path;

    if (pathFile.has_parent_path())
    {
        boost::filesystem::create_directories(pathFile.parent_path());
    }

    std::ofstream File(path);

    File << content;

    File.close();
}

bool Umbrella::FileSystem::HasPath(std::string path)
{
    const char* file = path.c_str();

    struct stat sb;

    return stat(file, &sb) == 0 && !(sb.st_mode & S_IFDIR);
}
