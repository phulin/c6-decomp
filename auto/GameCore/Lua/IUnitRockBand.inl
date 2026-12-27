#pragma once
#include "GameCore/Lua/IUnitRockBand.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "lua_State.hpp"
namespace GameCore::Lua {
inline int32 IUnitRockBand::lIsMaxLevel(lua_State * L) {
    return BasicLuaMethod(L, &Unit::RockBand::IsMaxLevel);
}
}
namespace GameCore::Lua {
inline int32 IUnitRockBand::lIsMaxPromotions(lua_State * L) {
    return BasicLuaMethod(L, &Unit::RockBand::IsMaxPromotions);
}
}
namespace GameCore::Lua {
inline int32 IUnitRockBand::lGetLevel(lua_State* L) {
    return BasicLuaMethod(L, &Unit::RockBand::GetLevel);
}
}
namespace GameCore::Lua {
inline int32 IUnitRockBand::lGetAlbumSales(lua_State* L) {
    return BasicLuaMethod(L, &Unit::RockBand::GetAlbumSales);
}
}
namespace GameCore::Lua {
inline const char * IUnitRockBand::GetTypeName() { return "Unit::RockBand"; }
}
