#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Lua_IUnitRockBand.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand.h"
namespace GameCore::Cache::Lua {
inline void IUnitRockBand::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline const char * IUnitRockBand::GetTypeName() { return "CacheUnitRockBand"; }
}
namespace GameCore::Cache::Lua {
inline int32 IUnitRockBand::lGetAlbumSales(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Unit::RockBand::GetAlbumSales);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnitRockBand::lGetRockBandLevel(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Unit::RockBand::GetRockBandLevel);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnitRockBand::lIsMaxLevel(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Unit::RockBand::IsMaxLevel);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnitRockBand::lIsMaxPromotions(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Unit::RockBand::IsMaxPromotions);
}
}
