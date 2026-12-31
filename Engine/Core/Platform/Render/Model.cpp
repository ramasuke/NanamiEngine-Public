#include "Model.h"

#include <DxLib.h>
#include "Engine/LibCore/DxLib/DxMath.h"
#include "Engine/LibCore/DxLib/ShiftJis.h"

namespace NanamiEngine::Platform::Render::Model
{
    int SearchFrame(const Platform::ModelHandle modelHandle, const std::string& utf8FrameName)
    {
        return MV1SearchFrame(modelHandle.AsPrimitive(), LibCore::Dxlib::Utf8ToShiftJis(utf8FrameName).c_str());
    }

    glm::mat4 GetMatrix(const Platform::ModelHandle modelHandle)
    {
        return LibCore::Dxlib::FromDxMatrix(MV1GetMatrix(modelHandle.AsPrimitive()));
    }

    glm::mat4 GetFrameLocalWorldMatrix(const Platform::ModelHandle modelHandle, const int frameIndex)
    {
        return LibCore::Dxlib::FromDxMatrix(MV1GetFrameLocalWorldMatrix(modelHandle.AsPrimitive(), frameIndex));
    }
}
