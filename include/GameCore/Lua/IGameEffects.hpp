#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Lua/StaticVirtualInstance.hpp"

namespace GameCore::Lua {

class IGameEffects : public GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance> {
public:
    static void Register(lua_State * L);
    // Borrow the gameplay instance until unbound or the Lua state closes.
    static void Bind(lua_State* L, GameEffects::Instance* game);
    static GameEffects::Instance * GetInstance(lua_State * L, int idx);
    virtual void RegisterMembers(lua_State * L);
protected:
    static int32_t lGetModifierCount(lua_State * L);
    static int32_t lGetModifiers(lua_State * L);
    static int32_t lGetModifierDefinition(lua_State * L);
    static int32_t lGetModifierActive(lua_State * L);
    static int32_t lGetModifierArgumentString(lua_State * L);
    static int32_t lGetModifierOwner(lua_State * L);
    static int32_t lGetModifierOwnerRequirementSet(lua_State * L);
    static int32_t lGetModifierReferenceCount(lua_State * L);
    static int32_t lGetModifierSubjectCount(lua_State * L);
    static int32_t lGetModifierSubjects(lua_State * L);
    static int32_t lGetModifierTrackedObjectCount(lua_State * L);
    static int32_t lGetModifierTrackedObjects(lua_State * L);
    static int32_t lGetModifierTrackedOjectRequirementSet(lua_State * L);
    // XP2 declaration 0x2cb8a60
    static int32_t lGetModifierText(lua_State * L);
    static int32_t lGetModifierTextKey(lua_State * L);
    // XP2 declaration 0x2cb8d50
    static int32_t lGetObjectName(lua_State * L);
    static int32_t lGetObjectReferenceCount(lua_State * L);
    // XP2 declaration 0x2cb8e80
    static int32_t lGetObjectString(lua_State * L);
    // XP2 declaration 0x2cb8f40
    static int32_t lGetObjectType(lua_State * L);
    static int32_t lGetObjectsPlayerId(lua_State * L);
    static int32_t lGetRequirementCount(lua_State * L);
    static int32_t lGetRequirements(lua_State * L);
    static int32_t lGetRequirementDefinition(lua_State * L);
    static int32_t lGetRequirementContext(lua_State * L);
    static int32_t lGetRequirementReferenceCount(lua_State * L);
    static int32_t lGetRequirementSubject(lua_State * L);
    static int32_t lGetRequirementState(lua_State * L);
    static int32_t lGetRequirementInnerRequirements(lua_State * L);
    static int32_t lGetRequirementInnerRequirementSets(lua_State * L);
    // XP2 declaration 0x2cb9890
    static int32_t lGetRequirementText(lua_State * L);
    static int32_t lGetRequirementTextKey(lua_State * L);
    static int32_t lGetRequirementSetCount(lua_State * L);
    static int32_t lGetRequirementSets(lua_State * L);
    static int32_t lGetRequirementSetDefinition(lua_State * L);
    static int32_t lGetRequirementSetContext(lua_State * L);
    static int32_t lGetRequirementSetReferenceCount(lua_State * L);
    static int32_t lGetRequirementSetSubject(lua_State * L);
    static int32_t lGetRequirementSetState(lua_State * L);
    static int32_t lGetRequirementSetInnerRequirements(lua_State * L);
public:
    IGameEffects();
    // Linux XP2 RVA 0x2cbcfb0
    static const char* GetInstanceName() { return "GameEffects"; }
};

} // namespace GameCore::Lua
