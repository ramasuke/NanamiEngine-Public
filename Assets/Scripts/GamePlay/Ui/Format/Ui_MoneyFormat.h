#pragma once
#include <string>
#include "Scripts/Core/Game/StatusParameter/Money/Money.h"

namespace GamePlay::Ui
{
    // NOTE: 1240 -> "1,240 G"
    [[nodiscard]] std::string FormatMoney(GameCore::StatusParameter::Money money);
}
