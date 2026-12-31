#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include <glm/glm.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/quaternion.hpp>

#include "Engine/Core/Object/Field/Field.h"
#include "Engine/Module/Asset/MV1/MV1File.h"
#include "Engine/Module/Component/ComponentBase.h"
#include "Engine/Core/Coroutine/Task/Task.h"
#include "Engine/Module/LifeCycleCallback/InitRenderable/IInitRenderable.h"
#include "Engine/Module/LifeCycleCallback/PreFixedUpdate/IPreFixedUpdate.h"
#include "Engine/Module/LifeCycleCallback/UpdatedPhysics/IEndPhysics.h"
#include "Engine/Module/Component/Shader/IModelMaterialShaderPolicy.h"
#include "Engine/Module/Component/Shader/ShaderConstantBufferSlot.h"
#include "Engine/Core/Platform/Handle/DxHandle.h"

namespace NanamiEngine::Module::Component
{
    class NANAMI_API ModelRenderer final : public ComponentBase,
                                public LifeCycleCallback::IInitRenderable,
                                public LifeCycleCallback::IShadowRenderable,
                                public LifeCycleCallback::IRenderable,
                                public LifeCycleCallback::IPreFixedUpdate,
                                public LifeCycleCallback::IEndPhysics
    {
    public:
        Platform::ModelHandle modelDxLibHandle_ = Platform::ModelHandle::Invalid();

        void SetMv1File(const std::shared_ptr<Asset::Mv1File>& mv1File);
        void SetRenderOffset(const glm::vec3& offset) { renderOffset_ = offset; }
        [[nodiscard]] glm::vec3 RenderWorldPos() const;

    private:
        using PolicyList = std::vector<std::weak_ptr<IModelMaterialShaderPolicy>>;

        void InitRenderer    () override;
        void ReloadModel     ();
        void OnShadowRender  () override;
        void OnRender        () override;
        void OnDestroy       () override;
        void OnPreFixedUpdate() override;
        void OnUpdatedPhysics() override;

        [[nodiscard]] bool   IsInterpolating() const;
        [[nodiscard]] glm::mat4 GetRenderMatrix() const;
        void RefreshTriangleListInfo();
        void ResolveMaterialPasses      (const PolicyList& policies);
        void RestoreDefaultMaterialState();
        void DrawWithMaterialPolicies   ();
        [[nodiscard]] bool ShouldDrawShadowForMaterial(const PolicyList& policies, const std::string& materialName) const;

        FIELD(Asset::Mv1File) mv1File_;
        bool useFixedInterpolation_ = false;

        std::vector<bool> rigidTriangleList_;
        bool              allRigid_ = true;

        std::vector<std::string>         materialNames_;
        std::vector<std::pair<int, int>> originalMaterialBlend_;
        std::vector<int>                 triangleListMaterialIndex_;
        std::vector<int>                 meshMaterialIndex_;
        std::vector<int>                 meshOriginalCulling_;
        
        std::vector<MaterialShaderPass> materialPasses_;
        std::vector<bool>               materialPassActive_;
        bool                            materialStateApplied_ = false;

        glm::vec3 prevWorldPos_   {};
        glm::quat prevWorldRot_   {};
        glm::vec3 currWorldPos_   {};
        glm::quat currWorldRot_   {};
        bool      hasPrevCapture_ = false;
        bool      hasCurrCapture_ = false;

        glm::vec3 renderOffset_   {};

#pragma region Serialization Function
public:
void OnDrawGui() override;

        template<class Archive>
void save(Archive& archive, const std::uint32_t version) const {
    archive(cereal::base_class<ComponentBase>(this));
    archive(cereal::base_class<LifeCycleCallback::IInitRenderable>(this));
    archive(cereal::base_class<LifeCycleCallback::IShadowRenderable>(this));
    archive(cereal::base_class<LifeCycleCallback::IRenderable>(this));
    archive(cereal::base_class<LifeCycleCallback::IEndPhysics>(this));
    archive(CEREAL_NVP(mv1File_));
    archive(CEREAL_NVP(useFixedInterpolation_));
}

template<class Archive>
void load(Archive& archive, const std::uint32_t version) {
    archive(cereal::base_class<ComponentBase>(this));
    if (version >= 1) archive(cereal::base_class<LifeCycleCallback::IInitRenderable>(this));
    if (version >= 1) archive(cereal::base_class<LifeCycleCallback::IShadowRenderable>(this));
    archive(cereal::base_class<LifeCycleCallback::IRenderable>(this));
    if (version >= 3) archive(cereal::base_class<LifeCycleCallback::IEndPhysics>(this));
    if (version >= 0) archive(CEREAL_NVP(mv1File_));
    if (version >= 2) archive(CEREAL_NVP(useFixedInterpolation_));
}
#pragma endregion
};
}
CEREAL_CLASS_VERSION(NanamiEngine::Module::Component::ModelRenderer, 5);
