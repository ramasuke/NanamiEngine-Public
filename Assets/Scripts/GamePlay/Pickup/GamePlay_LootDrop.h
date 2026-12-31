#pragma once
#include <memory>

#include <glm/vec3.hpp>

namespace NanamiEngine::Module::Asset
{
    class DropTable;
    class ItemData;
}

namespace GamePlay::Pickup
{
    // NOTE: お金を毎回、アイテムを行ごとの確率で独立に抽選して origin から散らす
    void DropLoot(const NanamiEngine::Module::Asset::DropTable& table, const glm::vec3& origin);

    // NOTE: item の拾い物プレハブを count 個分として1つ出す。プレハブ未設定なら何もしない
    void DropItem(const std::shared_ptr<NanamiEngine::Module::Asset::ItemData>& item, int count, const glm::vec3& origin);
}
