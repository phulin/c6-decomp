#include "GameCore/Lua/IGameReligion.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb55f0
const char * IGameReligion::GetTypeName() { return "GameReligion"; }

// Linux XP2 RVA 0x2cbecf0
void IGameReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cbf1e0
int32 IGameReligion::lHasBeenFounded(lua_State * L) {
    return BasicLuaMethod(L, &Game::Religion::HasBeenFounded);
}

// Linux XP2 RVA 0x2cbf230
int32 IGameReligion::lIsTooManyForReligion(lua_State * L) {
    return BasicLuaMethod(L, &Game::Religion::IsTooManyForReligion);
}

} // namespace GameCore::Lua
