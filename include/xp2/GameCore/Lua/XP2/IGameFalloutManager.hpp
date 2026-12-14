#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/IGameFalloutManager.hpp"

namespace xp2::GameCore::Lua::XP2 {

class IGameFalloutManager : public GameCore::Lua::IGameFalloutManager {
public:
    // XP2 declaration 0x2cead60
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2ceadd0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2ceae40
    // DWARF: static int32 lGetReactorByIndex(lua_State * L);
    static int32_t lGetReactorByIndex(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2ceb090
    IGameFalloutManager();
protected:
    // XP2 declaration 0x2ceb0b0
    // DWARF: static int32 lGetReactorCount(lua_State * L);
    static int32_t lGetReactorCount(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua::XP2
