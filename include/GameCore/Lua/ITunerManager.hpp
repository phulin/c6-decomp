#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class ITunerManager : public GameCore::Lua::StaticInstance<GameCore::Lua::ITunerManager, GameCore::Tuner::Manager> {
public:
    // Linux XP2 RVA 0x2ce9d50
    static const char* GetInstanceName() { return "DealManager"; }
    // XP2 declaration 0x2d3ec10
    static GameCore::Tuner::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2d3ec20
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2d3ec40
    static int32_t lRequestUpdate(lua_State * L);
};

} // namespace GameCore::Lua
