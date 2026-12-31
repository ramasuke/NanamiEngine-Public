#pragma once
#include <cassert>
#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/Asset/Scene/SceneFile.h>
#include "Scripts/GamePlay/Ui/Loading/Ui_LoadingScreen.h"
#include "Scripts/GamePlay/Network/Session/GamePlay_StageSessionMatchmaking.h"
#include <Packages/DebugSheet/DebugSheetConfig.h>
#if NANAMI_DEBUG_SHEET_ENABLED
#include <Engine/Module/LifeCycleCallback/UserInterfaceRenderable/IUserInterfaceRenderable.h>
#endif

namespace GameCore::Scene::Sub
{
    class IGameSceneStack;
}

namespace GameCore::Scene::Sub
{
    class GameSceneGroup;
}

namespace GameCore::Scene::Main
{
    class GameSceneGroup;
}

namespace GameCore
{
    enum class GameProgresion;
}

namespace GameCore
{
    class Game final : public NanamiEngine::Module::Component::ComponentBase,
                       public NanamiEngine::Module::LifeCycleCallback::IAwakable,
                       public NanamiEngine::Module::LifeCycleCallback::IUpdatable
#if NANAMI_DEBUG_SHEET_ENABLED
                     , public NanamiEngine::Module::LifeCycleCallback::IUserInterfaceRenderable
#endif
    {
    public:
        Game();
        ~Game() override;
        void OnDrawGui() override;
        [[nodiscard]] static Game& Instance()
        {
            assert(instance_ && "Game がシーンに無いか、既に破棄されています");
            return *instance_;
        }
        [[nodiscard]] Scene::Main::GameSceneGroup& Scenes() const { return *sceneGroup_; }
        [[nodiscard]] Scene::Sub:: GameSceneGroup& SubScenes() const;
        [[nodiscard]] GamePlay::Ui::LoadingScreenUi& LoadingScreen() const { return *loadingScreen_; }
        [[nodiscard]] GamePlay::Network::StageMatchmaker& Matchmaker() { return matchmaker_; }

    private:
        void InitMainSceneGroup();
        void InitSubSceneGroup();
        // NOTE: ロード画面のシーンを常駐させ、その LoadingScreenUi を掴む
        void InitStageLoadingScene();
        // NOTE: ゲームオーバー画面のシーンを常駐させる
        void InitGameOverScene();
        void OnAwake () override;
        void OnUpdate() override;
        void OnDestroy() override;
#if NANAMI_DEBUG_SHEET_ENABLED
        // NOTE: DebugSheet を最前面に描く
        void OnUserInterfaceRender() override;
        [[nodiscard]] int GetRenderOrder() const override;
#endif
        
        std::unique_ptr<Scene::Main::GameSceneGroup> sceneGroup_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) sceneContexts_;
        std::shared_ptr<Scene::Sub::GameSceneGroup> subSceneGroup_;
        [[serialize(2)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) subSceneContexts_;
        [[serialize(3)]] FIELD(NanamiEngine::Module::Asset::SceneFile) stageLoadingSceneFile_;
        [[serialize(4)]] FIELD(NanamiEngine::Module::Asset::SceneFile) gameOverSceneFile_;
        
        std::shared_ptr<GameProgresion> mainScenarioProgression_;
        std::weak_ptr<NanamiEngine::Scene::Scene> stageLoadingScene_;
        std::weak_ptr<NanamiEngine::Scene::Scene> gameOverScene_;
        std::shared_ptr<GamePlay::Ui::LoadingScreenUi> loadingScreen_;
        GamePlay::Network::StageMatchmaker matchmaker_;
        static Game* instance_;
        
#pragma region Serialization Function
public:
template<class Archive>
void save(Archive& archive, const std::uint32_t version) const {
    archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
    archive(cereal::base_class<NanamiEngine::Module::LifeCycleCallback::IAwakable>(this));
    archive(CEREAL_NVP(sceneContexts_));
    archive(CEREAL_NVP(subSceneContexts_));
    archive(CEREAL_NVP(stageLoadingSceneFile_));
    archive(CEREAL_NVP(gameOverSceneFile_));
}

template<class Archive>
void load(Archive& archive, const std::uint32_t version) {
    archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
    archive(cereal::base_class<NanamiEngine::Module::LifeCycleCallback::IAwakable>(this));
    if (version >= 1) archive(CEREAL_NVP(sceneContexts_));
    if (version >= 2) archive(CEREAL_NVP(subSceneContexts_));
    if (version >= 3) archive(CEREAL_NVP(stageLoadingSceneFile_));
    if (version >= 4) archive(CEREAL_NVP(gameOverSceneFile_));
    instance_ = this;
}
#pragma endregion
};
}

CEREAL_CLASS_VERSION(GameCore::Game, 4);
