#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IEmergencyManager : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Cache::Lua::IEmergencyManager, GameCore::Cache::Emergency::Manager">> {
public:
    // XP2 declaration 0x27824d0
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x2782560
    // DWARF: static int32 lGetEmergencyInfoTable(lua_State * L);
    static int32_t lGetEmergencyInfoTable(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2784090
    // DWARF: static int32 lGetNextBlockingEmergency(lua_State * L);
    static int32_t lGetNextBlockingEmergency(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27841a0
    // DWARF: static int32 lGetSingleEmergency(lua_State * L);
    static int32_t lGetSingleEmergency(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2785d50
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27861e0
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Cache::Lua
