#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IUnitGreatPerson : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IUnitGreatPerson, GameCore::Cache::Unit::GreatPerson">> {
public:
    // XP2 declaration 0x27af6c0
    static const char * GetTypeName();
    // XP2 declaration 0x27b0a40
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b0ab0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b0ac0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27b0c90
    // DWARF: static int32 lGetPassiveNameText(lua_State * L);
    static int32_t lGetPassiveNameText(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b0cf0
    // DWARF: static int32 lGetPassiveEffectText(lua_State * L);
    static int32_t lGetPassiveEffectText(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b0d50
    // DWARF: static int32 lGetActivationHighlightPlots(lua_State * L);
    static int32_t lGetActivationHighlightPlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b0e40
    // DWARF: static int32 lGetAreaHighlightPlots(lua_State * L);
    static int32_t lGetAreaHighlightPlots(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b0f30
    // DWARF: static int32 lGetUnit(lua_State * L);
    static int32_t lGetUnit(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x27b0f60
    IUnitGreatPerson();
protected:
    // XP2 declaration 0x27b0f80
    // DWARF: static int32 lIsGreatPerson(lua_State * L);
    static int32_t lIsGreatPerson(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b0f90
    // DWARF: static int32 lGetIndividual(lua_State * L);
    static int32_t lGetIndividual(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b0fa0
    // DWARF: static int32 lGetClass(lua_State * L);
    static int32_t lGetClass(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b0fb0
    // DWARF: static int32 lGetActionCharges(lua_State * L);
    static int32_t lGetActionCharges(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27b0fc0
    // DWARF: static int32 lHasPassiveEffect(lua_State * L);
    static int32_t lHasPassiveEffect(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
