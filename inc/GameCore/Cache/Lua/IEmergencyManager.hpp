#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Emergency { class Manager; }
struct lua_State;

#include "GameCore/Lua/ScopedInstance.hpp"
#include "int32.hpp"

namespace GameCore::Cache::Lua {

class IEmergencyManager : public GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IEmergencyManager, GameCore::Cache::Emergency::Manager> {
public:
    // XP2 declaration 0x27824d0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2785d50
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x27861e0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2782560
    static int32 lGetEmergencyInfoTable(lua_State * L);
    // XP2 declaration 0x2784090
    static int32 lGetNextBlockingEmergency(lua_State * L);
    // XP2 declaration 0x27841a0
    static int32 lGetSingleEmergency(lua_State * L);
};

} // namespace GameCore::Cache::Lua
