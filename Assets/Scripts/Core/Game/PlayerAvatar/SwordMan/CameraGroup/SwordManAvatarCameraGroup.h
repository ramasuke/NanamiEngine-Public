#pragma once
#include "Scripts/Core/Game/PlayerAvatar/CameraGroup/PlayerAvatarCameraGroupBase.h"

namespace GameCore::PlayerAvatar::SwordMan
{
    class SwordManAvatarCameraGroup final : public PlayerAvatarCameraGroupBase,
                                            public NanamiEngine::Module::LifeCycleCallback::IAwakable
    {
    public:
        
    private:
        void OnAwake() override;
        
        
        
#pragma region Serialization Function
        public:
        void OnDrawGui() override;
    
        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const {
            archive(cereal::base_class<PlayerAvatarCameraGroupBase>(this));
        }
    
        template<class Archive>
        void load(Archive& archive, const std::uint32_t version) {
            archive(cereal::base_class<PlayerAvatarCameraGroupBase>(this));
        }
#pragma endregion
};
}

#pragma region SerializationMacro
CEREAL_CLASS_VERSION(GameCore::PlayerAvatar::SwordMan::SwordManAvatarCameraGroup, 0);
#pragma endregion
