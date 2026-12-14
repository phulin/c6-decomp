#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticInstance.hpp"

namespace GameCore::Lua {

class IWorldBuilderManager_Inactive : public GameCore::Lua::StaticInstance<GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager> {
public:
    // Linux XP2 RVA 0x2ce9f50
    static const char* GetInstanceName() { return "WorldBuilder"; }
    // XP2 declaration 0x2d411b0
    static GameCore::WorldBuilder::Manager * GetInstance(lua_State *, int);
    // XP2 declaration 0x2d411c0
    static void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2d42100
    static int32_t lIsActive(lua_State * L);
};

} // namespace GameCore::Lua
