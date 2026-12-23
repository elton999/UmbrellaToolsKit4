#include "../../content_build/BuildContentMethod.h"
#include <catch2/catch_test_macros.hpp>
#include <string>

TEST_CASE("Set build path")
{
    Asset::BuildContentMethod buildContentMethod = {};

    std::string path = "path/test/";

    REQUIRE(buildContentMethod.GetBuildPath().empty());
    buildContentMethod.SetBuildPath(path);

    REQUIRE(buildContentMethod.GetBuildPath().compare(path) == 0);
}
