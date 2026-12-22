#pragma once
#include <list>
#include <string>
#include <vector>

namespace Asset
{
    struct File
    {
            std::string Id;
            std::string Name;
            std::string Path;
    };

    class AssetManager
    {
        private:
            std::list<File*> _allFiles = {};

        public:
            void AddFile(File* file);
            bool HasFile(std::string path);
            bool HasFileById(std::string id);
            void RemoveFileById(std::string id);

            void ScanPath(std::string path);
            std::list<File*> GetAllFiles();
            bool HasFolder(std::string path);
            std::string GetContentList();
            std::vector<std::string> GetAllFilesFromPath(std::string path);
    };
} // namespace Asset
