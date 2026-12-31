#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <cstdint>

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include "Engine/Module/Color/Color32.h"
#include "Engine/Core/Platform/Handle/DxHandle.h"

// NOTE: カスタムシェーダー描画の DxLib を出さない入口。ハンドルは DxHandle.h の種類ごとの型
namespace NanamiEngine::Platform::Render
{
    enum class ShaderStage : int
    {
        Vertex = 0,
        Pixel  = 1,
    };

    // NOTE: DxLib の COLOR_U8 と同じ b, g, r, a の順に並べた頂点色
    struct NANAMI_API VertexColor8
    {
        std::uint8_t b = 255, g = 255, r = 255, a = 255;

        [[nodiscard]] static VertexColor8 FromColor32(const Color32& color, std::uint8_t alpha = 255) { return { color.B(), color.G(), color.R(), alpha }; }
        [[nodiscard]] static VertexColor8 Gray(const std::uint8_t value, const std::uint8_t alpha = 255) { return { value, value, value, alpha }; }
    };

    // NOTE: DxLib の VERTEX3DSHADER に当たるシェーダー用 3D 頂点
    struct NANAMI_API ShaderVertex3D
    {
        glm::vec3    position{};
        glm::vec4    shaderPosition{}; // spos: シェーダーが自由に使う 4 成分
        glm::vec3    normal{};
        glm::vec3    tangent{};
        glm::vec3    binormal{};
        VertexColor8 diffuse{};
        VertexColor8 specular{};
        float        u = 0.0f, v = 0.0f;
        float        su = 0.0f, sv = 0.0f;
    };

    namespace ConstantBuffer
    {
        // NOTE: 非同期読み込みが有効でも完了待ちにならないよう、定数バッファを同期で作る。失敗で -1
        [[nodiscard]] NANAMI_API ConstantBufferHandle Create(int sizeInBytes);
        // NOTE: CPU 側の書き込み先。書いたら Update を呼ぶ
        [[nodiscard]] NANAMI_API void* Map(ConstantBufferHandle handle);
        NANAMI_API void                Update(ConstantBufferHandle handle);
        NANAMI_API void                Delete(ConstantBufferHandle handle);
        NANAMI_API void                Bind(ConstantBufferHandle handle, ShaderStage stage, int slot);
    }

    namespace VertexBuffer
    {
        // NOTE: ShaderVertex3D 用の頂点バッファ。失敗で -1
        [[nodiscard]] NANAMI_API VertexBufferHandle Create(int vertexCount);
        NANAMI_API bool              SetData(VertexBufferHandle handle, const ShaderVertex3D* vertices, int count, int offset = 0);
        NANAMI_API void              Delete(VertexBufferHandle handle);
    }

    namespace IndexBuffer
    {
        // NOTE: 32bit インデックスバッファ。失敗で -1
        [[nodiscard]] NANAMI_API IndexBufferHandle Create(int indexCount);
        NANAMI_API bool              SetData(IndexBufferHandle handle, const std::uint32_t* indices, int count, int offset = 0);
        NANAMI_API void              Delete(IndexBufferHandle handle);
    }

    // NOTE: -1 で標準シェーダーに戻す
    NANAMI_API void SetVertexShader(VertexShaderHandle handle);
    NANAMI_API void SetPixelShader(PixelShaderHandle handle);
    // NOTE: 設定中の頂点 / ピクセルシェーダーで三角形リストを描く
    NANAMI_API void DrawIndexedTriangles(VertexBufferHandle vertexBufferHandle, IndexBufferHandle indexBufferHandle);

    namespace RenderState
    {
        [[nodiscard]] NANAMI_API bool GetBackCulling();
        NANAMI_API void SetBackCulling(bool enabled);
        NANAMI_API void SetZBufferEnabled(bool enabled);
        NANAMI_API void SetZBufferWrite(bool enabled);
        NANAMI_API void SetWorldTransform(const glm::mat4& matrix);
        NANAMI_API void ResetWorldTransform();
    }
}
