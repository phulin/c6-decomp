#include "GameCore/Lua/IPlayerEras.hpp"
#include "GameCore/Player/Eras.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd62d0
const char * IPlayerEras::GetTypeName() { return "PlayerEras"; }

// Linux XP2 RVA 0x2cd9c30
void IPlayerEras::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
