#include "GameCore/Cache/Lua/IGameDiplomacy.hpp"
#include "GameCore/Cache/Game/DiplomaticRelations.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278b260
const char * IGameDiplomacy::GetTypeName() { return "CacheGameDiplomacy"; }

// Linux XP2 RVA 0x278ba60
void IGameDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
