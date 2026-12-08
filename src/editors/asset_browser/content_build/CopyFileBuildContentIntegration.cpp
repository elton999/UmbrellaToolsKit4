#include "CopyFileBuildContentIntegration.h"
#include <filesystem>
#include <fstream>

void Asset::CopyFileBuildContentIntegration::Build(std::string path)
{
    if (GetBuildPath().empty())
    {
        return;
    }
    std::filesystem::path pathFile = path;

    if (pathFile.has_parent_path())
    {
        std::filesystem::create_directories(pathFile.parent_path());
    }

    std::ifstream from(GetBuildPath(), std::ios::binary);
    std::ofstream to(path, std::ios::binary);

    to << from.rdbuf();
}
