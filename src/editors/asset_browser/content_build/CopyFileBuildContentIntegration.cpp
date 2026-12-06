#include "CopyFileBuildContentIntegration.h"
#include <fstream>

void Asset::CopyFileBuildContentIntegration::Build(std::string path)
{
    if (GetBuildPath().empty())
    {
        return;
    }

    std::ifstream from(GetBuildPath(), std::ios::binary);
    std::ofstream to(path, std::ios::binary);

    to << from.rdbuf();
}
