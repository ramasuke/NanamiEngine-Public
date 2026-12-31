#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <glm/vec3.hpp>

// NOTE: 描画中のカメラへの問い合わせ。DxLib の GetCameraPosition / ConvWorldPosToScreenPos などの、DxLib を出さない入口
namespace NanamiEngine::Platform::Render::Camera
{
    [[nodiscard]] NANAMI_API glm::vec3 Position();
    // NOTE: ラジアンで表した垂直視野角
    [[nodiscard]] NANAMI_API float     Fov();
    [[nodiscard]] NANAMI_API glm::vec3 UpVector();
    // NOTE: ワールド座標 -> 画面座標。z は 0..1 の深度で、範囲外なら背後などの視界の外
    [[nodiscard]] NANAMI_API glm::vec3 WorldToScreen(const glm::vec3& worldPosition);
    // NOTE: 画面座標 -> ワールド座標。画面座標の z は 0 でニア面、1 でファー面
    [[nodiscard]] NANAMI_API glm::vec3 ScreenToWorld(const glm::vec3& screenPosition);
    // NOTE: AABB が視錐台の完全に外か
    [[nodiscard]] NANAMI_API bool      IsBoxOutsideView(const glm::vec3& boxMin, const glm::vec3& boxMax);
}
