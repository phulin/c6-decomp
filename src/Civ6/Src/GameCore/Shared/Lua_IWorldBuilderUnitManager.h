#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::WorldBuilder::Unit { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IWorldBuilderUnitManager : public GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderUnitManager, GameCore::WorldBuilder::Unit::Manager> {
public:
    // XP2 declaration 0x2d47db0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2d48140
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2d42210
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2d47e70
    static int32 lCreate(lua_State * L);
    // XP2 declaration 0x2d47f60
    static int32 lRemove(lua_State * L);
    // XP2 declaration 0x2d47fd0
    static int32 lRemoveAt(lua_State * L);
    // XP2 declaration 0x2d480f0
    static int32 lRemoveAll(lua_State * L);
};

} // namespace GameCore::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline const char * IWorldBuilderUnitManager::GetTypeName() { return "WorldBuilderUnitManager"; }
}
