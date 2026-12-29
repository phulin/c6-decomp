#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::WorldBuilder::Mod { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IWorldBuilderModManager : public GameCore::Lua::ScopedInstance<GameCore::Lua::IWorldBuilderModManager, GameCore::WorldBuilder::Mod::Manager> {
public:
    // XP2 declaration 0x2d45ef0
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2d464a0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2d42230
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2d46010
    static int32 lGetLanguageByIndex(lua_State * L);
    // XP2 declaration 0x2d460b0
    static int32 lGetKeyStringPairByIndex(lua_State * L);
    // XP2 declaration 0x2d461d0
    static int32 lSetKeyStringPairByIndex(lua_State * L);
    // XP2 declaration 0x2d462a0
    static int32 lGetString(lua_State * L);
    // XP2 declaration 0x2d46350
    static int32 lSetString(lua_State * L);
    // XP2 declaration 0x2d46400
    static int32 lRemoveString(lua_State * L);
};

} // namespace GameCore::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline const char * IWorldBuilderModManager::GetTypeName() { return "WorldBuilderModManager"; }
}
