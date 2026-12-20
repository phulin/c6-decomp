#include "GameCore/Lua/IMapFeatureManager.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce9cd0
const char * IMapFeatureManager::GetInstanceName() { return "MapFeatureManager"; }

} // namespace GameCore::Lua
