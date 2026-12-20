#include "GameCore/Cache/Lua/IAiGrandStrategic.hpp"
#include "GameCore/Cache/AI/GrandStrategic.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x276e850
void IAiGrandStrategic::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x276efd0
const char * IAiGrandStrategic::GetTypeName() { return "CacheAiGrandStrategic"; }

} // namespace GameCore::Cache::Lua
