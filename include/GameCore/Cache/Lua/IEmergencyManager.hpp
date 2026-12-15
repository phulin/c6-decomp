#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Cache::Lua {

class IEmergencyManager : public GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IEmergencyManager, GameCore::Cache::Emergency::Manager> {
public:
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2782560
    static int32_t lGetEmergencyInfoTable(lua_State * L);
    // XP2 declaration 0x2784090
    static int32_t lGetNextBlockingEmergency(lua_State * L);
    // XP2 declaration 0x27841a0
    static int32_t lGetSingleEmergency(lua_State * L);
public:
    static void HandleMissingInstance(lua_State* L);
    static const char* GetTypeName();
};

} // namespace GameCore::Cache::Lua
