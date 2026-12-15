#include "GameCore/Lua/IUnitRockBand.hpp"
#include "GameCore/Lua/ScriptUnits.hpp"
#include "GameCore/Unit/RockBand.hpp"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ce65a0
void IUnitRockBand::PushMethods(lua_State* L, int t) {
    GameCore::Lua::detail::setMethod(L, t, "GetLevel", lGetLevel);
    GameCore::Lua::detail::setMethod(L, t, "GetAlbumSales", lGetAlbumSales);
    GameCore::Lua::detail::setMethod(L, t, "IsMaxLevel", lIsMaxLevel);
    GameCore::Lua::detail::setMethod(L, t, "IsMaxPromotions", lIsMaxPromotions);
}

// Linux XP2 RVA 0x2ce6670
int32_t IUnitRockBand::lGetLevel(lua_State* L) {
    return BasicLuaMethod(L, &Unit::RockBand::GetLevel);
}

// Linux XP2 RVA 0x2ce6680
int32_t IUnitRockBand::lGetAlbumSales(lua_State* L) {
    auto* band = GetInstance(L, 1);
    const int owner = int(band->parent.GetOwner());
    Args::pushValue(L, band->GetAlbumSales(owner, unitGrants(L)));
    return 1;
}

// Linux XP2 RVA 0x2ce6690
int32_t IUnitRockBand::lIsMaxLevel(lua_State* L) {
    return BasicLuaMethod(L, &Unit::RockBand::IsMaxLevel);
}

// Linux XP2 RVA 0x2ce66a0
int32_t IUnitRockBand::lIsMaxPromotions(lua_State* L) {
    return BasicLuaMethod(L, &Unit::RockBand::IsMaxPromotions);
}

// Linux XP2 RVA 0x2ce6660
void IUnitRockBand::HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2ce67f0
const char* IUnitRockBand::GetTypeName() { return "Unit::RockBand"; }

} // namespace GameCore::Lua
