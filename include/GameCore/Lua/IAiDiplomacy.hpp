#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Lua {

class IAiDiplomacy : public GameCore::Lua::ScopedInstance<GameCore::Lua::IAiDiplomacy, GameCore::AI::Diplomatic> {
public:
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2c9f500
    static int32_t lGetDiplomaticModifiers(lua_State * L);
public:
    static void HandleMissingInstance(lua_State* L);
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
    static const char* GetTypeName();
};

} // namespace GameCore::Lua
