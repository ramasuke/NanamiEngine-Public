#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <string>
#include <vector>

#include "Engine/Core/Object/IObject.h"
#include "Engine/Core/FileSystem/File/File.h"

namespace NanamiEngine::Core::FileSystem
{
    class NANAMI_API Directory final
    {
    public:
        explicit Directory(const std::string& ownPath);
        void OnSave();
        void AddFile(const File& file);
        Directory& AddDirectory();


        [[nodiscard]] const std::string& GetPath() const       { return ownPath_;     }
        [[nodiscard]] const std::string& GetName() const       { return name_;        }
        [[nodiscard]] std::vector<Directory>& GetDirectories() { return directories_; }
        [[nodiscard]] std::vector<File>& Files()               { return files_;       }

    private:
        std::string ownPath_;
        std::string name_;
        std::vector<Directory> directories_;
        std::vector<File> files_;
    };
}