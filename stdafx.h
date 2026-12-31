#pragma once
// NOTE: エンジン DLL を使う側 (NANAMI_ENGINE_USE_DLL = ゲーム exe / dll) には DxLib と Effekseer を見せない
//       ゲーム側に残った DxLib 呼び出しをリンクエラーにするため
#ifndef NANAMI_ENGINE_USE_DLL
#include <DxLib.h>
#include <EffekseerForDXLib.h>
#endif
#include <imgui.h>
#include <rx.hpp>
#include <Jolt/Jolt.h>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/fwd.hpp>
#include <algorithm>
#include <array>
#include <cassert>
#include <coroutine>
#include <filesystem>
#include <fstream>
#include <functional>
#include <memory>
#include <map>
#include <optional>
#include <queue>
#include <ranges>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <utility>
#include <vector>
