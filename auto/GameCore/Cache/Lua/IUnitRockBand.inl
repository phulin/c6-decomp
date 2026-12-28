#pragma once
#include "GameCore/Cache/Lua/IUnitRockBand.hpp"
#include "lua_State.hpp"
#include "GameCore/Cache/Unit/RockBand.hpp"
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
