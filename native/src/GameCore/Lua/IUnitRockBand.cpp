#include "GameCore/Lua/IUnitRockBand.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "lua_State.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce6660
void IUnitRockBand::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ce6690
int32 IUnitRockBand::lIsMaxLevel(lua_State * L) {
    return BasicLuaMethod(L, &Unit::RockBand::IsMaxLevel);
}

// Linux XP2 RVA 0x2ce66a0
int32 IUnitRockBand::lIsMaxPromotions(lua_State * L) {
    return BasicLuaMethod(L, &Unit::RockBand::IsMaxPromotions);
}

// Linux XP2 RVA 0x2ce67f0
const char * IUnitRockBand::GetTypeName() { return "Unit::RockBand"; }

} // namespace GameCore::Lua
