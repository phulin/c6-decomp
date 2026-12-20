#include "GameCore/Lua/IPlayerTrade.hpp"
#include "GameCore/Player/Trade.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd6230
const char * IPlayerTrade::GetTypeName() { return "PlayerTrade"; }

// Linux XP2 RVA 0x2cdd960
void IPlayerTrade::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
