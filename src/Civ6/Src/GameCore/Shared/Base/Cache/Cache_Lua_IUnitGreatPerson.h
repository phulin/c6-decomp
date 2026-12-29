#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Unit { class GreatPerson; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IUnitGreatPerson : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson> {
public:
    // XP2 declaration 0x27b0a40
    static void Register(lua_State * L);
    // XP2 declaration 0x27b0ac0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27b0ab0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x27af6c0
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27b0f80
    static int32 lIsGreatPerson(lua_State * L);
    // XP2 declaration 0x27b0f90
    static int32 lGetIndividual(lua_State * L);
    // XP2 declaration 0x27b0fa0
    static int32 lGetClass(lua_State * L);
    // XP2 declaration 0x27b0fb0
    static int32 lGetActionCharges(lua_State * L);
    // XP2 declaration 0x27b0fc0
    static int32 lHasPassiveEffect(lua_State * L);
    // XP2 declaration 0x27b0c90
    static int32 lGetPassiveNameText(lua_State * L);
    // XP2 declaration 0x27b0cf0
    static int32 lGetPassiveEffectText(lua_State * L);
    // XP2 declaration 0x27b0d50
    static int32 lGetActivationHighlightPlots(lua_State * L);
    // XP2 declaration 0x27b0e40
    static int32 lGetAreaHighlightPlots(lua_State * L);
    // XP2 declaration 0x27b0f30
    static int32 lGetUnit(lua_State * L);
};

} // namespace GameCore::Cache::Lua
