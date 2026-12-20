#include "GameCore/Cache/Lua/IPlayer.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Lua/PlayerReference.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279b3f0
void IPlayer::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x279b920
const char * IPlayer::GetTypeName() { return "CachePlayer"; }

} // namespace GameCore::Cache::Lua
