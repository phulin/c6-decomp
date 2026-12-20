#include "GameCore/Cache/Lua/IGameNationalParks.hpp"
#include "GameCore/Cache/Game/NationalParks.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b240
const char * IGameNationalParks::GetTypeName() { return "CacheGameNationalParks"; }

// Linux XP2 RVA 0x27954e0
void IGameNationalParks::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
