#include "GameCore/Lua/IPlayerInfluence.hpp"
#include "GameCore/Player/Influence.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd62c0
const char * IPlayerInfluence::GetTypeName() { return "PlayerInfluence"; }

// Linux XP2 RVA 0x2cda710
void IPlayerInfluence::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
