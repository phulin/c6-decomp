#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class RockBand; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IUnitRockBand : public GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitRockBand, GameCore::Unit::RockBand> {
public:
    // XP2 declaration 0x2ce65a0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2ce6660
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2ce67f0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2ce6670
    static int32 lGetLevel(lua_State * L);
    // XP2 declaration 0x2ce6680
    static int32 lGetAlbumSales(lua_State * L);
    // XP2 declaration 0x2ce6690
    static int32 lIsMaxLevel(lua_State * L);
    // XP2 declaration 0x2ce66a0
    static int32 lIsMaxPromotions(lua_State * L);
};

} // namespace GameCore::Lua
