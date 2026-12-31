#include "SpriteFile.h"
#include <DxLib.h>
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

namespace NanamiEngine::Module::Asset
{
    SpriteFile::SpriteFile(std::string contentPath)
        : contentPath_(std::move(contentPath))
    {
    }

    SpriteFile::~SpriteFile()
    {
        if (!dxLibId_.IsValid())
            return;

        DeleteGraph(dxLibId_.AsPrimitive());
    }

    void SpriteFile::OnEnableAsset()
    {
    }

    Platform::GraphHandle SpriteFile::GetDxLibHandle() const
    {
        if (!isLoadAttempted_)
        {
            const int useASyncLoad = GetUseASyncLoadFlag();
            SetUseASyncLoadFlag(FALSE);
            RequestLoad();
            SetUseASyncLoadFlag(useASyncLoad);
        }
        return dxLibId_;
    }

    void SpriteFile::RequestLoad() const
    {
        // NOTE: 読み込みに失敗したファイルを毎フレーム読み直さないよう、Unload されるまでは 1 回だけ試す
        if (isLoadAttempted_)
            return;

        isLoadAttempted_ = true;
        dxLibId_ = LoadGraph();
    }

    void SpriteFile::Unload()
    {
        if (dxLibId_.IsValid())
            DeleteGraph(dxLibId_.AsPrimitive());

        dxLibId_         = Platform::GraphHandle::Invalid();
        isLoadAttempted_ = false;
    }

    Platform::GraphHandle SpriteFile::LoadGraph() const
    {
        return Platform::GraphHandle(DxLib::LoadGraph(contentPath_.c_str()));
    }

    void SpriteFile::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("contentPath_", contentPath_);
        LibCore::ImGuiHelper::OnDrawInputField("guid_", guid_);
        ImGui::Text(("dxLibId: " + std::to_string(dxLibId_.AsPrimitive())).c_str());
    }

    std::string SpriteFile::GetContentPath() const
    {
        return contentPath_;
    }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(NanamiEngine::Module::Asset::SpriteFile, NanamiEngine::Module::Asset::AssetBase);
NANAMI_REGISTER_POLYMORPHIC_RELATION(NanamiEngine::Module::LifeCycleCallback::IEnablableAsset, NanamiEngine::Module::Asset::SpriteFile);
REGISTER_ASSET(SpriteFile, ".png")
#pragma endregion
