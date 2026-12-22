#include "AssetsManager.h"
#include "../../engine/core/Utils.h"
#include "../../engine/core/debug/Log.h"
#include <list>
#include <vector>

void Asset::AssetManager::AddFile(Asset::File* file)
{
    if (HasFileById(file->Id))
        return;
    if (HasFile(file->Path))
        return;

    _allFiles.push_back(file);
}

bool Asset::AssetManager::HasFile(std::string path)
{
    for (auto item : _allFiles)
    {
        if (item->Path.compare(path) == 0)
        {
            return true;
        }
    }

    return false;
}

bool Asset::AssetManager::HasFileById(std::string id)
{
    for (auto item : _allFiles)
    {
        if (item->Id.compare(id) == 0)
        {
            return true;
        }
    }

    return false;
}

void Asset::AssetManager::RemoveFileById(std::string id)
{
    if (!HasFileById(id))
        return;

    Asset::File* file = nullptr;
    for (auto item : _allFiles)
    {
        if (item->Id.compare(id) == 0)
        {
            file = item;
            break;
        }
    }
    if (file == nullptr)
        return;

    _allFiles.remove(file);

    Asset::FolderTree* folderTree = _directoryNavegation;

    std::vector<std::string> pathWithoutFile = Umbrella::Utils_SplitString(file->Path, file->Name);

    auto folder = GetFolderTreeByPath(pathWithoutFile[0]);
    if (folder->Valid)
    {
        folder->Files.remove(file);
    }
}

void Asset::AssetManager::ScanPath(std::string path)
{
}

std::list<Asset::File*> Asset::AssetManager::GetAllFiles()
{
    return _allFiles;
}

bool Asset::AssetManager::HasFolder(std::string path)
{
    Asset::FolderTree* folder = GetFolderTreeByPath(path);
    return folder->Valid;
}

Asset::FolderTree* Asset::AssetManager::GetFolderTreeByPath(std::string path)
{
    bool hasFoundFolder = false;
    int tryCount = 0;
    int maxTry = 500;
    int pathIndex = 0;
    Asset::FolderTree* folderTree = _directoryNavegation;

    std::vector<std::string> pathByfolders = Umbrella::Utils_SplitString(path, "/");

    while (!hasFoundFolder)
    {
        if (pathIndex >= pathByfolders.size() - 1)
        {
            hasFoundFolder = true;
            return folderTree;
        }

        std::string folderName = pathByfolders[pathIndex];
        for (Asset::FolderTree* folder : folderTree->Folder)
        {
            if (folder->Name.compare(folderName) == 0)
            {
                folderTree = folder;
            }
        }
        // try avoid infite loop; so anoying
        tryCount++;
        if (tryCount >= maxTry)
        {
            Log::MsgError("path not found");
            hasFoundFolder = true;
            return {};
        }
    }

    return {};
}

std::string Asset::AssetManager::GetContentList()
{
    return "";
}
