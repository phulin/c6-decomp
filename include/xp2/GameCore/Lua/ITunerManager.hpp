#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class ITunerManager : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::ITunerManager, GameCore::Tuner::Manager">> {
public:
    // XP2 declaration 0x2ce9d50
    static const char * GetInstanceName();
    // XP2 declaration 0x2d3ec10
    // DWARF: static GameCore::Tuner::Manager * GetInstance(lua_State *, int);
    static GameCore::Tuner::Manager * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2d3ec20
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2d3ec40
    // DWARF: static int32 lRequestUpdate(lua_State * L);
    static int32_t lRequestUpdate(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
