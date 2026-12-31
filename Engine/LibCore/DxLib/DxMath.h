#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <DxLib.h>
#include <glm/fwd.hpp>

// NOTE: glm と DxLib の型の変換。公開ヘッダには出さず、DxLib を呼ぶ .cpp からだけ include する
namespace LibCore::Dxlib
{
    NANAMI_API VECTOR    ToDxVector  (const glm::vec3& vector);
    NANAMI_API glm::vec3 FromDxVector(const VECTOR& vector);
    NANAMI_API MATRIX    ToDxMatrix  (const glm::mat4& matrix);
    NANAMI_API glm::mat4 FromDxMatrix(const MATRIX& matrix);
}
