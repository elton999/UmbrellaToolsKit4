#include "../../../engine/core/platform/FileSystem.h"
#include "../../../engine/core/utils.h"
#include "../AssetsManager.h"
#include <algorithm>
#include <catch2/catch_test_macros.hpp>
#include <string>
#include <vector>

TEST_CASE("Add File")
{
    Asset::AssetManager manager = {};
    Asset::File* newFile1 = new Asset::File{"1", "player.png", "sprites/character/player.png"};
    Asset::File* newFile2 = new Asset::File{"2", "hit.ogg", "songs/sfx/hit.ogg"};
    Asset::File* newFile3 = new Asset::File{"3", "root.file", "root.file"};
    Asset::File* npcFile = new Asset::File{"4", "npc.png", "sprites/character/npc.png"};

    REQUIRE(manager.GetAllFiles().size() == 0);
    REQUIRE_FALSE(manager.HasFile(newFile1->Path));
    REQUIRE_FALSE(manager.HasFileById(newFile2->Id));

    manager.AddFile(newFile1);
    manager.AddFile(newFile2);
    manager.AddFile(newFile3);
    manager.AddFile(npcFile);

    REQUIRE(manager.GetAllFiles().size() == 4);

    REQUIRE(manager.HasFile(newFile1->Path));
    REQUIRE(manager.HasFile(newFile2->Path));
    REQUIRE(manager.HasFile(newFile3->Path));
    REQUIRE(manager.HasFile(npcFile->Path));

    REQUIRE(manager.HasFileById(newFile1->Id));
    REQUIRE(manager.HasFileById(newFile2->Id));
    REQUIRE(manager.HasFileById(newFile3->Id));

    REQUIRE(manager.HasFolder("sprites/character/"));

    manager.RemoveFileById("1");
    manager.RemoveFileById("3");
    REQUIRE_FALSE(manager.HasFileById("1"));
    REQUIRE_FALSE(manager.HasFileById("3"));
    REQUIRE(manager.HasFileById("4"));
    REQUIRE(manager.HasFolder("sprites/character/"));
    manager.RemoveFileById("4");
    REQUIRE_FALSE(manager.HasFileById("4"));
    REQUIRE_FALSE(manager.HasFolder("sprites/character/"));
}

TEST_CASE("Folder Tree navegation")
{
    Asset::AssetManager manager = {};
    Asset::File* newFile1 = new Asset::File{"1", "player.png", "sprites/character/player.png"};
    Asset::File* newFile2 = new Asset::File{"4", "player.png", "sprites/character/npc.png"};
    Asset::File* newFile3 = new Asset::File{"2", "hit.ogg", "songs/sfx/hit.ogg"};
    Asset::File* newFile4 = new Asset::File{"3", "root.file", "root.file"};

    manager.AddFile(newFile1);
    manager.AddFile(newFile2);
    manager.AddFile(newFile3);
    manager.AddFile(newFile4);

    REQUIRE(manager.GetAllFilesFromPath("").size() == 3);
    std::vector<std::string> result = manager.GetAllFilesFromPath("");
    REQUIRE(find(result.begin(), result.end(), "sprites") != result.end());
    REQUIRE(find(result.begin(), result.end(), "songs") != result.end());
    REQUIRE(find(result.begin(), result.end(), "root.file") != result.end());

    result = manager.GetAllFilesFromPath("sprites/character");
    REQUIRE(result.size() == 2);
    REQUIRE(find(result.begin(), result.end(), "player.png") != result.end());
    REQUIRE(manager.GetAllFilesFromPath("sprites/character/player").size() == 0);
    REQUIRE(manager.GetAllFilesFromPath("sprites").size() == 1);
}

TEST_CASE("test GetContentList method")
{
    Asset::AssetManager manager = {};
    Asset::File* newFile1 = new Asset::File{"1", "player.png", "sprites/character/player.png"};
    Asset::File* newFile2 = new Asset::File{"2", "hit1.ogg", "songs/sfx/hit1.ogg"};
    Asset::File* newFile3 = new Asset::File{"3", "hit2.ogg", "songs/sfx/hit2.ogg"};

    manager.AddFile(newFile1);
    manager.AddFile(newFile2);
    manager.AddFile(newFile3);

    std::string content = manager.GetContentList();
    std::vector<std::string> contentVector = Umbrella::Utils_SplitString(content, "\n");

    REQUIRE(contentVector.size() == 6);

    REQUIRE(contentVector[0].compare(newFile1->Id) == 0);
    REQUIRE(contentVector[1].compare(newFile1->Path) == 0);
    REQUIRE(contentVector[2].compare(newFile2->Id) == 0);
    REQUIRE(contentVector[3].compare(newFile2->Path) == 0);
    REQUIRE(contentVector[4].compare(newFile3->Id) == 0);
    REQUIRE(contentVector[5].compare(newFile3->Path) == 0);
}

TEST_CASE("test scanning a folder")
{
    Asset::File* newFile1 = new Asset::File{"1", "player.png", "sprites/character/player.png"};
    Asset::File* newFile2 = new Asset::File{"2", "hit.ogg", "songs/sfx/hit.ogg"};
    Asset::File* newFile3 = new Asset::File{"3", "hit2.ogg", "songs/sfx/hit2.ogg"};

    Umbrella::FileSystem::Write("Testing/ContentTestScan/sprites/player.png", "");
    Umbrella::FileSystem::Write("Testing/ContentTestScan/sprites/npc.png", "");
    Umbrella::FileSystem::Write("Testing/ContentTestScan/songs/sfx/hit.ogg", "");
    Umbrella::FileSystem::Write("Testing/ContentTestScan/songs/music/final.mp3", "");
    Umbrella::FileSystem::Write("Testing/ContentTestScan/rootfile.root", "");

    Asset::AssetManager manager = {};
    manager.AddFile(newFile1);
    manager.AddFile(newFile2);
    manager.AddFile(newFile3);

    REQUIRE(manager.HasFileById(newFile3->Id));

    manager.ScanPath("Testing/contentTestScan/");

    REQUIRE(manager.HasFile("sprites/player.png"));
    REQUIRE(manager.HasFile("sprites/npc.png"));
    REQUIRE(manager.HasFile("songs/music/final.mp3"));
    REQUIRE(manager.HasFile("rootfile.root"));

    REQUIRE_FALSE(manager.HasFile(newFile1->Path));
    REQUIRE(manager.HasFileById(newFile2->Id));
    REQUIRE(manager.HasFile(newFile2->Path));
    REQUIRE_FALSE(manager.HasFileById(newFile3->Id));
}
