#pragma once

#include "Libraries.hpp"

namespace GameCore::Tuner { class Manager; }
struct lua_State;

#include "GameCore/Lua/StaticInstance.hpp"
#include "int32.hpp"

namespace GameCore::Lua {

class ITunerManager : public GameCore::Lua::StaticInstance<GameCore::Lua::ITunerManager, GameCore::Tuner::Manager> {
public:
    // XP2 declaration 0x2ce9d50
    static const char * GetInstanceName();
    // XP2 declaration 0x2d3ec10
    static GameCore::Tuner::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2d3ec20
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2d3ec40
    static int32 lRequestUpdate(lua_State * L);
};

} // namespace GameCore::Lua
