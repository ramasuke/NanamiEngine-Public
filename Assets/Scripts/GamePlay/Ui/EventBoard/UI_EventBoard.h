#pragma once
#include <array>
#include <memory>
#include <string_view>

#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Asset/PrefabGameObject/PrefabGameObjectFile.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/GameObject/Interface/IGameObject.h>
#include "Scripts/GamePlay/Ui/EventBoard/Page/Ui_EventBoard_EventPage.h"
#include "Scripts/GamePlay/Ui/EventBoard/Page/Ui_EventBoard_NoticePage.h"
#include "Scripts/GamePlay/Ui/EventBoard/Page/Ui_EventBoard_QuestPage.h"
#include "Scripts/GamePlay/Ui/EventBoard/Page/Ui_EventBoard_RestorationPage.h"
#include "Scripts/GamePlay/Ui/EventBoard/Tab/Ui_EventBoard_Tab.h"

namespace GamePlay::Ui
{
    // NOTE: 木札の並び順
    enum class EventBoardTabType : int
    {
        Quest = 0,
        Event,
        Notice,
        Restoration,
    };

    constexpr size_t EVENT_BOARD_TAB_COUNT = 4;

    // NOTE: 操作ガイドの A に何を出すか
    enum class EventBoardConfirmHint
    {
        None,
        Accept,
        Restore,
    };

    [[nodiscard]] std::string_view ToEventBoardTabLabel(EventBoardTabType type);

    // NOTE: 掲示板の見出しと頁を prefab から生成し、選んだ見出しの頁だけを出す
    class EventBoardUi final : public NanamiEngine::Module::Component::ComponentBase
    {
    public:
        // NOTE: 見出しと頁を作る。2回目以降は何もしない
        void Build();

        [[nodiscard]] std::shared_ptr<EventBoardQuestPage>  QuestPage () const { return questPage_ .lock(); }
        [[nodiscard]] std::shared_ptr<EventBoardEventPage>  EventPage () const { return eventPage_ .lock(); }
        [[nodiscard]] std::shared_ptr<EventBoardNoticePage> NoticePage() const { return noticePage_.lock(); }
        [[nodiscard]] std::shared_ptr<EventBoardRestorationPage> RestorationPage() const { return restorationPage_.lock(); }
        [[nodiscard]] std::shared_ptr<EventBoardTab>        Tab(EventBoardTabType type) const;

        // NOTE: 選んだ見出しの頁だけを出す。復興の頁では暗幕を外す
        // WARNING: 子の部品が全部有効に戻るので、このあと頁を Bind し直すこと
        void ShowTab(EventBoardTabType type) const;
        // NOTE: 操作ガイドに「A 受注する」「A 直す」のどちらかを出すか、A を出さないか
        void ShowConfirmHint(EventBoardConfirmHint hint) const;

    private:
        template<typename PageT>
        std::weak_ptr<PageT> InstantiatePage(const FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile)& prefab) const;
        [[nodiscard]] std::shared_ptr<NanamiEngine::Module::GameObject::IGameObject> PageObject(EventBoardTabType type) const;

        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) tabPrefab_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) tabsRoot_;
        [[serialize(0)]] float tabSpacing_px_ = 178.0f;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) questPagePrefab_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) eventPagePrefab_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) noticePagePrefab_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) pagesRoot_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) hintsWithAccept_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) hintsWithoutAccept_;
        [[serialize(1)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) restorationPagePrefab_;
        [[serialize(1)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) hintsWithRestore_;
        [[serialize(1)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) veil_;

        std::array<std::weak_ptr<EventBoardTab>, EVENT_BOARD_TAB_COUNT> tabs_;
        std::weak_ptr<EventBoardQuestPage>  questPage_;
        std::weak_ptr<EventBoardEventPage>  eventPage_;
        std::weak_ptr<EventBoardNoticePage> noticePage_;
        std::weak_ptr<EventBoardRestorationPage> restorationPage_;
        bool isBuilt_ = false;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<typename Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            archive(CEREAL_NVP(tabPrefab_));
            archive(CEREAL_NVP(tabsRoot_));
            archive(CEREAL_NVP(tabSpacing_px_));
            archive(CEREAL_NVP(questPagePrefab_));
            archive(CEREAL_NVP(eventPagePrefab_));
            archive(CEREAL_NVP(noticePagePrefab_));
            archive(CEREAL_NVP(pagesRoot_));
            archive(CEREAL_NVP(hintsWithAccept_));
            archive(CEREAL_NVP(hintsWithoutAccept_));
            archive(CEREAL_NVP(restorationPagePrefab_));
            archive(CEREAL_NVP(hintsWithRestore_));
            archive(CEREAL_NVP(veil_));
        }

        template<typename Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(tabPrefab_));
            if (version >= 0) archive(CEREAL_NVP(tabsRoot_));
            if (version >= 0) archive(CEREAL_NVP(tabSpacing_px_));
            if (version >= 0) archive(CEREAL_NVP(questPagePrefab_));
            if (version >= 0) archive(CEREAL_NVP(eventPagePrefab_));
            if (version >= 0) archive(CEREAL_NVP(noticePagePrefab_));
            if (version >= 0) archive(CEREAL_NVP(pagesRoot_));
            if (version >= 0) archive(CEREAL_NVP(hintsWithAccept_));
            if (version >= 0) archive(CEREAL_NVP(hintsWithoutAccept_));
            if (version >= 1) archive(CEREAL_NVP(restorationPagePrefab_));
            if (version >= 1) archive(CEREAL_NVP(hintsWithRestore_));
            if (version >= 1) archive(CEREAL_NVP(veil_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Ui::EventBoardUi, 1);
