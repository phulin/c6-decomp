#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IGameDiplomacy : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IGameDiplomacy, GameCore::Cache::Game::DiplomaticRelations">> {
public:
    // XP2 declaration 0x278b260
    static const char * GetTypeName();
    // XP2 declaration 0x278b9f0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278ba60
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278ba70
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x278bae0
    // DWARF: static int32 lGetMinPeaceDuration(lua_State * L);
    static int32_t lGetMinPeaceDuration(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278bb10
    // DWARF: static int32 lGetDenounceTimeLimit(lua_State * L);
    static int32_t lGetDenounceTimeLimit(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x278bb40
    IGameDiplomacy();
};

} // namespace xp2::GameCore::Cache::Lua
