#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <string>

#include "Engine/LibCore/DxLib/BlendMode.h"
#include "Engine/Core/Platform/Handle/DxHandle.h"

namespace NanamiEngine::Module::Component
{
    // NOTE: 材質ごとの描画切り替えの受け渡し用データ
    struct NANAMI_API MaterialShaderPass
    {
        Platform::VertexShaderHandle  vsHandle       = Platform::VertexShaderHandle::Invalid();
        Platform::PixelShaderHandle  psHandle       = Platform::PixelShaderHandle::Invalid();
        Platform::ConstantBufferHandle  cbHandle       = Platform::ConstantBufferHandle::Invalid();    // b4に積む定数バッファ。ポリシー側が生成・更新済みであること
        LibCore::Dxlib::BlendMode blendMode = LibCore::Dxlib::BlendMode::NoBlend;
        int  blendParam     = 0;
        bool disableZWrite  = false; // DxLibのZ書き込み制御はモデル単位しか無いため、1つでもtrueならモデル全体がOFFになる
        bool disableCulling = false; // この材質を使うメッシュを両面描画にする
    };

    // NOTE: 同じ GameObject の兄弟コンポーネントが実装し、材質名ごとの描画パスをモデル描画側へ渡す
    class NANAMI_API IModelMaterialShaderPolicy
    {
    public:
        virtual ~IModelMaterialShaderPolicy() = default;

        // NOTE: 引き受けるなら outPass を埋めて true を返す。通常パス専用で、定数バッファもここで更新する
        [[nodiscard]] virtual bool TryGetMaterialShaderPass(const std::string& materialName, MaterialShaderPass& outPass) = 0;

        // WARNING: 影パス専用。定数バッファの更新が二重に走らないよう、副作用を持たせない
        [[nodiscard]] virtual bool ShouldDrawShadow(const std::string& materialName) = 0;
    };
}
