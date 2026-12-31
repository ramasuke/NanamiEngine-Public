#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <optional>
#include <string>
#include <vector>

#include <glm/vec3.hpp>
#include "Engine/Module/Component/ComponentBase.h"
#include "Engine/Module/Component/Animator/IAnimationPoseModifier.h"
#include <cereal/types/string.hpp>
#include <cereal/types/vector.hpp>
#include "Engine/Core/Platform/Handle/DxHandle.h"

namespace NanamiEngine::Module::Component
{
    class NANAMI_API LookAtBone final : public ComponentBase,
                                        public IAnimationPoseModifier
    {
    public:
        struct NANAMI_API BoneWeight
        {
            std::string boneName;
            float       weight = 0.5f;

            template<class Archive>
            void serialize(Archive& archive)
            {
                archive(CEREAL_NVP(boneName));
                archive(CEREAL_NVP(weight));
            }
        };

        void SetTarget(const std::optional<glm::vec3>& worldPos) { target_ = worldPos; }
        [[nodiscard]] std::optional<float> HeadHeight() const { return headHeight_; }

    private:
        void OnModifyPose(Platform::ModelHandle modelHandle) override;
        void ResolveBoneIndices(Platform::ModelHandle modelHandle);
        void ResetUserMatrices(Platform::ModelHandle modelHandle) const;
        void UpdateAngles(const glm::vec3& headWorldPos);

        [[serialize(0)]] std::vector<BoneWeight> bones_ = { { "mixamorig:Neck", 0.4f }, { "mixamorig:Head", 0.6f } };
        [[serialize(0)]] float maxYawDeg_       = 70.0f;
        [[serialize(0)]] float maxPitchDeg_     = 25.0f;
        
        // NOTE: これより後ろにいる相手は見ようとせず正面に戻る
        [[serialize(0)]] float giveUpYawDeg_    = 110.0f;
        [[serialize(0)]] float followSharpness_ = 6.0f;

        std::optional<glm::vec3> target_;
        std::optional<float>     headHeight_;
        float yaw_   = 0.0f;
        float pitch_ = 0.0f;
        std::vector<int> boneIndices_;
        Platform::ModelHandle boneIndicesModelHandle_ = Platform::ModelHandle::Invalid();
        bool boneIndicesDirty_ = true;

#pragma region Serialization Function
    public:
        void OnDrawGui() override;

        template<class Archive>
        void save(Archive& archive, const std::uint32_t version) const
        {
            archive(cereal::base_class<ComponentBase>(this));
            archive(CEREAL_NVP(bones_));
            archive(CEREAL_NVP(maxYawDeg_));
            archive(CEREAL_NVP(maxPitchDeg_));
            archive(CEREAL_NVP(giveUpYawDeg_));
            archive(CEREAL_NVP(followSharpness_));
        }

        template<class Archive>
        void load(Archive& archive, const std::uint32_t version)
        {
            archive(cereal::base_class<ComponentBase>(this));
            archive(CEREAL_NVP(bones_));
            archive(CEREAL_NVP(maxYawDeg_));
            archive(CEREAL_NVP(maxPitchDeg_));
            archive(CEREAL_NVP(giveUpYawDeg_));
            archive(CEREAL_NVP(followSharpness_));
        }
#pragma endregion
    };
}

CEREAL_CLASS_VERSION(NanamiEngine::Module::Component::LookAtBone, 0);
