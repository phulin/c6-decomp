#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI { class Diplomatic; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IAiDiplomacy : public GameCore::Lua::ScopedInstance<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic> {
public:
    // XP2 declaration 0x2c9f3e0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2c9f640
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2c9f9a0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2c9f650
    static int32 lAdjustBaseDiplomacy(lua_State * L);
    // XP2 declaration 0x2c9f660
    static int32 lGetDiplomaticScore(lua_State * L);
    // XP2 declaration 0x2c9f670
    static int32 lGetDiplomaticState(lua_State * L);
    // XP2 declaration 0x2c9f500
    static int32 lGetDiplomaticModifiers(lua_State * L);
    // XP2 declaration 0x2c9f680
    static int32 lGetTradeWithHuman(lua_State * L);
    // XP2 declaration 0x2c9f690
    static int32 lSetTradeWithHuman(lua_State * L);
};

} // namespace GameCore::Lua
