#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <string>
#include <unordered_map>

#include "Engine/Module/Color/Color32.h"
#include "Engine/Module/LifeCycleCallback/EnableAsset/IEnablableAsset.h"
#include "Engine/Module/Asset/AssetBase.h"
#include "Engine/Module/Asset/Factory/AssetFactory.h"
#include "Engine/Core/Platform/Handle/DxHandle.h"

namespace NanamiEngine::Module::Asset
{
    class NANAMI_API TtfFontFile final : public AssetBase,
                              public LifeCycleCallback::IEnablableAsset
    {
    public:
        explicit TtfFontFile(std::string contentPath = "");
        ~TtfFontFile() override;
        TtfFontFile(const TtfFontFile&)            = delete;
        TtfFontFile& operator=(const TtfFontFile&) = delete;

        [[nodiscard]] const Guid& GetGuid       () const override { return guid_; }
        [[nodiscard]] std::string GetContentPath() const override { return contentPath_; }
        [[nodiscard]] Platform::FontHandle DxLibHandle   () const          { return dxLibHandle_;    }
        [[nodiscard]] int         Size          () const          { return size_;           }
        [[nodiscard]] const Color32& EdgeColor  () const          { return edgeColor_;      }
        // NOTE: 同じ書体を pixelSize で作ったハンドル。縮小描画だと細い線が欠けるので、画面上の大きさで作って原寸で描く
        [[nodiscard]] Platform::FontHandle HandleForPixelSize(int pixelSize);

    private:
        void OnEnableAsset() override;
        void OnRenamed(const std::string& newContentPath) override { contentPath_ = newContentPath; }

        std::string contentPath_;
        std::string fontName_;
        int size_;
        int thickness_;
        int fontType_;
        // NOTE: fontType_ が EDGE 系のときだけ有効
        int edgeSize_;
        Color32 edgeColor_;

        Guid guid_;
        Platform::FontHandle dxLibHandle_ = Platform::FontHandle::Invalid();
        std::unordered_map<int, Platform::FontHandle> sizedHandles_;
        // NOTE: AddFontResourceExA に成功したパスで、空なら未登録。Rename 後も同じパスで解除するため別に持つ
        std::string addedFontResourcePath_;

#pragma region Serialization Function
    public:
        void OnDrawGui()
        {
            LibCore::ImGuiHelper::OnDrawInputField("fontName_", fontName_);
            LibCore::ImGuiHelper::OnDrawInputField("size_", size_);
            LibCore::ImGuiHelper::OnDrawInputField("thickness_", thickness_);
            LibCore::ImGuiHelper::OnDrawInputField("fontType_", fontType_);
            LibCore::ImGuiHelper::OnDrawInputField("edgeSize_", edgeSize_);
            LibCore::ImGuiHelper::OnDrawInputField("edgeColor_", edgeColor_);
            LibCore::ImGuiHelper::OnDrawInputField("guid_", guid_);
            ImGui::Text("dxLibHandle_: %d", dxLibHandle_.AsPrimitive());
        }
        
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<AssetBase>(this));
            if (version == 0) archive(cereal::base_class<LifeCycleCallback::IEnablableAsset>(this));
            archive(CEREAL_NVP(fontName_));
            archive(CEREAL_NVP(size_));
            archive(CEREAL_NVP(thickness_));
            archive(CEREAL_NVP(fontType_));
            archive(CEREAL_NVP(guid_));
            archive(CEREAL_NVP(contentPath_));
            archive(CEREAL_NVP(edgeSize_));
            archive(CEREAL_NVP(edgeColor_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<AssetBase>(this));
            if (version == 0) archive(cereal::base_class<LifeCycleCallback::IEnablableAsset>(this));
            if (version >= 0) archive(CEREAL_NVP(fontName_));
            if (version >= 0) archive(CEREAL_NVP(size_));
            if (version >= 0) archive(CEREAL_NVP(thickness_));
            if (version >= 0) archive(CEREAL_NVP(fontType_));
            if (version >= 0) archive(CEREAL_NVP(guid_));
            // NOTE: 旧版のハンドル値。メンバに入れるとデストラクタで解放してしまうので読み捨てる
            int legacyDxLibHandle = -1;
            if (version <= 1) archive(cereal::make_nvp("dxLibHandle_", legacyDxLibHandle));
            if (version >= 3) archive(CEREAL_NVP(contentPath_));
            if (version >= 4) archive(CEREAL_NVP(edgeSize_));
            if (version >= 4) archive(CEREAL_NVP(edgeColor_));
        }
#pragma endregion
    };
}

#pragma region SerializationMacro
CEREAL_CLASS_VERSION(NanamiEngine::Module::Asset::TtfFontFile, 4);
#pragma endregion
