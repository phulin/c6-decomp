#include "GameCore/Cache/Lua/IPlayerDiplomacy.hpp"
#include "GameCore/Cache/Player/Diplomacy.hpp"
#include "GameCore/Player/MissionHistoryRecord.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e940
const char * IPlayerDiplomacy::GetTypeName() { return "CacheTeamDiplomacy"; }

// Linux XP2 RVA 0x27a1ca0
void IPlayerDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
