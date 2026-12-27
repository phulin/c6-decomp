#pragma once

#include "Libraries.hpp"

namespace GameCore::Rules::Economic { class Instance; }
namespace GameCore::Rules { class IInstance; }

#include "GameCore/GameSpeedTypes.hpp"
#include "GameCore/GameSpeed_ScalingTypes.hpp"

namespace GameCore::Rules::Economic {

// XP2 declaration 0x2be2d80
GameCore::Rules::IInstance * Create();
// XP2 declaration 0x2be3980
int GameSpeedScalingMultiplier(int iStandardSpeedValue, GameCore::GameSpeedTypes eCurrentSpeed, GameCore::GameSpeed_ScalingTypes uScalingHash);
// XP2 declaration 0x2be2dd0
GameCore::Rules::Economic::Instance & Get();

} // namespace GameCore::Rules::Economic
