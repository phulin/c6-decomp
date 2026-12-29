#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Unit { class RockBand; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IUnitRockBand : public GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IUnitRockBand, GameCore::Cache::Unit::RockBand> {
public:
    // XP2 declaration 0x27b43c0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27b4710
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x27b48f0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27b4500
    static int32 lGetUnit(lua_State * L);
    // XP2 declaration 0x27b4720
    static int32 lGetRockBandLevel(lua_State * L);
    // XP2 declaration 0x27b4750
    static int32 lGetAlbumSales(lua_State * L);
    // XP2 declaration 0x27b4730
    static int32 lIsMaxLevel(lua_State * L);
    // XP2 declaration 0x27b4740
    static int32 lIsMaxPromotions(lua_State * L);
    // XP2 declaration 0x27b4530
    static int32 lGetActivationHighlightPlots(lua_State * L);
    // XP2 declaration 0x27b4620
    static int32 lGetAreaHighlightPlots(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_RockBand.h"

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
