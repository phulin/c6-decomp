#include "GameCore/Cache/Lua/IEmergencyManager.hpp"
#include "GameCore/Cache/Emergency/Manager.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2785d50
void IEmergencyManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27861e0
const char * IEmergencyManager::GetTypeName() { return "CacheEmergencyManager"; }

} // namespace GameCore::Cache::Lua
