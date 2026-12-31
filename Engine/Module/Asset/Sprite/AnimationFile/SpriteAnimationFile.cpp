#include "SpriteAnimationFile.h"

#include <DxLib.h>
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

namespace NanamiEngine::Module::Asset
{
    SpriteAnimationFile::SpriteAnimationFile(std::string contentPath)
        : contentPath_(std::move(contentPath))
    {
    }

    SpriteAnimationFile::~SpriteAnimationFile()
    {
        ReleaseSprites();
    }

    void SpriteAnimationFile::OnEnableAsset()
    {
        LoadSprite();
    }

    void SpriteAnimationFile::OnSaveCallback()
    {
        LoadSprite();
    }

    void SpriteAnimationFile::LoadSprite()
    {
        // NOTE: Save のたびに OnSaveCallback から読み直されるので、前回分を解放してから読み込む
        ReleaseSprites();

        switch (sourceType_)
        {
        case AnimationSourceType::Individual:
            break;
        case AnimationSourceType::SpriteSheet:
            std::vector<int> handles(splitCount_, -1);
            if (LoadDivGraph(sprite_->GetContentPath().c_str(),
                splitCount_,
                splitXCount_,
                splitYCount_,
                splitSizeX_,
                splitSizeY_,
                handles.data()) != -1)
            {
                for (const int handle : handles)
                    spritesDxlibHandle_.emplace_back(handle);
            }
            break;
        }
    }

    void SpriteAnimationFile::ReleaseSprites()
    {
        for (const auto handle : spritesDxlibHandle_)
        {
            if (handle.IsValid())
                DeleteGraph(handle.AsPrimitive());
        }
        spritesDxlibHandle_.clear();
    }

    void SpriteAnimationFile::OnDrawGui()
    {
        const char* items[] = { "Individual", "SpriteSheet" };
        int current = static_cast<int>(sourceType_);
        if (ImGui::Combo("Source Type", &current, items, IM_ARRAYSIZE(items)))
        {
            sourceType_ = static_cast<AnimationSourceType>(current);
        }

        switch (sourceType_)
        {
        case AnimationSourceType::Individual:
            LibCore::ImGuiHelper::OnDrawInputField("spriteFiles_", sprites_, [this]
            {
                if (ImGui::Button("Add"))
                    sprites_.emplace_back();
            });
            break;
        case AnimationSourceType::SpriteSheet:
            LibCore::ImGuiHelper::OnDrawInputField("sprite_", sprite_);
            LibCore::ImGuiHelper::OnDrawInputField("splitCount_", splitCount_);
            LibCore::ImGuiHelper::OnDrawInputField("splitXCount_", splitXCount_);
            LibCore::ImGuiHelper::OnDrawInputField("splitYCount_", splitYCount_);
            LibCore::ImGuiHelper::OnDrawInputField("splitX_", splitSizeX_);
            LibCore::ImGuiHelper::OnDrawInputField("splitY_", splitSizeY_);
            break;
        }
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(NanamiEngine::Module::Asset::SpriteAnimationFile, NanamiEngine::Module::Asset::AssetBase);
REGISTER_ASSET(SpriteAnimationFile, SPRITE_ANIMATION_FILE_EXTENSION_LABEL)
REGISTER_CREATABLE_ASSET_EXTENSION("SpriteAnimation", SPRITE_ANIMATION_FILE_EXTENSION_LABEL, "Animation")
#pragma endregion
