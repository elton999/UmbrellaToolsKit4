#include "AssetsManager.h"
#include "../../engine/core/UniqueId.h"
#include "../../engine/core/Utils.h"
#include "../../engine/core/debug/Log.h"
#include "boost/filesystem/directory.hpp"
#include "boost/filesystem/path.hpp"
#include <algorithm>
#include <boost/filesystem.hpp>
#include <list>
#include <set>
#include <sys/stat.h>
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
}

void Asset::AssetManager::ScanPath(std::string path)
{
    Log::Msg("Scanning path:");
    Log::Msg(path);
    Log::Msg("...");

    std::vector<std::string> files = {};

    for (boost::filesystem::recursive_directory_iterator end, dir(path); dir != end; ++dir)
    {
        if (!dir->is_directory())
        {
            std::string filename = dir->path().string();
            filename = filename.erase(0, path.size());
            std::replace(filename.begin(), filename.end(), '\\', '/');
            Log::Msg(filename);
            files.push_back(filename);
        }
    }

    std::list<Asset::File*> newFiles = {};
    for (auto item : _allFiles)
    {
        if (find(files.begin(), files.end(), item->Path) != files.end())
        {
            newFiles.push_back(item);
            Log::Msg(item->Path);
        }
    }
    _allFiles.clear();
    _allFiles = newFiles;

    for (std::string filePath : files)
    {
        Asset::File* file = new Asset::File{Umbrella::UniqueId::GetId(), filePath};
        AddFile(file);
    }
}

std::list<Asset::File*> Asset::AssetManager::GetAllFiles()
{
    return _allFiles;
}

bool Asset::AssetManager::HasFolder(std::string path)
{
    return GetAllFilesFromPath(path).size() > 0;
}

std::vector<std::string> Asset::AssetManager::GetAllFilesFromPath(std::string path)
{
    std::set<std::string> result = {};

    if (path.compare("") == 0)
    {
        for (auto file : _allFiles)
        {
            std::vector<std::string> folders = Umbrella::Utils_SplitString(file->Path, "/");
            result.insert(folders[0]);
        }
        return {result.begin(), result.end()};
    }

    std::vector<std::string> foldersTofind = Umbrella::Utils_SplitString(path, "/");

    for (auto file : _allFiles)
    {
        std::vector<std::string> folders = Umbrella::Utils_SplitString(file->Path, "/");
        if (folders.size() > foldersTofind.size())
        {
            for (int folderIndex = 0; folderIndex < foldersTofind.size(); folderIndex++)
            {
                std::string correntFolder = folders[folderIndex];
                std::string folderToFind = foldersTofind[folderIndex];

                if (correntFolder.compare(folderToFind) != 0)
                {
                    break;
                }

                if (folderIndex == foldersTofind.size() - 1)
                {
                    result.insert(folders[folderIndex + 1]);
                }
            }
        }
    }

    return {result.begin(), result.end()};
}

std::string Asset::AssetManager::GetContentList()
{
    Log::Msg("Creating Content List ...");
    std::string result;
    for (auto item : _allFiles)
    {
        result += item->Id;
        result += "\n";
        result += item->Path;
        result += "\n";
    }
    Log::Msg(result);
    return result;
}
