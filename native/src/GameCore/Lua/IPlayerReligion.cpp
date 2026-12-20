#include "GameCore/Lua/IPlayerReligion.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cd6280
const char * IPlayerReligion::GetTypeName() { return "PlayerReligion"; }

// Linux XP2 RVA 0x2cdbf10
void IPlayerReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cdbf60
int32 IPlayerReligion::lHasLaunchedInquisition(lua_State * L) {
    return BasicLuaMethod(L, &Player::Religion::HasLaunchedInquisition);
}

} // namespace GameCore::Lua
