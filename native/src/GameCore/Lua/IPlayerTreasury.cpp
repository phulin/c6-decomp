#include "GameCore/Lua/IPlayerTreasury.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd6250
const char * IPlayerTreasury::GetTypeName() { return "PlayerTreasury"; }

// Linux XP2 RVA 0x2cddd90
void IPlayerTreasury::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
