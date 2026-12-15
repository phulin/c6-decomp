#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class ITunerManager : public GameCore::Lua::StaticInstance<GameCore::Lua::ITunerManager, GameCore::Tuner::Manager> {
public:
    static const char* GetInstanceName();
    // XP2 declaration 0x2d3ec10
    static GameCore::Tuner::Manager * GetInstance(lua_State *, int);
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2d3ec40
    static int32_t lRequestUpdate(lua_State * L);
};

} // namespace GameCore::Lua
