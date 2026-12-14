#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticVirtualInstance.hpp"

namespace GameCore::Lua {

class IGameEffects : public GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance> {
public:
    // XP2 declaration 0x2cb7b30
    static void Register(lua_State * L);
    // XP2 declaration 0x2cb7ba0
    static GameEffects::Instance * GetInstance(lua_State * L, int idx);
    // XP2 declaration 0x2cb7bb0
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cb7f10
    static int32_t lGetModifierCount(lua_State * L);
    // XP2 declaration 0x2cb7f50
    static int32_t lGetModifiers(lua_State * L);
    // XP2 declaration 0x2cb8010
    static int32_t lGetModifierDefinition(lua_State * L);
    // XP2 declaration 0x2cb8420
    static int32_t lGetModifierActive(lua_State * L);
    // XP2 declaration 0x2cb8480
    static int32_t lGetModifierArgumentString(lua_State * L);
    // XP2 declaration 0x2cb8580
    static int32_t lGetModifierOwner(lua_State * L);
    // XP2 declaration 0x2cb85f0
    static int32_t lGetModifierOwnerRequirementSet(lua_State * L);
    // XP2 declaration 0x2cb8660
    static int32_t lGetModifierReferenceCount(lua_State * L);
    // XP2 declaration 0x2cb86d0
    static int32_t lGetModifierSubjectCount(lua_State * L);
    // XP2 declaration 0x2cb8740
    static int32_t lGetModifierSubjects(lua_State * L);
    // XP2 declaration 0x2cb8840
    static int32_t lGetModifierTrackedObjectCount(lua_State * L);
    // XP2 declaration 0x2cb88b0
    static int32_t lGetModifierTrackedObjects(lua_State * L);
    // XP2 declaration 0x2cb89b0
    static int32_t lGetModifierTrackedOjectRequirementSet(lua_State * L);
    // XP2 declaration 0x2cb8a60
    static int32_t lGetModifierText(lua_State * L);
    // XP2 declaration 0x2cb8bf0
    static int32_t lGetModifierTextKey(lua_State * L);
    // XP2 declaration 0x2cb8d50
    static int32_t lGetObjectName(lua_State * L);
    // XP2 declaration 0x2cb8e10
    static int32_t lGetObjectReferenceCount(lua_State * L);
    // XP2 declaration 0x2cb8e80
    static int32_t lGetObjectString(lua_State * L);
    // XP2 declaration 0x2cb8f40
    static int32_t lGetObjectType(lua_State * L);
    // XP2 declaration 0x2cb9000
    static int32_t lGetObjectsPlayerId(lua_State * L);
    // XP2 declaration 0x2cb9070
    static int32_t lGetRequirementCount(lua_State * L);
    // XP2 declaration 0x2cb90b0
    static int32_t lGetRequirements(lua_State * L);
    // XP2 declaration 0x2cb9170
    static int32_t lGetRequirementDefinition(lua_State * L);
    // XP2 declaration 0x2cb9480
    static int32_t lGetRequirementContext(lua_State * L);
    // XP2 declaration 0x2cb94f0
    static int32_t lGetRequirementReferenceCount(lua_State * L);
    // XP2 declaration 0x2cb9560
    static int32_t lGetRequirementSubject(lua_State * L);
    // XP2 declaration 0x2cb95d0
    static int32_t lGetRequirementState(lua_State * L);
    // XP2 declaration 0x2cb9690
    static int32_t lGetRequirementInnerRequirements(lua_State * L);
    // XP2 declaration 0x2cb9790
    static int32_t lGetRequirementInnerRequirementSets(lua_State * L);
    // XP2 declaration 0x2cb9890
    static int32_t lGetRequirementText(lua_State * L);
    // XP2 declaration 0x2cb99f0
    static int32_t lGetRequirementTextKey(lua_State * L);
    // XP2 declaration 0x2cb9b50
    static int32_t lGetRequirementSetCount(lua_State * L);
    // XP2 declaration 0x2cb9b90
    static int32_t lGetRequirementSets(lua_State * L);
    // XP2 declaration 0x2cb9c50
    static int32_t lGetRequirementSetDefinition(lua_State * L);
    // XP2 declaration 0x2cb9e60
    static int32_t lGetRequirementSetContext(lua_State * L);
    // XP2 declaration 0x2cb9ed0
    static int32_t lGetRequirementSetReferenceCount(lua_State * L);
    // XP2 declaration 0x2cb9f40
    static int32_t lGetRequirementSetSubject(lua_State * L);
    // XP2 declaration 0x2cb9fb0
    static int32_t lGetRequirementSetState(lua_State * L);
    // XP2 declaration 0x2cba070
    static int32_t lGetRequirementSetInnerRequirements(lua_State * L);
public:
    // XP2 declaration 0x2cbcea0
    IGameEffects();
    // Linux XP2 RVA 0x2cbcfb0
    static const char* GetInstanceName() { return "GameEffects"; }
};

} // namespace GameCore::Lua
