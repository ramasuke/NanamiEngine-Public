#include "MV1File.h"
#include <DxLib.h>

#include "Engine/Core/Application/Window/Main/ModelView/ModelViewWindow.h"
#include "Engine/Module/Log/NanamiEngine_Module_Log.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

namespace NanamiEngine::Module::Asset
{
    Mv1File::Mv1File(const std::string& contentPath)
        : contentPath_(contentPath)
    {
    }

    Mv1File::~Mv1File()
    {
        if (!dxLibHandle_.IsValid())
            return;

        // NOTE: LoadDxLibHandle で複製されたモデルは DxLib 側で基底データを参照カウントしているため、元を先に消しても壊れない
        MV1DeleteModel(dxLibHandle_.AsPrimitive());
    }

    void Mv1File::OnEnableAsset() { }

    void Mv1File::RequestLoad() const
    {
        // NOTE: 読み込みに失敗したファイルを毎回読み直さないよう、Unload されるまでは 1 回だけ試す
        if (isLoadAttempted_)
            return;

        isLoadAttempted_ = true;
        dxLibHandle_ = Platform::ModelHandle(MV1LoadModel(contentPath_.c_str()));
    }

    void Mv1File::Unload()
    {
        // NOTE: 複製済みのモデルは DxLib 側の参照カウントで生き残る
        if (dxLibHandle_.IsValid())
            MV1DeleteModel(dxLibHandle_.AsPrimitive());

        dxLibHandle_     = Platform::ModelHandle::Invalid();
        isLoadAttempted_ = false;
    }

    void Mv1File::OnDoubleClick()
    {
        // NOTE: AddContent には自身の shared_ptr が必要なので ObjectRegistry から引く
        const auto self = Core::Application::ApplicationBase::ObjectRegistry().Catch<Mv1File>(guid_).lock();
        if (!self)
        {
            LogError("Mv1File: ObjectRegistry に未登録のため開けません: " + contentPath_);
            return;
        }

        const auto window = Core::Application::ApplicationBase::MainWindows().Catch<Core::MainWindow::ModelViewWindow>();
        // WARNING: ComponentGroup::Add<T> はカレント MainWindow の LifeCycle に登録するため、AddContent より先に切り替える
        Core::Application::ApplicationBase::OnChangeWindow(window);

        if (window->Contains(guid_))
        {
            window->Select(guid_);
            return;
        }
        window->AddContent(self);
    }

    bool Mv1File::IsLoadCompleted() const
    {
        RequestLoad();
        // NOTE: 非同期ロード中は dxLibHandle_ が -1 ではないので CheckHandleASyncLoad で完了を判定する。TRUE ならまだロード中
        return dxLibHandle_.IsValid() && CheckHandleASyncLoad(dxLibHandle_.AsPrimitive()) == FALSE;
    }

    void Mv1File::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("contentPath_", contentPath_);
        LibCore::ImGuiHelper::OnDrawInputField("guid_", guid_);
        ImGui::Text("dxLibHandle_: %d", dxLibHandle_.AsPrimitive());
    }

    Platform::ModelHandle Mv1File::LoadDxLibHandle() const
    {
        const int useASyncLoad = GetUseASyncLoadFlag();
        SetUseASyncLoadFlag(FALSE);
        RequestLoad();
        // NOTE: IsLoadCompleted が先に非同期で読み始めていると元がまだロード中で、複製すると中身の無いハンドルになる
        if (dxLibHandle_.IsValid() && CheckHandleASyncLoad(dxLibHandle_.AsPrimitive()) == TRUE)
            WaitHandleASyncLoad(dxLibHandle_.AsPrimitive());
        const auto handle = dxLibHandle_.IsValid() ? Platform::ModelHandle(MV1DuplicateModel(dxLibHandle_.AsPrimitive())) : Platform::ModelHandle::Invalid();
        SetUseASyncLoadFlag(useASyncLoad);
        return handle;
    }

    const Guid& Mv1File::GetGuid        () const { return guid_; }
    std::string Mv1File::GetContentPath () const { return contentPath_; }
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(NanamiEngine::Module::Asset::Mv1File, NanamiEngine::Module::Asset::AssetBase);
NANAMI_REGISTER_POLYMORPHIC_RELATION(NanamiEngine::Module::LifeCycleCallback::IEnablableAsset, NanamiEngine::Module::Asset::Mv1File);
REGISTER_ASSET(Mv1File, ".mv1")
#pragma endregion
