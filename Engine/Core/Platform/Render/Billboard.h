#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <glm/vec3.hpp>
#include "Engine/Core/Platform/Handle/DxHandle.h"

namespace NanamiEngine::Platform::Render::Billboard
{
    // NOTE: カメラ正対の板を描く。center はワールド座標、size はワールド単位の横幅、angle はラジアンで表した画面上の回転
    NANAMI_API void Draw(const glm::vec3& center, float size, float angle, Platform::GraphHandle graphHandle);
}
