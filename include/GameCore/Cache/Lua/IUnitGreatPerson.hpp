#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IUnitGreatPerson : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson> {
public:
    // Linux XP2 RVA 0x27af6c0
    static const char* GetTypeName() { return "CacheUnitGreatPerson"; }
    // XP2 declaration 0x27b0a40
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27b0ab0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27b0ac0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27b0c90
    static int32_t lGetPassiveNameText(lua_State * L);
    // XP2 declaration 0x27b0cf0
    static int32_t lGetPassiveEffectText(lua_State * L);
    // XP2 declaration 0x27b0d50
    static int32_t lGetActivationHighlightPlots(lua_State * L);
    // XP2 declaration 0x27b0e40
    static int32_t lGetAreaHighlightPlots(lua_State * L);
    // XP2 declaration 0x27b0f30
    static int32_t lGetUnit(lua_State * L);
public:
    // XP2 declaration 0x27b0f60
    IUnitGreatPerson();
protected:
    // XP2 declaration 0x27b0f80
    static int32_t lIsGreatPerson(lua_State * L);
    // XP2 declaration 0x27b0f90
    static int32_t lGetIndividual(lua_State * L);
    // XP2 declaration 0x27b0fa0
    static int32_t lGetClass(lua_State * L);
    // XP2 declaration 0x27b0fb0
    static int32_t lGetActionCharges(lua_State * L);
    // XP2 declaration 0x27b0fc0
    static int32_t lHasPassiveEffect(lua_State * L);
};

} // namespace GameCore::Cache::Lua
