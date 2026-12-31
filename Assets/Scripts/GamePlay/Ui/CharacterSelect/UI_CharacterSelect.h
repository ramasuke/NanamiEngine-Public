#pragma once
#include <vector>

#include <cereal/types/vector.hpp>
#include <Engine/Core/Object/Field/Field.h>
#include <Engine/Module/Asset/PrefabGameObject/PrefabGameObjectFile.h>
#include <Engine/Module/Component/ComponentBase.h>
#include <Engine/Module/GameObject/Interface/IGameObject.h>
#include <Engine/Module/NanamiUI/TextRenderer/TextRenderer.h>
#include "Scripts/GamePlay/Ui/StageSelect/Difficulty/StageDifficultyPips.h"
#include "Scripts/GamePlay/Ui/CharacterSelect/Row/Ui_CharacterSelect_Row.h"

namespace GamePlay::Ui
{
    // NOTE: キャラ選択画面の見た目。キャラの3Dは展示台のモデルが担当するので描かない
    class CharacterSelectUi final : public NanamiEngine::Module::Component::ComponentBase
    {
    public:
        void BuildRoster(const std::vector<std::shared_ptr<NanamiEngine::Module::Asset::CharacterData>>& characters);
        [[nodiscard]] const std::vector<std::weak_ptr<CharacterSelectRow>>& Rows() const { return rows_; }

        void HighlightRow(size_t index) const;
        void ShowDetail  (const NanamiEngine::Module::Asset::CharacterData& character) const;

    private:
        [[serialize(0)]] FIELD(NanamiEngine::Module::Asset::PrefabGameObjectFile) rowPrefab_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::GameObject::IGameObject) rowsRoot_;
        [[serialize(0)]] float rowSpacing_px_ = 204.0f;

        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) detailNameText_;
        [[serialize(0)]] FIELD(NanamiEngine::Module::NanamiUi::TextRenderer) detailReadingText_;
        // NOTE: 腕っぷし / しぶとさ / 身軽さ の順に並べる
        [[serialize(0)]] std::vector<FIELD(StageDifficultyPips)> detailStatPips_;
        [[serialize(0)]] std::vector<FIELD(NanamiEngine::Module::NanamiUi::TextRenderer)> detailDescriptionLines_;

        std::vector<std::weak_ptr<CharacterSelectRow>> rows_;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<typename Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            archive(CEREAL_NVP(rowPrefab_));
            archive(CEREAL_NVP(rowsRoot_));
            archive(CEREAL_NVP(rowSpacing_px_));
            archive(CEREAL_NVP(detailNameText_));
            archive(CEREAL_NVP(detailReadingText_));
            archive(CEREAL_NVP(detailStatPips_));
            archive(CEREAL_NVP(detailDescriptionLines_));
        }

        template<typename Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<NanamiEngine::Module::Component::ComponentBase>(this));
            if (version >= 0) archive(CEREAL_NVP(rowPrefab_));
            if (version >= 0) archive(CEREAL_NVP(rowsRoot_));
            if (version >= 0) archive(CEREAL_NVP(rowSpacing_px_));
            if (version >= 0) archive(CEREAL_NVP(detailNameText_));
            if (version >= 0) archive(CEREAL_NVP(detailReadingText_));
            if (version >= 0) archive(CEREAL_NVP(detailStatPips_));
            if (version >= 0) archive(CEREAL_NVP(detailDescriptionLines_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GamePlay::Ui::CharacterSelectUi, 0);
