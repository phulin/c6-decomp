#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IAiDiplomacy : public GameCore::Lua::ScopedInstance<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic> {
public:
    // XP2 declaration 0x2c9f3e0
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2c9f500
    static int32_t lGetDiplomaticModifiers(lua_State * L);
public:
    // Linux XP2 RVA 0x2c9f640
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x2c9f650
    static int32_t lAdjustBaseDiplomacy(lua_State * L);
    // XP2 declaration 0x2c9f660
    static int32_t lGetDiplomaticScore(lua_State * L);
    // XP2 declaration 0x2c9f670
    static int32_t lGetDiplomaticState(lua_State * L);
    // XP2 declaration 0x2c9f680
    static int32_t lGetTradeWithHuman(lua_State * L);
    // XP2 declaration 0x2c9f690
    static int32_t lSetTradeWithHuman(lua_State * L);
public:
    // Linux XP2 RVA 0x2c9f9a0
    static const char* GetTypeName() { return "AiDiplomacy"; }
};

} // namespace GameCore::Lua
