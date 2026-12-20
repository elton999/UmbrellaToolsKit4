#include "CopyFileBuildContentIntegration.h"
#include <filesystem>
#include <fstream>
#include <boost/filesystem.hpp>

void Asset::CopyFileBuildContentIntegration::Build(std::string path)
{
    if (GetBuildPath().empty())
    {
        return;
    }
    boost::filesystem::path pathFile = path;
    
    if (pathFile.has_parent_path())
    {
        boost::filesystem::create_directories(pathFile.parent_path());
    }

    std::ifstream from(GetBuildPath(), std::ios::binary);
    std::ofstream to(path, std::ios::binary);

    to << from.rdbuf();
}
