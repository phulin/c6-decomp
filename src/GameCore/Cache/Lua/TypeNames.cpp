#include "GameCore/Cache/Lua/ICities.hpp"
#include "GameCore/Cache/Lua/ICityManager.hpp"
#include "GameCore/Cache/Lua/IDealManager.hpp"
#include "GameCore/Cache/Lua/IDiplomacyManager.hpp"
#include "GameCore/Cache/Lua/IGame.hpp"
#include "GameCore/Cache/Lua/IMap.hpp"
#include "GameCore/Cache/Lua/IPlayerManager.hpp"
#include "GameCore/Cache/Lua/IPlayerVisibilityManager.hpp"
#include "GameCore/Cache/Lua/IUnitManager.hpp"
#include "GameCore/Cache/Lua/IUnits.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2770fb0
const char * ICities::GetInstanceName() { return "Cities"; }

// Linux XP2 RVA 0x277c990
const char * ICityManager::GetInstanceName() { return "CityManager"; }

// Linux XP2 RVA 0x27803a0
const char * IDealManager::GetInstanceName() { return "DealManager"; }

// Linux XP2 RVA 0x2781580
const char * IDiplomacyManager::GetInstanceName() { return "DiplomacyManager"; }

// Linux XP2 RVA 0x278b1d0
const char * IGame::GetInstanceName() { return "Game"; }

// Linux XP2 RVA 0x27997a0
const char * IMap::GetInstanceName() { return "Map"; }

// Linux XP2 RVA 0x27a66b0
const char * IPlayerManager::GetInstanceName() { return "PlayerManager"; }

// Linux XP2 RVA 0x27aab70
const char * IPlayerVisibilityManager::GetInstanceName() { return "PlayerVisibilityManager"; }

// Linux XP2 RVA 0x27b41b0
const char * IUnitManager::GetInstanceName() { return "UnitManager"; }

// Linux XP2 RVA 0x27b5e10
const char * IUnits::GetInstanceName() { return "Units"; }

} // namespace GameCore::Cache::Lua
