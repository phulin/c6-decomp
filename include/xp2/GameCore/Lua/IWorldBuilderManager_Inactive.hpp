#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticInstance.hpp"

namespace xp2::GameCore::Lua {

class IWorldBuilderManager_Inactive : public GameCore::Lua::StaticInstance<xp2::Type<"GameCore::Lua::IWorldBuilderManager_Inactive, GameCore::WorldBuilder::Manager">> {
public:
    // XP2 declaration 0x2ce9f50
    static const char * GetInstanceName();
    // XP2 declaration 0x2d411b0
    // DWARF: static GameCore::WorldBuilder::Manager * GetInstance(lua_State *, int);
    static GameCore::WorldBuilder::Manager * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2d411c0
    // DWARF: static void RegisterMembers(lua_State * L);
    static void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2d42100
    // DWARF: static int32 lIsActive(lua_State * L);
    static int32_t lIsActive(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Lua
