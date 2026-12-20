#include "GameCore/Lua/IPlayerCulture.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Culture.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd6260
const char * IPlayerCulture::GetTypeName() { return "PlayerCulture"; }

// Linux XP2 RVA 0x2cd7640
void IPlayerCulture::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cd7de0
int32 IPlayerCulture::lCivicCompletedThisTurn(lua_State * L) {
    return BasicLuaMethod(L, &Player::Culture::CivicCompletedThisTurn);
}

} // namespace GameCore::Lua
