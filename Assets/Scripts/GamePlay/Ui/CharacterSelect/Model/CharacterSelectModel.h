#pragma once
#include <memory>
#include <vector>

#include "Scripts/GamePlay/Ui/CharacterSelect/Row/Ui_CharacterSelect_Row.h"

namespace GamePlay::Ui
{
    // NOTE: 酒場のキャラ選択のModel。どのキャラに寄っているかだけを持つ
    class CharacterSelectModel final
    {
    public:
        explicit CharacterSelectModel(std::vector<std::shared_ptr<NanamiEngine::Module::Asset::CharacterData>> characters);

        [[nodiscard]] const std::vector<std::shared_ptr<NanamiEngine::Module::Asset::CharacterData>>& Characters() const { return characters_; }
        [[nodiscard]] size_t SelectedIndex() const { return selectedIndex_; }
        [[nodiscard]] std::shared_ptr<NanamiEngine::Module::Asset::CharacterData> Selected() const;
        // NOTE: 未解放のキャラには切り替えられない
        [[nodiscard]] bool CanConfirm() const;

        void Select(size_t index);
        // NOTE: 端で止める。名簿は短いので巡回させない
        void MoveSelection(int delta);

        [[nodiscard]] NanamiEngine::R4::Observable<size_t> OnSelectionChanged() const { return onSelectionChanged_.AsObservable(); }

    private:
        std::vector<std::shared_ptr<NanamiEngine::Module::Asset::CharacterData>> characters_;
        size_t selectedIndex_ = 0;
        NanamiEngine::R4::Subject<size_t> onSelectionChanged_;
    };
}
