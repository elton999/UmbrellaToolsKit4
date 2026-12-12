
#include "../BuildListResource.h"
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

    TxtBuildTest txtBuild = {};
    JsonBuildTest jsonBuild = {};

    listResource.AddTypeBuild("txt", &txtBuild);
    listResource.AddTypeBuild("json", &jsonBuild);

    listResource.AddAsset(assetSettingsTxt);
    listResource.AddAsset(assetSettingsJson);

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
    std::string path = "path/contente/";

    REQUIRE(listResource.GetBuildPath().empty());

    listResource.SetBuidlPath(path);

    REQUIRE(listResource.GetBuildPath().compare(path) == 0);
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
