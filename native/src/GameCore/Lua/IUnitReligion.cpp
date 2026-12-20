#include "GameCore/Lua/IUnitReligion.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Unit/Religion.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce39f0
const char * IUnitReligion::GetTypeName() { return "Unit::Religion"; }

// Linux XP2 RVA 0x2ce5f50
void IUnitReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ce6090
int32 IUnitReligion::lIsConvertsBarbarians(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Religion::IsConvertsBarbarians);
}

// Linux XP2 RVA 0x2ce60a0
int32 IUnitReligion::lSetConvertsBarbarians(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Religion::SetConvertsBarbarians);
}

// Linux XP2 RVA 0x2ce60b0
int32 IUnitReligion::lIsNoForeignSpread(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Religion::IsNoForeignSpread);
}

// Linux XP2 RVA 0x2ce60c0
int32 IUnitReligion::lSetNoForeignSpread(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Religion::SetNoForeignSpread);
}

} // namespace GameCore::Lua
