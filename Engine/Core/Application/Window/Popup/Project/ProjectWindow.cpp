#include "ProjectWindow.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <ranges>
#include <string_view>

#include <Windows.h>
#include <shellapi.h>
#pragma comment(lib, "Shell32.lib")

#include "Engine/Module/Asset/AnimationTree/AnimationTreeFile.h"
#include "Engine/Core/FileSystem/Directory/Directory.h"
#include "Engine/Core/FileSystem/DraggingHand/EditorDraggingHand.h"
#include "Engine/Core/Application/ApplicationBase.h"
#include "Engine/Core/Application/Configuration/CodeEditor/ApplicationConfiguration_CodeEditor.h"
#include "Engine/Module/Exception/Engine_Module_Exception.h"
#include "Engine/Module/Gui/StaticReflection/Engine_Module_StaticReflection.h"
#include "Engine/Module/Log/NanamiEngine_Module_Log.h"
#include "Engine/Core/Application/Window/Popup/Inspector/InspectorWindow.h"

namespace
{
    bool ContainsCaseInsensitive(const std::string_view haystack, const std::string_view needle)
    {
        if (needle.empty())
            return true;

        const auto equalsIgnoreCase = [](const char lhs, const char rhs)
        {
            return std::tolower(static_cast<unsigned char>(lhs)) ==
                   std::tolower(static_cast<unsigned char>(rhs));
        };

        return !std::ranges::search(haystack, needle, equalsIgnoreCase).empty();
    }

    bool IsValidFileStem(const std::string_view stem)
    {
        if (stem.empty())
            return false;

        constexpr std::string_view forbidden = "\\/:*?\"<>|";
        return stem.find_first_of(forbidden) == std::string_view::npos;
    }

    bool EqualsCaseInsensitive(const std::string_view lhs, const std::string_view rhs)
    {
        return lhs.size() == rhs.size() && ContainsCaseInsensitive(lhs, rhs);
    }

    // NOTE: 同じディレクトリに、大文字小文字を無視して同名のファイルが既にあるか
    bool IsStemTaken(
        NanamiEngine::Core::FileSystem::Directory& directory,
        const NanamiEngine::Core::FileSystem::File& file,
        const std::string_view newStem,
        const std::string_view extension)
    {
        const std::string newFileName = std::string(newStem) + std::string(extension);

        for (auto& other : directory.Files())
        {
            if (&other != &file && EqualsCaseInsensitive(other.GetName(), newFileName))
                return true;
        }
        return false;
    }

    NanamiEngine::Core::FileSystem::Directory* FindDirectoryContainingAsset(
        NanamiEngine::Core::FileSystem::Directory& directory,
        const ::Guid& guid)
    {
        for (auto& file : directory.Files())
        {
            if (file.GetContent() && file.GetContent()->GetGuid() == guid)
                return &directory;
        }

        for (auto& child : directory.GetDirectories())
        {
            if (auto* found = FindDirectoryContainingAsset(child, guid))
                return found;
        }

        return nullptr;
    }

    NanamiEngine::Core::FileSystem::Directory* FindDirectoryByPath(
        NanamiEngine::Core::FileSystem::Directory& directory,
        const std::string& path)
    {
        if (directory.GetPath() == path)
            return &directory;

        for (auto& child : directory.GetDirectories())
        {
            if (auto* found = FindDirectoryByPath(child, path))
                return found;
        }

        return nullptr;
    }

    // NOTE: 区切り文字の違いを無視して、祖先か同一かを判定する
    bool IsAncestorOrSame(const std::filesystem::path& ancestor, const std::filesystem::path& target)
    {
        auto ancestorIt = ancestor.begin();
        auto targetIt = target.begin();
        for (; ancestorIt != ancestor.end(); ++ancestorIt, ++targetIt)
        {
            if (targetIt == target.end() || *ancestorIt != *targetIt)
                return false;
        }
        return true;
    }

    void OpenDirectoryInExplorer(const NanamiEngine::Core::FileSystem::Directory& directory)
    {
        try
        {
            const std::filesystem::path absolutePath = std::filesystem::absolute(directory.GetPath());
            const HINSTANCE result = ShellExecuteW(
                nullptr,
                L"open",
                absolutePath.c_str(),
                nullptr,
                nullptr,
                SW_SHOWNORMAL);

            if (reinterpret_cast<INT_PTR>(result) <= 32)
            {
                NanamiEngine::Module::LogError("ProjectWindow: Explorerでの表示に失敗しました: " + absolutePath.string());
            }
        }
        catch (const std::exception& exception)
        {
            NanamiEngine::Module::LogError("ProjectWindow: Explorerでの表示に失敗しました: " + std::string(exception.what()));
        }
    }

    bool IsCodeFile(const NanamiEngine::Core::FileSystem::File& file)
    {
        constexpr std::string_view codeExtensions[] = { ".cpp", ".h", ".hpp", ".c", ".cc", ".cxx", ".inl" };

        const std::string extension = std::filesystem::path(file.GetName()).extension().string();
        return std::ranges::any_of(codeExtensions, [&extension](const std::string_view codeExtension)
        {
            return EqualsCaseInsensitive(extension, codeExtension);
        });
    }

    void OpenFileInCodeEditor(const NanamiEngine::Core::FileSystem::File& file)
    {
        using NanamiEngine::Core::Application::Configuration::CodeEditorConfiguration;

        try
        {
            const std::filesystem::path absolutePath   = std::filesystem::absolute(file.GetPath());
            const std::filesystem::path executablePath = CodeEditorConfiguration::ExecutablePath();
            const std::wstring          arguments      = CodeEditorConfiguration::BuildArguments(absolutePath);

            const HINSTANCE result = ShellExecuteW(
                nullptr,
                L"open",
                executablePath.c_str(),
                arguments.c_str(),
                nullptr,
                SW_SHOWNORMAL);

            if (reinterpret_cast<INT_PTR>(result) <= 32)
            {
                NanamiEngine::Module::LogError(
                    "ProjectWindow: " + std::string(CodeEditorConfiguration::DisplayName()) +
                    "で開けませんでした（Config > Code Editor の実行ファイルを確認してください）: " + absolutePath.string());
            }
        }
        catch (const std::exception& exception)
        {
            NanamiEngine::Module::LogError("ProjectWindow: コードエディタで開けませんでした: " + std::string(exception.what()));
        }
    }

    void DrawFileEntry(
        NanamiEngine::Core::FileSystem::Directory& owningDirectory,
        NanamiEngine::Core::FileSystem::File& file,
        NanamiEngine::Core::FileSystem::EditorDraggingHand& draggingHand,
        NanamiEngine::Core::PopupWindow::FileRenameState& renameState,
        const std::optional<::Guid>& highlightedAssetGuid,
        const bool scrollToHighlightPending)
    {
        namespace FileSystem = NanamiEngine::Core::FileSystem;

        const std::string& name = file.GetName();

        ImGui::PushID(&file);

        const bool isRenaming = renameState.targetPath == file.GetPath();

        if (isRenaming)
        {
            if (renameState.justStarted)
            {
                ImGui::SetKeyboardFocusHere();
                renameState.justStarted = false;
            }

            ImGui::SetNextItemWidth(-1);
            const bool confirmed = ImGui::InputText(
                "##Rename",
                renameState.buffer,
                sizeof(renameState.buffer),
                ImGuiInputTextFlags_EnterReturnsTrue | ImGuiInputTextFlags_AutoSelectAll);

            if (confirmed)
            {
                const std::string extension = std::filesystem::path(name).extension().string();
                if (IsValidFileStem(renameState.buffer) &&
                    !IsStemTaken(owningDirectory, file, renameState.buffer, extension))
                {
                    file.Rename(std::string(renameState.buffer) + extension);
                }
                renameState.targetPath.clear();
            }
            else if (ImGui::IsItemDeactivated())
            {
                // NOTE: Escape またはフォーカスロストでキャンセル
                renameState.targetPath.clear();
            }

            ImGui::PopID();
            return;
        }

        const bool isHighlighted =
            highlightedAssetGuid.has_value() &&
            file.GetContent() &&
            file.GetContent()->GetGuid() == *highlightedAssetGuid;

        if (ImGui::Selectable(name.c_str(), isHighlighted))
        {
            file.OnClick();
        }

        if (isHighlighted && scrollToHighlightPending)
        {
            ImGui::SetScrollHereY(0.3f);
        }

        if (ImGui::BeginPopupContextItem())
        {
            if (IsCodeFile(file))
            {
                const std::string openLabel =
                    "Open in " + std::string(NanamiEngine::Core::Application::Configuration::CodeEditorConfiguration::DisplayName());
                if (ImGui::MenuItem(openLabel.c_str()))
                {
                    OpenFileInCodeEditor(file);
                }
            }

            if (ImGui::MenuItem("Copy"))
            {
                try
                {
                    owningDirectory.AddFile(file.Copy());
                }
                catch (const NanamiEngine::Module::Exception::NanamiException& exception)
                {
                    // NOTE: Copy はコピー元を読み直すので、壊れたファイルはここで失敗する
                    NanamiEngine::Module::LogError("ProjectWindow: コピーに失敗しました: " + std::string(exception.what()));
                }
            }

            if (ImGui::MenuItem("Rename"))
            {
                renameState.targetPath = file.GetPath();
                renameState.justStarted = true;
                const std::string stem = std::filesystem::path(name).stem().string();
                strncpy_s(renameState.buffer, sizeof(renameState.buffer), stem.c_str(), _TRUNCATE);
            }

            ImGui::EndPopup();
        }

        // NOTE: 未登録の拡張子や読み込みに失敗したファイルはドラッグ対象にしない
        if (file.GetContent() && ImGui::BeginDragDropSource(ImGuiDragDropFlags_None))
        {
            draggingHand.SetDraggingItem(file.GetContent()->GetGuid());
            ImGui::SetDragDropPayload(FileSystem::EDITOR_DRAGGING_ITEM_PAYLOAD_TYPE, &file, sizeof(file));
            ImGui::Text("Dragging %s", name.c_str());
            ImGui::EndDragDropSource();
        }

        if (ImGui::IsItemHovered() && ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
        {
            if (IsCodeFile(file))
                OpenFileInCodeEditor(file);
            else
                file.OnDoubleClick();
        }

        ImGui::PopID();
    }
}

int NanamiEngine::Core::PopupWindow::ProjectWindow::counter_ = 0;

NanamiEngine::Core::PopupWindow::ProjectWindow::ProjectWindow()
    : currentDirectoryPath_(Application::ApplicationBase::AssetsDirectory().GetPath())
{
    id_ = counter_++;
}

NanamiEngine::Core::FileSystem::Directory& NanamiEngine::Core::PopupWindow::ProjectWindow::CurrentDirectory()
{
    auto& assetsDirectory = Application::ApplicationBase::AssetsDirectory();
    if (auto* directory = FindDirectoryByPath(assetsDirectory, currentDirectoryPath_))
        return *directory;

    currentDirectoryPath_ = assetsDirectory.GetPath();
    return assetsDirectory;
}

NanamiEngine::Core::PopupWindow::PopupWindowState NanamiEngine::Core::PopupWindow::ProjectWindow::OnDraw(const PopupWindowDrawGuiContext context)
{
    bool isOpen = true;
    ImGui::Begin(("Project##" + std::to_string(id_)).c_str(), &isOpen);

    ImGui::Checkbox("isLock", &isLockedContent_);
    OnDrawToolbar();

    // NOTE: フォルダ名・ファイル名の検索ボックス
    const bool hasSearchText = searchBuffer_[0] != '\0';
    ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - (hasSearchText ? 55.0f : 0.0f));
    ImGui::InputTextWithHint("##ProjectSearch", "Search...", searchBuffer_, sizeof(searchBuffer_));
    if (hasSearchText)
    {
        ImGui::SameLine();
        if (ImGui::SmallButton("Clear##ProjectSearch"))
        {
            searchBuffer_[0] = '\0';
        }
    }
    const std::string searchText = searchBuffer_;

    auto& assetsDirectory = Application::ApplicationBase::AssetsDirectory();
    const bool scrollToHighlightPending = !pendingRevealDirectoryPath_.empty();

    ImGui::Columns(2, nullptr, true);
    if (searchText.empty())
    {
        OnDrawDirectoryTree(assetsDirectory);
        ImGui::NextColumn();
        DrawDirectoryContents(CurrentDirectory(), context.FileDraggingHand(), highlightedAssetGuid_, scrollToHighlightPending);
    }
    else
    {
        // NOTE: 左: 名前がマッチするフォルダ / 右: 名前がマッチするファイル。どちらも全階層から探す
        OnDrawSearchedDirectoryTree(assetsDirectory, searchText);
        ImGui::NextColumn();
        DrawSearchedFiles(assetsDirectory, context.FileDraggingHand(), searchText, highlightedAssetGuid_, scrollToHighlightPending);
    }
    ImGui::Columns(1);

    // NOTE: Reveal によるツリー自動展開/スクロールは 1 フレームだけ適用し、以降は畳めるようにする
    pendingRevealDirectoryPath_.clear();

    ImGui::End();

    return isOpen ? PopupWindowState::Open : PopupWindowState::Closed;
}

void NanamiEngine::Core::PopupWindow::ProjectWindow::OnDrawDirectoryTree(FileSystem::Directory& directory)
{
    ImGui::PushID(&directory);

    if (!pendingRevealDirectoryPath_.empty() &&
        IsAncestorOrSame(directory.GetPath(), pendingRevealDirectoryPath_))
    {
        ImGui::SetNextItemOpen(true);
    }

    ImGui::AlignTextToFramePadding();
    const float cursorY = ImGui::GetCursorPosY();

    // NOTE: 矢印部分だけ TreeNode にする
    const bool open = ImGui::TreeNodeEx(
        "##arrow",
        ImGuiTreeNodeFlags_NoTreePushOnOpen | ImGuiTreeNodeFlags_OpenOnArrow
    );

    // NOTE: ラベル部分をフル幅に広げた Selectable として描画
    ImGui::SameLine();
    ImGui::SetCursorPosY(cursorY);

    const ImVec2 cursorPos = ImGui::GetCursorScreenPos();
    const float windowRight = ImGui::GetWindowPos().x + ImGui::GetWindowContentRegionMax().x;
    const float buttonWidth = windowRight - cursorPos.x;
    const ImVec2 buttonSize(buttonWidth, ImGui::GetFrameHeight());

    const ImVec2 buttonMin = cursorPos;
    const auto buttonMax = ImVec2(cursorPos.x + buttonSize.x, cursorPos.y + buttonSize.y);

    // NOTE: デフォルトの選択色を無効化
    ImGui::PushStyleColor(ImGuiCol_Header       , ImVec4(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, ImVec4(0, 0, 0, 0));
    ImGui::PushStyleColor(ImGuiCol_HeaderActive , ImVec4(0, 0, 0, 0));

    if (ImGui::Selectable(directory.GetName().c_str(), currentDirectoryPath_ == directory.GetPath(), ImGuiSelectableFlags_AllowDoubleClick, buttonSize))
    {
        currentDirectoryPath_ = directory.GetPath();
    }
    const bool hovered = ImGui::IsItemHovered();

    ImGui::PopStyleColor(3);

    if (hovered)
    {
        const ImU32 color = ImGui::GetColorU32(ImGuiCol_HeaderHovered);
        ImGui::GetWindowDrawList()->AddRectFilled(buttonMin, buttonMax, color);
    }

    if (open)
    {
        ImGui::TreePush("##arrow");
        for (auto& child : directory.GetDirectories())
        {
            OnDrawDirectoryTree(child);
        }
        ImGui::TreePop();
    }

    ImGui::PopID();
}


void NanamiEngine::Core::PopupWindow::ProjectWindow::DrawDirectoryContents(
    FileSystem::Directory& directory,
    FileSystem::EditorDraggingHand& draggingHand,
    const std::optional<::Guid>& highlightedAssetGuid,
    const bool scrollToHighlightPending)
{
    for (auto& file : directory.Files())
    {
        DrawFileEntry(directory, file, draggingHand, renameState_, highlightedAssetGuid, scrollToHighlightPending);
    }
}

void NanamiEngine::Core::PopupWindow::ProjectWindow::OnDrawSearchedDirectoryTree(
    FileSystem::Directory& directory,
    const std::string& filter)
{
    if (ContainsCaseInsensitive(directory.GetName(), filter))
    {
        ImGui::PushID(&directory);
        if (ImGui::Selectable(directory.GetName().c_str(), currentDirectoryPath_ == directory.GetPath()))
        {
            currentDirectoryPath_ = directory.GetPath();
        }
        if (ImGui::IsItemHovered())
        {
            ImGui::SetTooltip("%s", directory.GetPath().c_str());
        }
        ImGui::PopID();
    }

    for (auto& child : directory.GetDirectories())
    {
        OnDrawSearchedDirectoryTree(child, filter);
    }
}

void NanamiEngine::Core::PopupWindow::ProjectWindow::DrawSearchedFiles(
    FileSystem::Directory& directory,
    FileSystem::EditorDraggingHand& draggingHand,
    const std::string& filter,
    const std::optional<::Guid>& highlightedAssetGuid,
    const bool scrollToHighlightPending)
{
    for (auto& file : directory.Files())
    {
        if (ContainsCaseInsensitive(file.GetName(), filter))
        {
            DrawFileEntry(directory, file, draggingHand, renameState_, highlightedAssetGuid, scrollToHighlightPending);
        }
    }

    for (auto& child : directory.GetDirectories())
    {
        DrawSearchedFiles(child, draggingHand, filter, highlightedAssetGuid, scrollToHighlightPending);
    }
}

void NanamiEngine::Core::PopupWindow::ProjectWindow::OnDrawToolbar()
{
    ImGui::BeginChild("Toolbar", ImVec2(0, 30), false, ImGuiWindowFlags_NoScrollbar);
    if (ImGui::Button("+")) {
        ImGui::OpenPopup("CreatePopup");
    }

    static char fileName[128] = "";

    if (ImGui::BeginPopup("CreatePopup"))
    {
        ImGui::InputText("Filename", fileName, IM_ARRAYSIZE(fileName));
        const bool hasFileName = fileName[0] != '\0';
        if (!hasFileName)
        {
            ImGui::TextDisabled("Enter a file name first");
        }
        ImGui::Separator();

        std::vector<NanamiEngine::Module::StaticReflection::CategoryMenuItem> menuItems;
        for (const auto& creatable : NanamiEngine::Module::Asset::AssetFactory::Instance().CreatableAssets())
        {
            menuItems.push_back({ creatable.category, creatable.name, hasFileName, [this, extension = creatable.extension]
            {
                const std::string filename = std::string(fileName) + extension;

                auto& currentDirectory = CurrentDirectory();
                currentDirectory.AddFile(
                    FileSystem::File::CreateOrLoadFile(
                        currentDirectory.GetPath() + "/" + filename,
                        filename
                    )
                );

                fileName[0] = '\0';
            } });
        }
        NanamiEngine::Module::StaticReflection::DrawCategoryMenu(menuItems);
        ImGui::EndPopup();
    }

    ImGui::SameLine();
    if (ImGui::Button("Explorer"))
    {
        OpenDirectoryInExplorer(CurrentDirectory());
    }

    ImGui::EndChild();
}

void NanamiEngine::Core::PopupWindow::ProjectWindow::RevealAsset(const ::Guid& assetGuid)
{
    FileSystem::Directory* owningDirectory =
        FindDirectoryContainingAsset(Application::ApplicationBase::AssetsDirectory(), assetGuid);

    if (!owningDirectory)
        return;

    searchBuffer_[0] = '\0'; // 検索中だとDrawSearchedFilesが名前フィルタで対象を隠してしまうため解除
    currentDirectoryPath_ = owningDirectory->GetPath();
    highlightedAssetGuid_ = assetGuid;
    pendingRevealDirectoryPath_ = owningDirectory->GetPath();

    ImGui::SetWindowFocus(("Project##" + std::to_string(id_)).c_str());
}
