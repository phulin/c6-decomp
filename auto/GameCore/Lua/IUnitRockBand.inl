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
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
namespace GameCore::Lua {
inline void IUnitRockBand::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline void IUnitRockBand::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetLevel, 0, "lGetLevel", 0);
    lua_setfield(L, t, "GetLevel");
    hks_pushnamedcclosure(L, lGetAlbumSales, 0, "lGetAlbumSales", 0);
    lua_setfield(L, t, "GetAlbumSales");
    hks_pushnamedcclosure(L, lIsMaxLevel, 0, "lIsMaxLevel", 0);
    lua_setfield(L, t, "IsMaxLevel");
    hks_pushnamedcclosure(L, lIsMaxPromotions, 0, "lIsMaxPromotions", 0);
    lua_setfield(L, t, "IsMaxPromotions");
}
}
