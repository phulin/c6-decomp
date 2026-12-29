#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
namespace GameCore::Player::Operations {
inline const char * Manager::GetSafeKeyName(uint uiKey) {
    const char * name = GetKeyName(uiKey);
    return name ? name : "Unknown";
}
}
