#include "GameCore/Cache/Lua/IPlayerInfluence.hpp"
#include "GameCore/Cache/Player/Influence.hpp"
#include "lua_State.hpp"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e9b0
const char * IPlayerInfluence::GetTypeName() { return "CachePlayerInfluence"; }

// Linux XP2 RVA 0x27a5180
void IPlayerInfluence::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
