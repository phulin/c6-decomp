#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IUnitAbility : public GameCore::Lua::ScopedInstance<GameCore::Lua::IUnitAbility, GameCore::Unit::Instance> {
public:
    // XP2 declaration 0x2ce3a10
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x2ce3eb0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x2ce3a00
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x2ce3b50
    static int32 lCanHaveAbility(lua_State * L);
    // XP2 declaration 0x2ce3bb0
    static int32 lGetAbilities(lua_State * L);
    // XP2 declaration 0x2ce3ce0
    static int32 lAddAbilityCount(lua_State * L);
    // XP2 declaration 0x2ce3d30
    static int32 lRemoveAbilityCount(lua_State * L);
    // XP2 declaration 0x2ce3d80
    static int32 lChangeAbilityCount(lua_State * L);
    // XP2 declaration 0x2ce3df0
    static int32 lHasAbility(lua_State * L);
    // XP2 declaration 0x2ce3e50
    static int32 lGetAbilityCount(lua_State * L);
};

inline const char * IUnitAbility::GetTypeName() { return "UnitAbility"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
