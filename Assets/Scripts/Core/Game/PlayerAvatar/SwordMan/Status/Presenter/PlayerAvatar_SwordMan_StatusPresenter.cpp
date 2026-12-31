#include "PlayerAvatar_SwordMan_StatusPresenter.h"

#include "Scripts/Core/Game/PlayerAvatar/SwordMan/Status/SwordManAvatarStatus.h"
#include <Engine/Module/Scene/GameObject/Helper/GameObject.h>
#include "Scripts/GamePlay/Ui/ControlGuide/Ui_SwordManControlGuide.h"
#include "Scripts/GamePlay/Ui/ItemBar/Ui_ItemBar.h"
#include "Scripts/GamePlay/Ui/ItemBar/Ui_AvatarItemBarSource.h"
#include "Scripts/GamePlay/PlayerAvatar/SwordMan/SwordManAvatar.h"
#include "Scripts/GamePlay/Ui/PlayerStatus/Ui_LowHealthScreenEffect.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::PlayerAvatar::SwordMan
{
    void StatusPresenter::Initialize(
        const Ui::PlayerStatus& playerStatusView,
        const GameCore::PlayerAvatar::SwordMan::SwordManAvatarStatus& playerStatusModel,
        const std::weak_ptr<SwordManAvatar>& swordManAvatar)
    {
        StatusPresenterBase::Initialize(
            playerStatusView,
            playerStatusModel);

        if (lowHealthScreenEffect_)
            lowHealthScreenEffect_->Initialize(playerStatusModel);

        if (itemBarPrefab_)
        {
            if (const auto itemBarObject = NanamiEngine::Scene::GameObject::Instantiate(*itemBarPrefab_.get(), Entity().lock()).lock())
            {
                if (const auto itemBar = itemBarObject->Components().Catch<Ui::ItemBar>().lock())
                    itemBar->Initialize(std::make_shared<Ui::AvatarItemBarSource<SwordManAvatar, GameCore::PlayerAvatar::SwordMan::ISwordManAvatarTransitionVisitor>>(swordManAvatar));
            }
        }

        if (!controlGuidePrefab_)
            return;
        if (const auto controlGuideObject = NanamiEngine::Scene::GameObject::Instantiate(*controlGuidePrefab_.get(), Entity().lock()).lock())
        {
            if (const auto controlGuide = controlGuideObject->Components().Catch<Ui::SwordManControlGuide>().lock())
                controlGuide->Initialize(swordManAvatar);
        }
    }

    void StatusPresenter::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("lowHealthScreenEffect_", lowHealthScreenEffect_);
        LibCore::ImGuiHelper::OnDrawInputField("controlGuidePrefab_", controlGuidePrefab_);
        LibCore::ImGuiHelper::OnDrawInputField("itemBarPrefab_", itemBarPrefab_);
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::PlayerAvatar::SwordMan::StatusPresenter);
#pragma endregion
