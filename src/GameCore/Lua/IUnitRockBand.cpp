#include "GameCore/Lua/IUnitRockBand.hpp"
#include "GameCore/Lua/ScriptUnits.hpp"
#include "c6/culture_operations/culture_operations.hpp"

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
    const int owner = band->experience ? band->experience->unit.owner : -1;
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

} // namespace GameCore::Lua
