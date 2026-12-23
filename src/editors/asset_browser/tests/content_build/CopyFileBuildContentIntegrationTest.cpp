
#include "../../content_build/CopyFileBuildContentIntegration.h"
#include "../../../../engine/core/platform/FileSystem.h"
#include <catch2/catch_test_macros.hpp>
#include <cstdio>
#include <string>

TEST_CASE("copy item to path build")
{
    std::string pathBuild = "Testing/Temporary/Created/copyFile.txt";
    std::string originalPath = "originalFile.txt";
    std::string content = "content build copy past";

    Umbrella::FileSystem::Write(originalPath, content);

    if (Umbrella::FileSystem::HasPath(pathBuild))
    {
        std::remove(pathBuild.c_str());
    }

    Asset::CopyFileBuildContentIntegration copyFileBuild = {};
    copyFileBuild.SetBuildPath(originalPath);

    copyFileBuild.Build(pathBuild);

    REQUIRE(Umbrella::FileSystem::Read(pathBuild).compare(content) == 0);
}
