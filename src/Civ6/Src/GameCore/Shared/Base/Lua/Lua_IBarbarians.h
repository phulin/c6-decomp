#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Barbarian { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IBarbarianTribes : public GameCore::Lua::ScopedInstance<GameCore::Lua::IBarbarianTribes, GameCore::Barbarian::Manager> {
public:
    // XP2 declaration 0x2ca07f0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2ca08b0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2ca0a90
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2ca08c0
    static int32 lCreateTribeOfType(lua_State * L);
    // XP2 declaration 0x2ca08d0
    static int32 lCreateSpecificTribe(lua_State * L);
    // XP2 declaration 0x2ca08e0
    static int32 lCreateTribeUnits(lua_State * L);
    // XP2 declaration 0x2ca08f0
    static int32 lStartOperationWithCityTarget(lua_State * L);
};

} // namespace GameCore::Lua
