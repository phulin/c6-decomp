#pragma once

#include "Libraries.hpp"

namespace GameCore::WorldBuilder { class Manager; }
struct lua_State;

#include "GameCore/Lua/StaticInstance.hpp"
#include "int32.hpp"

namespace GameCore::Lua {

class IWorldBuilderManager_Inactive : public GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager> {
public:
    // XP2 declaration 0x2ce9f50
    static const char * GetInstanceName();
    // XP2 declaration 0x2d411b0
    static GameCore::WorldBuilder::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2d411c0
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2d42100
    static int32 lIsActive(lua_State * L);
};

} // namespace GameCore::Lua
