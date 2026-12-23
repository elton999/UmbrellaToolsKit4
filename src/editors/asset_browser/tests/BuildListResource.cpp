
#include "../BuildListResource.h"
#include "../../../engine/core/platform/FileSystem.h"
#include <catch2/catch_test_macros.hpp>
#include <string>

class BuildContentTest : public Asset::BuildContentMethod
{
    private:
        int _buildCount = 0;

    public:
        void Build(std::string path) override
        {
            _buildCount++;
        }

        int GetCountContentBuild()
        {
            return _buildCount;
        }
};

class TxtBuildTest : public BuildContentTest
{
};

class JsonBuildTest : public BuildContentTest
{
};

TEST_CASE("build by type")
{
    Asset::BuildListResource listResource = {};
    Asset::AssetBuildSettings assetSettingsTxt = {"1", "content/test.txt", "build/test.txt"};
    Asset::AssetBuildSettings assetSettingsJson = {"2", "content/test.json", "build/test.json"};
    Asset::AssetBuildSettings assetSettingsXml = {"3", "content/test.xml", "build/test.xml"};

    TxtBuildTest txtBuild = {};
    JsonBuildTest jsonBuild = {};

    listResource.AddTypeBuild("txt", &txtBuild);
    listResource.AddTypeBuild("json", &jsonBuild);

    listResource.AddAsset(assetSettingsTxt);
    listResource.AddAsset(assetSettingsJson);
    listResource.AddAsset(assetSettingsXml);

    listResource.BuildAllAssets();

    REQUIRE(txtBuild.GetCountContentBuild() == 1);
    REQUIRE(jsonBuild.GetCountContentBuild() == 1);

    listResource.BuildAsset("1");
    REQUIRE(txtBuild.GetCountContentBuild() == 2);
    REQUIRE(jsonBuild.GetCountContentBuild() == 1);
    listResource.BuildAsset("2");
    REQUIRE(jsonBuild.GetCountContentBuild() == 2);
}

TEST_CASE("build path")
{
    Asset::BuildListResource listResource = {};
    std::string path = "path/build/";
    std::string pathContent = "path/content";

    REQUIRE(listResource.GetBuildPath().empty());
    REQUIRE(listResource.GetContentPath().empty());

    listResource.SetBuidlPath(path);
    listResource.SetContentPath(pathContent);

    REQUIRE(listResource.GetBuildPath().compare(path) == 0);
    REQUIRE(listResource.GetContentPath().compare(pathContent) == 0);
}

TEST_CASE("add build content method")
{
    Asset::BuildListResource listResource = {};
    Asset::BuildContentMethod buildMethod = {};

    REQUIRE_FALSE(listResource.HasTypeBuild("txt"));

    listResource.AddTypeBuild("txt", &buildMethod);

    REQUIRE(listResource.HasTypeBuild("txt"));
}

TEST_CASE("add asset method")
{
    Asset::BuildListResource listResource = {};

    Asset::AssetBuildSettings assetSettings = {"1", "/", "/"};
    Asset::AssetBuildSettings assetSettings2 = {"2", "/", "/"};

    REQUIRE_FALSE(listResource.HasAsset(assetSettings));
    REQUIRE_FALSE(listResource.HasAsset(assetSettings2));
    REQUIRE_FALSE(listResource.HasAssetId("1"));

    listResource.AddAsset(assetSettings);
    listResource.AddAsset(assetSettings2);

    REQUIRE(listResource.HasAsset(assetSettings));
    REQUIRE(listResource.HasAsset(assetSettings2));
    REQUIRE(listResource.HasAssetId("1"));
    REQUIRE(listResource.HasAssetId("2"));

    listResource.RemoveAsset("1");

    REQUIRE_FALSE(listResource.HasAsset(assetSettings));
    REQUIRE_FALSE(listResource.HasAssetId("1"));
    REQUIRE(listResource.HasAssetId("2"));
    REQUIRE(listResource.HasAsset(assetSettings2));
};

TEST_CASE("Load build list resource")
{
    Asset::BuildListResource listResource = {};
    std::string path1 = "content/test.txt";
    std::string path1Build = "build/test.txt";

    std::string path2 = "content/test.json";
    std::string path2Build = "build/test.json";

    Umbrella::FileSystem::Write("Testing/content.rl",
                                "12\n"
                                "content/test.txt\n"
                                "build/test.txt\n"
                                "34\n"
                                "content/test.json\n"
                                "build/test.json\n");

    TxtBuildTest txtBuild = {};
    JsonBuildTest jsonBuild = {};

    listResource.AddTypeBuild("txt", &txtBuild);
    listResource.AddTypeBuild("json", &jsonBuild);

    listResource.Load("Testing/content.rl");

    REQUIRE(listResource.HasAssetId("12"));
    REQUIRE(listResource.HasAssetId("34"));

    REQUIRE(listResource.GetAssetById("12").Path.compare(path1) == 0);
    REQUIRE(listResource.GetAssetById("34").BuildPath.compare(path2Build) == 0);
};
