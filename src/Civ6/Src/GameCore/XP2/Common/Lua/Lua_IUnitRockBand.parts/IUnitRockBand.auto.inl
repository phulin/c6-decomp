#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_IUnitRockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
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
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.parts/ScopedInstance.inl"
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
