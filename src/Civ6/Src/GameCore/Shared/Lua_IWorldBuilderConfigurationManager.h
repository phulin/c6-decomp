#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::WorldBuilder::Configuration { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IWorldBuilderConfigurationManager : public GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderConfigurationManager, GameCore::WorldBuilder::Configuration::Manager> {
public:
    // XP2 declaration 0x2d403a0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2d408d0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2d40a60
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2d40430
    static int32 lGetMapValues(lua_State * L);
    // XP2 declaration 0x2d40720
    static int32 lGetMapValue(lua_State * L);
    // XP2 declaration 0x2d407e0
    static int32 lSetMapValue(lua_State * L);
};

} // namespace GameCore::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

namespace GameCore::Lua {
inline const char * IWorldBuilderConfigurationManager::GetTypeName() { return "WorldBuilderConfigurationManager"; }
}
