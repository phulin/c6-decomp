#include "GameCore/Cache/Lua/IPlayerTreasury.hpp"
#include "GameCore/Cache/Player/Treasury.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e970
const char * IPlayerTreasury::GetTypeName() { return "CachePlayerTreasury"; }

// Linux XP2 RVA 0x27a9370
void IPlayerTreasury::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
