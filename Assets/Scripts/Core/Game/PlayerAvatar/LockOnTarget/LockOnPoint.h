#pragma once
#include <Engine/Module/Component/ComponentBase.h>

namespace GameCore::PlayerAvatar
{
    // NOTE: ロックオン対象の子孫に付けて対象から指すと、その位置がロックオン位置になる
    class LockOnPoint final : public NanamiEngine::Module::Component::ComponentBase
    {
#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<ComponentBase>(this));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<ComponentBase>(this));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(GameCore::PlayerAvatar::LockOnPoint, 0);
