#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <string>

#include <glm/mat4x4.hpp>
#include "Engine/Core/Platform/Handle/DxHandle.h"

// NOTE: 読み込み済みモデルへの、MV1 の int ハンドルを使った問い合わせ
namespace NanamiEngine::Platform::Render::Model
{
    // NOTE: ボーンなど、その名前のフレームの番号。無ければ -1
    [[nodiscard]] NANAMI_API int       SearchFrame(Platform::ModelHandle modelHandle, const std::string& utf8FrameName);
    // NOTE: 最後に MV1SetMatrix された描画行列
    [[nodiscard]] NANAMI_API glm::mat4 GetMatrix(Platform::ModelHandle modelHandle);
    // NOTE: GetMatrix を基準にした、フレームのローカル -> ワールド行列
    [[nodiscard]] NANAMI_API glm::mat4 GetFrameLocalWorldMatrix(Platform::ModelHandle modelHandle, int frameIndex);
}
