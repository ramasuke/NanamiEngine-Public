#include "GrassRenderer.h"

#include <cmath>
#include <limits>

#include <Engine/Core/Platform/Render/Shader.h>
#include <Engine/Core/Platform/AsyncLoad/AsyncLoad.h>
#include <Engine/Core/Platform/Draw2D/Draw2D.h>
#include <Engine/Core/Platform/Render/Camera.h>
#include <Engine/Core/Platform/Render/Environment.h>
#include <glm/glm.hpp>
#include <Engine/Core/Application/Time/Time.h>
#include <Engine/Module/GameObject/Transform/Transform.h>
#include <Engine/Module/Log/NanamiEngine_Module_Log.h>
#include "Scripts/GamePlay/Weather/WindZone.h"
#include <Engine/Module/Serialization/Engine_Module_SerializationRegistration.h>

namespace GamePlay::Prop
{
    namespace
    {
        constexpr int           GRASS_VERTICES_PER_BLADE = 5;
        constexpr int           GRASS_INDICES_PER_BLADE  = 9;
        constexpr std::uint32_t GRASS_BLADE_INDICES[GRASS_INDICES_PER_BLADE] = {0, 1, 2, 1, 3, 2, 2, 3, 4};
        constexpr float         GRASS_MID_HEIGHT_RATIO   = 0.55f;
        constexpr float         GRASS_MID_WIDTH_RATIO    = 0.7f;

        // NOTE: spos に根元と位相を入れ、葉全体を同じ位相で揺らす。u = 高さ比率、v = 葉の高さ
        NanamiEngine::Platform::Render::ShaderVertex3D MakeGrassVertex(
            const glm::vec3& position,
            const glm::vec3& root,
            const glm::vec3& normal,
            const NanamiEngine::Platform::Render::VertexColor8& color,
            const float heightRatio,
            const float bladeHeight,
            const float phase01)
        {
            NanamiEngine::Platform::Render::ShaderVertex3D vertex{};
            vertex.position       = position;
            vertex.shaderPosition = glm::vec4(root, phase01);
            vertex.normal         = normal;
            vertex.tangent        = glm::vec3(0.0f);
            vertex.binormal       = glm::vec3(0.0f);
            vertex.diffuse        = color;
            vertex.specular       = color;
            vertex.u      = heightRatio;
            vertex.v      = bladeHeight;
            vertex.su     = 0.0f;
            vertex.sv     = 0.0f;
            return vertex;
        }

        void SetGrassFloat4(float* destination, const float x, const float y, const float z, const float w)
        {
            destination[0] = x;
            destination[1] = y;
            destination[2] = z;
            destination[3] = w;
        }
    }

    GrassRenderer::~GrassRenderer()
    {
        ReleaseBuffers();
        ReleaseConstantBuffer();
    }

    bool GrassRenderer::HasCustomShader() const
    {
        return vsFile_ && psFile_
            && vsFile_->GetVsHandle().IsValid()
            && psFile_->GetPsHandle().IsValid();
    }

    NanamiEngine::Platform::ConstantBufferHandle GrassRenderer::GetOrCreateShaderConstantBufferHandle()
    {
        if (!HasCustomShader())
            return NanamiEngine::Platform::ConstantBufferHandle::Invalid();

        if (!cbHandle_.IsValid())
        {
            cbHandle_ = NanamiEngine::Platform::Render::ConstantBuffer::Create(NanamiEngine::Module::Component::CUSTOM_SHADER_CB_SIZE);
        }

        return cbHandle_;
    }

    void GrassRenderer::ReleaseBuffers()
    {
        for (const auto& buffer : chunkBuffers_)
        {
            if (buffer.vertexBuffer.IsValid())
                NanamiEngine::Platform::Render::VertexBuffer::Delete(buffer.vertexBuffer);
            if (buffer.indexBuffer.IsValid())
                NanamiEngine::Platform::Render::IndexBuffer::Delete(buffer.indexBuffer);
        }
        chunkBuffers_.clear();
    }

    void GrassRenderer::ReleaseConstantBuffer()
    {
        if (!cbHandle_.IsValid())
            return;

        NanamiEngine::Platform::Render::ConstantBuffer::Delete(cbHandle_);
        cbHandle_ = NanamiEngine::Platform::ConstantBufferHandle::Invalid();
    }

    void GrassRenderer::RebuildBuffers(const NanamiEngine::Module::Asset::GrassField& field)
    {
        ReleaseBuffers();

        const glm::vec3 up(0.0f, 1.0f, 0.0f);

        // NOTE: 読み込み中のハンドルになると SetData で完了待ちに入るので同期で作る
        const NanamiEngine::Platform::AsyncLoad::SyncLoadScope syncLoad;

        std::vector<NanamiEngine::Platform::Render::ShaderVertex3D> vertices;
        std::vector<std::uint32_t>  indices;
        for (const auto& [key, chunk] : field.Chunks())
        {
            if (chunk.blades.empty())
                continue;

            vertices.clear();
            indices.clear();
            vertices.reserve(chunk.blades.size() * GRASS_VERTICES_PER_BLADE);
            indices .reserve(chunk.blades.size() * GRASS_INDICES_PER_BLADE);

            glm::vec3 rootMin(std::numeric_limits<float>::max());
            glm::vec3 rootMax(std::numeric_limits<float>::lowest());

            for (const auto& blade : chunk.blades)
            {
                const glm::vec3 root      = field.DecodeBlade(key, chunk, blade);
                const auto      variation = NanamiEngine::Module::Asset::GrassField::Variation(key, blade);

                const float height = std::lerp(field.HeightMin(), field.HeightMax(), variation.height01);
                const float width  = std::lerp(field.WidthMin(),  field.WidthMax(),  variation.width01);
                const float bend   = height * field.BendAmount();

                const glm::vec3 forward(std::sin(variation.yaw), 0.0f, std::cos(variation.yaw));
                const glm::vec3 right  (forward.z, 0.0f, -forward.x);
                const glm::vec3 normal = glm::normalize(forward + up * 0.6f);

                const auto     shade = static_cast<unsigned char>(255.0f * (1.0f - field.ColorVariation() * variation.color01));
                const NanamiEngine::Platform::Render::VertexColor8 color = NanamiEngine::Platform::Render::VertexColor8::Gray(shade);

                const float     halfWidth    = width * 0.5f;
                const float     midHalfWidth = halfWidth * GRASS_MID_WIDTH_RATIO;
                const glm::vec3 mid = root + up * (height * GRASS_MID_HEIGHT_RATIO)
                                           + forward * (bend * GRASS_MID_HEIGHT_RATIO * GRASS_MID_HEIGHT_RATIO);
                const glm::vec3 tip = root + up * height + forward * bend;

                const auto baseIndex = static_cast<std::uint32_t>(vertices.size());
                vertices.push_back(MakeGrassVertex(root - right * halfWidth,   root, normal, color, 0.0f,                   height, variation.phase01));
                vertices.push_back(MakeGrassVertex(root + right * halfWidth,   root, normal, color, 0.0f,                   height, variation.phase01));
                vertices.push_back(MakeGrassVertex(mid  - right * midHalfWidth, root, normal, color, GRASS_MID_HEIGHT_RATIO, height, variation.phase01));
                vertices.push_back(MakeGrassVertex(mid  + right * midHalfWidth, root, normal, color, GRASS_MID_HEIGHT_RATIO, height, variation.phase01));
                vertices.push_back(MakeGrassVertex(tip,                         root, normal, color, 1.0f,                   height, variation.phase01));
                for (const auto index : GRASS_BLADE_INDICES)
                    indices.push_back(baseIndex + index);

                rootMin = glm::min(rootMin, root);
                rootMax = glm::max(rootMax, root);
            }

            ChunkBuffer buffer;
            buffer.vertexBuffer = NanamiEngine::Platform::Render::VertexBuffer::Create(static_cast<int>(vertices.size()));
            buffer.indexBuffer  = NanamiEngine::Platform::Render::IndexBuffer ::Create(static_cast<int>(indices.size()));
            buffer.rootMin      = rootMin;
            buffer.rootMax      = rootMax;
            chunkBuffers_.push_back(buffer);

            if (!buffer.vertexBuffer.IsValid() || !buffer.indexBuffer.IsValid())
            {
                NanamiEngine::Module::LogError("GrassRenderer: 頂点バッファの作成に失敗しました");
                continue;
            }
            NanamiEngine::Platform::Render::VertexBuffer::SetData(buffer.vertexBuffer, vertices.data(), static_cast<int>(vertices.size()));
            NanamiEngine::Platform::Render::IndexBuffer ::SetData(buffer.indexBuffer ,  indices.data(),  static_cast<int>(indices.size()));
        }

    }

    void GrassRenderer::WriteConstantBuffer(const NanamiEngine::Module::Asset::GrassField& field, const NanamiEngine::Platform::ConstantBufferHandle cbHandle) const
    {
        auto* cb = static_cast<GrassCB*>(NanamiEngine::Platform::Render::ConstantBuffer::Map(cbHandle));
        if (!cb)
            return;

        const glm::vec2 windDirection  = Weather::WindZone::GetDirection();
        const glm::vec3 baseColor      = field.BaseColor();
        const glm::vec3 tipColor       = field.TipColor();
        const glm::vec3 lightDirection = NanamiEngine::Platform::Render::Environment::GetLightDirection();
        const glm::vec3 lightColor     = NanamiEngine::Platform::Render::Environment::GetLightDiffuseColor();

        SetGrassFloat4(cb->wind,           NanamiEngine::Time::CurrentTime(),
                                           field.WindStrength() * Weather::WindZone::GetStrength01(),
                                           Weather::WindZone::GetSpeed(),
                                           Weather::WindZone::GetFrequency());
        SetGrassFloat4(cb->windDirection,  windDirection.x, 0.0f, windDirection.y, 0.0f);
        SetGrassFloat4(cb->baseColor,      baseColor.r, baseColor.g, baseColor.b, 1.0f);
        SetGrassFloat4(cb->tipColor,       tipColor.r,  tipColor.g,  tipColor.b,  1.0f);
        SetGrassFloat4(cb->lightDirection, lightDirection.x, lightDirection.y, lightDirection.z, 0.0f);
        SetGrassFloat4(cb->lightColor,     lightColor.r, lightColor.g, lightColor.b, field.Ambient());

        NanamiEngine::Platform::Render::ConstantBuffer::Update(cbHandle);
    }

    void GrassRenderer::OnRender()
    {
        if (!IsEnable() || !grassField_ || !HasCustomShader())
            return;

        const auto field = grassField_.get();
        if (!field)
            return;

        if (field.get() != builtField_ || field->Revision() != builtRevision_)
        {
            RebuildBuffers(*field);
            builtField_    = field.get();
            builtRevision_ = field->Revision();
        }

        drawnChunkCount_ = 0;
        if (chunkBuffers_.empty())
            return;

        const NanamiEngine::Platform::ConstantBufferHandle cbHandle = GetOrCreateShaderConstantBufferHandle();
        if (!cbHandle.IsValid())
            return;

        WriteConstantBuffer(*field, cbHandle);
        
        const glm::mat4 world = Transform().GetWorldMatrix();
        NanamiEngine::Platform::Render::RenderState::SetWorldTransform(world);

        NanamiEngine::Platform::Render::SetVertexShader(vsFile_->GetVsHandle());
        NanamiEngine::Platform::Render::SetPixelShader (psFile_->GetPsHandle());
        NanamiEngine::Platform::Render::ConstantBuffer::Bind(cbHandle, NanamiEngine::Platform::Render::ShaderStage::Vertex, NanamiEngine::Module::Component::CUSTOM_SHADER_CB_SLOT);
        NanamiEngine::Platform::Render::ConstantBuffer::Bind(cbHandle, NanamiEngine::Platform::Render::ShaderStage::Pixel,  NanamiEngine::Module::Component::CUSTOM_SHADER_CB_SLOT);

        const bool backCulling = NanamiEngine::Platform::Render::RenderState::GetBackCulling();
        NanamiEngine::Platform::Render::RenderState::SetBackCulling(false);
        NanamiEngine::Platform::Draw2D::SetBlendMode(LibCore::Dxlib::BlendMode::NoBlend, 0);
        NanamiEngine::Platform::Render::RenderState::SetZBufferEnabled(true);
        NanamiEngine::Platform::Render::RenderState::SetZBufferWrite(true);

        const glm::vec3 camera = NanamiEngine::Platform::Render::Camera::Position();
        const float     padding     = field->HeightMax() * (1.0f + field->BendAmount()) + field->WindStrength() * 1.25f;
        const float     maxDistance = field->MaxDrawDistance();

        for (const auto& buffer : chunkBuffers_)
        {
            if (!buffer.vertexBuffer.IsValid() || !buffer.indexBuffer.IsValid())
                continue;

            const glm::vec3 localCenter  = (buffer.rootMin + buffer.rootMax) * 0.5f;
            const glm::vec3 localExtents = (buffer.rootMax - buffer.rootMin) * 0.5f;
            const glm::vec3 center = glm::vec3(world * glm::vec4(localCenter, 1.0f));
            const glm::vec3 extents(
                std::abs(world[0][0]) * localExtents.x + std::abs(world[1][0]) * localExtents.y + std::abs(world[2][0]) * localExtents.z,
                std::abs(world[0][1]) * localExtents.x + std::abs(world[1][1]) * localExtents.y + std::abs(world[2][1]) * localExtents.z,
                std::abs(world[0][2]) * localExtents.x + std::abs(world[1][2]) * localExtents.y + std::abs(world[2][2]) * localExtents.z);
            const glm::vec3 boundsMin = center - extents - glm::vec3(padding);
            const glm::vec3 boundsMax = center + extents + glm::vec3(padding);
            if (maxDistance > 0.0f && glm::distance(camera, glm::clamp(camera, boundsMin, boundsMax)) > maxDistance)
                continue;
            if (NanamiEngine::Platform::Render::Camera::IsBoxOutsideView(boundsMin, boundsMax))
                continue;

            NanamiEngine::Platform::Render::DrawIndexedTriangles(buffer.vertexBuffer, buffer.indexBuffer);
            ++drawnChunkCount_;
        }

        NanamiEngine::Platform::Render::RenderState::SetBackCulling(backCulling);
        NanamiEngine::Platform::Render::RenderState::ResetWorldTransform();
        NanamiEngine::Platform::Render::SetVertexShader(NanamiEngine::Platform::VertexShaderHandle::Invalid());
        NanamiEngine::Platform::Render::SetPixelShader(NanamiEngine::Platform::PixelShaderHandle::Invalid());
    }

    void GrassRenderer::OnDestroy()
    {
        ReleaseBuffers();
        ReleaseConstantBuffer();
    }

    void GrassRenderer::OnDrawGui()
    {
        LibCore::ImGuiHelper::OnDrawInputField("grassField_", grassField_);
        LibCore::ImGuiHelper::OnDrawInputField("vsFile_",     vsFile_);
        LibCore::ImGuiHelper::OnDrawInputField("psFile_",     psFile_);
        ImGui::Text("Chunks: %d / %d drawn", drawnChunkCount_, static_cast<int>(chunkBuffers_.size()));
    }
}

#pragma region SerializationMacro
ENGINE_REGISTER_COMPONENT(GamePlay::Prop::GrassRenderer);
#pragma endregion
