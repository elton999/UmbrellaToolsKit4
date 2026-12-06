#pragma once
#include <string>

namespace Asset
{
    class BuilContentMethod
    {
        private:
            std::string _path = "";

        public:
            void SetBuildPath(std::string path)
            {
                _path = path;
            }
            std::string GetBuildPath()
            {
                return _path;
            }
            virtual void Build(std::string path) {}
    };
} // namespace Asset
