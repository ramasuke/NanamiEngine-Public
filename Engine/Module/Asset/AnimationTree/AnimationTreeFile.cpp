#include "AnimationTreeFile.h"

#include <utility>

#include "Engine/Core/Application/Window/Main/Animator/AnimatorWindow.h"
#include "Engine/Module/Exception/Engine_Module_Exception.h"
#include "Engine/Module/Log/NanamiEngine_Module_Log.h"
#include "Engine/Module/Serialization/Engine_Module_SerializationRegistration.h"

NanamiEngine::Module::Asset::AnimationTreeFile::AnimationTreeFile(std::string contentPath)
    : contentPath_(std::move(contentPath))
{

}

std::shared_ptr<NanamiEngine::Module::AnimationTree::AnimationTree> NanamiEngine::Module::Asset::AnimationTreeFile::OnLoadCopyContent() const
{
    try
    {
        return std::make_shared<NanamiEngine::Module::AnimationTree::AnimationTree>(contentPath_);
    }
    catch (const NanamiEngine::Module::Exception::SerializationException& exception)
    {
        // NOTE: 壊れた AnimationTree は「無い」ものとして扱う
        NanamiEngine::Module::LogError("AnimationTreeFile: " + std::string(exception.what()));
        return nullptr;
    }
}

std::string NanamiEngine::Module::Asset::AnimationTreeFile::GetContentPath() const
{
    return contentPath_;
}

void NanamiEngine::Module::Asset::AnimationTreeFile::OnDoubleClick()
{
    const auto animationTree = OnLoadCopyContent();
    if (!animationTree)
        return;

    NanamiEngine::Core::Application::ApplicationBase::OnChangeWindow(NanamiEngine::Core::Application::ApplicationBase::MainWindows().Catch<NanamiEngine::Core::MainWindow::AnimatorWindow>());
    NanamiEngine::Core::Application::ApplicationBase::MainWindows().Catch<NanamiEngine::Core::MainWindow::AnimatorWindow>()->AddContent(animationTree);
}

void NanamiEngine::Module::Asset::AnimationTreeFile::OnSaveCallback()
{
    std::make_shared<NanamiEngine::Module::AnimationTree::AnimationTree>(contentPath_)->OnSave();
}

void NanamiEngine::Module::Asset::AnimationTreeFile::OnDrawGui()
{
    LibCore::ImGuiHelper::OnDrawInputField("contentPath_", contentPath_);
    LibCore::ImGuiHelper::OnDrawInputField("guid_", guid_);
}

#pragma region SerializationMacro
NANAMI_REGISTER_TYPE(NanamiEngine::Module::Asset::AnimationTreeFile, NanamiEngine::Module::Asset::AssetBase);
REGISTER_ASSET(AnimationTreeFile, ANIMATION_TREE_FILE_EXTENSION_LABEL)
REGISTER_CREATABLE_ASSET_EXTENSION("AnimationTree", ANIMATION_TREE_FILE_EXTENSION_LABEL, "Animation")
#pragma endregion
