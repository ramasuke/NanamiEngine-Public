#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <string>

#include "mat4x4.hpp"

// NOTE: 読み込み済みモデルへの、MV1 の int ハンドルを使った問い合わせ
namespace NanamiEngine::Platform::Render::Model
{
    // NOTE: ボーンなど、その名前のフレームの番号。無ければ -1
    [[nodiscard]] NANAMI_API int       SearchFrame(int modelHandle, const std::string& utf8FrameName);
    // NOTE: 最後に MV1SetMatrix された描画行列
    [[nodiscard]] NANAMI_API glm::mat4 GetMatrix(int modelHandle);
    // NOTE: GetMatrix を基準にした、フレームのローカル -> ワールド行列
    [[nodiscard]] NANAMI_API glm::mat4 GetFrameLocalWorldMatrix(int modelHandle, int frameIndex);
}
