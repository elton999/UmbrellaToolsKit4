#include "../../../../src/engine/resources/ContentListResource.h"
#include "../../../../src/engine/core/platform/filesystem.h"
#include "../../../../src/engine/resources/TextResource.h"
#include <catch2/catch_test_macros.hpp>
#include <string>

TEST_CASE("add new type", "[AddNewTypeFile]")
{
    Umbrella::ContentListResource contentList = {};
    REQUIRE_FALSE(contentList.HasTypeFile("txt"));

    Umbrella::TextResource textResource = {};
    contentList.AddNewTypeFile("txt", textResource);

    REQUIRE(contentList.HasTypeFile("txt"));
}

TEST_CASE("Add asset", "[AddAsset]")
{
    Umbrella::ContentListResource contentList = {};

    std::string path = "Testing/Temporary/asset.txt";
    std::string pathFake = "fakeasset.txt";

    Umbrella::FileSystem::Write(path, "content txt");

    REQUIRE_FALSE(contentList.HasAsset(path));
    REQUIRE_FALSE(contentList.HasAsset(pathFake));

    contentList.AddAsset(path);
    contentList.AddAsset(pathFake);

    REQUIRE(contentList.HasAsset(path));
    REQUIRE_FALSE(contentList.HasAsset(pathFake));

    std::string fakePathId = contentList.GetAssetId(pathFake);
    std::string id = contentList.GetAssetId(path);

    REQUIRE(fakePathId.empty());
    REQUIRE_FALSE(id.empty());

    Umbrella::ResourceSettings settings = contentList.GetAssetById(id);

    REQUIRE(settings.Path == path);
    REQUIRE(settings.Types == "txt");
}

TEST_CASE("build path")
{
    Umbrella::ContentListResource contentList = {};
    std::string path = "Testing/Temporary/";

    REQUIRE(contentList.GetBuildPath().empty());

    contentList.SetBuildPath(path);

    REQUIRE(contentList.GetBuildPath() == path);
}

TEST_CASE("content path")
{
    Umbrella::ContentListResource contentList = {};
    std::string path = "Testing/Temporary/";

    REQUIRE(contentList.GetContentPath().empty());

    contentList.SetContentPath(path);

    REQUIRE(contentList.GetContentPath() == path);
}
