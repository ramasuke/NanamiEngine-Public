#pragma once
#include "Engine/Core/Api/NanamiApi.h"
#include <auto_unit/marker.h>

// NOTE: DxLib と Effekseer のハンドル。種類ごとに型を分け、取り違えをコンパイルで止める
// WARNING: 無いことを表す値は -1 だが、既定のコンストラクタは 0 を入れる。メンバは Invalid() で初期化する
namespace NanamiEngine::Platform
{
    // NOTE: DxLib のハンドルは種類の番号が 1 から始まるので、0 以下はすべて無効
    // NOTE: MV1 モデル
    struct NANAMI_API ModelHandle final
    {
        AUTO_UNIT_OF(ModelHandle, int)

        [[nodiscard]] static constexpr ModelHandle Invalid() { return ModelHandle(-1); }
        [[nodiscard]] constexpr bool IsValid() const { return value_ > 0; }
    };

    // NOTE: 画像。描画先の画面と動画も DxLib では同じ種類になる
    struct NANAMI_API GraphHandle final
    {
        AUTO_UNIT_OF(GraphHandle, int)

        [[nodiscard]] static constexpr GraphHandle Invalid() { return GraphHandle(-1); }
        [[nodiscard]] constexpr bool IsValid() const { return value_ > 0; }
    };

    // NOTE: フォント
    struct NANAMI_API FontHandle final
    {
        AUTO_UNIT_OF(FontHandle, int)

        [[nodiscard]] static constexpr FontHandle Invalid() { return FontHandle(-1); }
        [[nodiscard]] constexpr bool IsValid() const { return value_ > 0; }
    };

    // NOTE: 音
    struct NANAMI_API SoundHandle final
    {
        AUTO_UNIT_OF(SoundHandle, int)

        [[nodiscard]] static constexpr SoundHandle Invalid() { return SoundHandle(-1); }
        [[nodiscard]] constexpr bool IsValid() const { return value_ > 0; }
    };

    // NOTE: 頂点シェーダー
    struct NANAMI_API VertexShaderHandle final
    {
        AUTO_UNIT_OF(VertexShaderHandle, int)

        [[nodiscard]] static constexpr VertexShaderHandle Invalid() { return VertexShaderHandle(-1); }
        [[nodiscard]] constexpr bool IsValid() const { return value_ > 0; }
    };

    // NOTE: ピクセルシェーダー
    struct NANAMI_API PixelShaderHandle final
    {
        AUTO_UNIT_OF(PixelShaderHandle, int)

        [[nodiscard]] static constexpr PixelShaderHandle Invalid() { return PixelShaderHandle(-1); }
        [[nodiscard]] constexpr bool IsValid() const { return value_ > 0; }
    };

    // NOTE: シェーダーの定数バッファ
    struct NANAMI_API ConstantBufferHandle final
    {
        AUTO_UNIT_OF(ConstantBufferHandle, int)

        [[nodiscard]] static constexpr ConstantBufferHandle Invalid() { return ConstantBufferHandle(-1); }
        [[nodiscard]] constexpr bool IsValid() const { return value_ > 0; }
    };

    // NOTE: 頂点バッファ
    struct NANAMI_API VertexBufferHandle final
    {
        AUTO_UNIT_OF(VertexBufferHandle, int)

        [[nodiscard]] static constexpr VertexBufferHandle Invalid() { return VertexBufferHandle(-1); }
        [[nodiscard]] constexpr bool IsValid() const { return value_ > 0; }
    };

    // NOTE: インデックスバッファ
    struct NANAMI_API IndexBufferHandle final
    {
        AUTO_UNIT_OF(IndexBufferHandle, int)

        [[nodiscard]] static constexpr IndexBufferHandle Invalid() { return IndexBufferHandle(-1); }
        [[nodiscard]] constexpr bool IsValid() const { return value_ > 0; }
    };

    // NOTE: Effekseer のハンドルは 0 も有効なので、-1 だけを無効とする
    // NOTE: 読み込んだ Effekseer のエフェクト
    struct NANAMI_API EffectResourceHandle final
    {
        AUTO_UNIT_OF(EffectResourceHandle, int)

        [[nodiscard]] static constexpr EffectResourceHandle Invalid() { return EffectResourceHandle(-1); }
        [[nodiscard]] constexpr bool IsValid() const { return value_ != -1; }
    };

    // NOTE: 再生中の Effekseer のエフェクト
    struct NANAMI_API PlayingEffectHandle final
    {
        AUTO_UNIT_OF(PlayingEffectHandle, int)

        [[nodiscard]] static constexpr PlayingEffectHandle Invalid() { return PlayingEffectHandle(-1); }
        [[nodiscard]] constexpr bool IsValid() const { return value_ != -1; }
    };
}
