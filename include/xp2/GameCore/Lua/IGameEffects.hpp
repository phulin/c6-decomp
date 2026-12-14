#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticVirtualInstance.hpp"

namespace xp2::GameCore::Lua {

class IGameEffects : public GameCore::Lua::StaticVirtualInstance<xp2::Type<"GameCore::Lua::IGameEffects, GameEffects::Instance">> {
public:
    // XP2 declaration 0x2cb7b30
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb7ba0
    // DWARF: static GameEffects::Instance * GetInstance(lua_State * L, int idx);
    static GameEffects::Instance * GetInstance(xp2::Type<"lua_State"> * L, int idx);
    // XP2 declaration 0x2cb7bb0
    // DWARF: virtual void RegisterMembers(lua_State * L);
    virtual void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2cb7f10
    // DWARF: static int32 lGetModifierCount(lua_State * L);
    static int32_t lGetModifierCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb7f50
    // DWARF: static int32 lGetModifiers(lua_State * L);
    static int32_t lGetModifiers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb8010
    // DWARF: static int32 lGetModifierDefinition(lua_State * L);
    static int32_t lGetModifierDefinition(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb8420
    // DWARF: static int32 lGetModifierActive(lua_State * L);
    static int32_t lGetModifierActive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb8480
    // DWARF: static int32 lGetModifierArgumentString(lua_State * L);
    static int32_t lGetModifierArgumentString(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb8580
    // DWARF: static int32 lGetModifierOwner(lua_State * L);
    static int32_t lGetModifierOwner(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb85f0
    // DWARF: static int32 lGetModifierOwnerRequirementSet(lua_State * L);
    static int32_t lGetModifierOwnerRequirementSet(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb8660
    // DWARF: static int32 lGetModifierReferenceCount(lua_State * L);
    static int32_t lGetModifierReferenceCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb86d0
    // DWARF: static int32 lGetModifierSubjectCount(lua_State * L);
    static int32_t lGetModifierSubjectCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb8740
    // DWARF: static int32 lGetModifierSubjects(lua_State * L);
    static int32_t lGetModifierSubjects(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb8840
    // DWARF: static int32 lGetModifierTrackedObjectCount(lua_State * L);
    static int32_t lGetModifierTrackedObjectCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb88b0
    // DWARF: static int32 lGetModifierTrackedObjects(lua_State * L);
    static int32_t lGetModifierTrackedObjects(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb89b0
    // DWARF: static int32 lGetModifierTrackedOjectRequirementSet(lua_State * L);
    static int32_t lGetModifierTrackedOjectRequirementSet(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb8a60
    // DWARF: static int32 lGetModifierText(lua_State * L);
    static int32_t lGetModifierText(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb8bf0
    // DWARF: static int32 lGetModifierTextKey(lua_State * L);
    static int32_t lGetModifierTextKey(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb8d50
    // DWARF: static int32 lGetObjectName(lua_State * L);
    static int32_t lGetObjectName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb8e10
    // DWARF: static int32 lGetObjectReferenceCount(lua_State * L);
    static int32_t lGetObjectReferenceCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb8e80
    // DWARF: static int32 lGetObjectString(lua_State * L);
    static int32_t lGetObjectString(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb8f40
    // DWARF: static int32 lGetObjectType(lua_State * L);
    static int32_t lGetObjectType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb9000
    // DWARF: static int32 lGetObjectsPlayerId(lua_State * L);
    static int32_t lGetObjectsPlayerId(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb9070
    // DWARF: static int32 lGetRequirementCount(lua_State * L);
    static int32_t lGetRequirementCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb90b0
    // DWARF: static int32 lGetRequirements(lua_State * L);
    static int32_t lGetRequirements(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb9170
    // DWARF: static int32 lGetRequirementDefinition(lua_State * L);
    static int32_t lGetRequirementDefinition(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb9480
    // DWARF: static int32 lGetRequirementContext(lua_State * L);
    static int32_t lGetRequirementContext(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb94f0
    // DWARF: static int32 lGetRequirementReferenceCount(lua_State * L);
    static int32_t lGetRequirementReferenceCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb9560
    // DWARF: static int32 lGetRequirementSubject(lua_State * L);
    static int32_t lGetRequirementSubject(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb95d0
    // DWARF: static int32 lGetRequirementState(lua_State * L);
    static int32_t lGetRequirementState(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb9690
    // DWARF: static int32 lGetRequirementInnerRequirements(lua_State * L);
    static int32_t lGetRequirementInnerRequirements(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb9790
    // DWARF: static int32 lGetRequirementInnerRequirementSets(lua_State * L);
    static int32_t lGetRequirementInnerRequirementSets(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb9890
    // DWARF: static int32 lGetRequirementText(lua_State * L);
    static int32_t lGetRequirementText(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb99f0
    // DWARF: static int32 lGetRequirementTextKey(lua_State * L);
    static int32_t lGetRequirementTextKey(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb9b50
    // DWARF: static int32 lGetRequirementSetCount(lua_State * L);
    static int32_t lGetRequirementSetCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb9b90
    // DWARF: static int32 lGetRequirementSets(lua_State * L);
    static int32_t lGetRequirementSets(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb9c50
    // DWARF: static int32 lGetRequirementSetDefinition(lua_State * L);
    static int32_t lGetRequirementSetDefinition(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb9e60
    // DWARF: static int32 lGetRequirementSetContext(lua_State * L);
    static int32_t lGetRequirementSetContext(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb9ed0
    // DWARF: static int32 lGetRequirementSetReferenceCount(lua_State * L);
    static int32_t lGetRequirementSetReferenceCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb9f40
    // DWARF: static int32 lGetRequirementSetSubject(lua_State * L);
    static int32_t lGetRequirementSetSubject(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cb9fb0
    // DWARF: static int32 lGetRequirementSetState(lua_State * L);
    static int32_t lGetRequirementSetState(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2cba070
    // DWARF: static int32 lGetRequirementSetInnerRequirements(lua_State * L);
    static int32_t lGetRequirementSetInnerRequirements(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x2cbcea0
    IGameEffects();
    // XP2 declaration 0x2cbcfb0
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Lua
