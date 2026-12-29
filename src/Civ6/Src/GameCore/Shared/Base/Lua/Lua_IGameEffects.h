#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { class Instance; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua {

class IGameEffects : public GameCore::Lua::StaticVirtualInstance<GameCore::Lua::IGameEffects, GameEffects::Instance> {
public:
    // XP2 declaration 0x2cb7b30
    static void Register(lua_State * L);
    // XP2 declaration 0x2cbcfb0
    static const char * GetInstanceName();
    // XP2 declaration 0x2cb7ba0
    static GameEffects::Instance * GetInstance(lua_State * L, int idx);
    // XP2 declaration 0x2cb7bb0
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2cb7f10
    static int32 lGetModifierCount(lua_State * L);
    // XP2 declaration 0x2cb7f50
    static int32 lGetModifiers(lua_State * L);
    // XP2 declaration 0x2cb8010
    static int32 lGetModifierDefinition(lua_State * L);
    // XP2 declaration 0x2cb8420
    static int32 lGetModifierActive(lua_State * L);
    // XP2 declaration 0x2cb8480
    static int32 lGetModifierArgumentString(lua_State * L);
    // XP2 declaration 0x2cb8580
    static int32 lGetModifierOwner(lua_State * L);
    // XP2 declaration 0x2cb85f0
    static int32 lGetModifierOwnerRequirementSet(lua_State * L);
    // XP2 declaration 0x2cb8660
    static int32 lGetModifierReferenceCount(lua_State * L);
    // XP2 declaration 0x2cb86d0
    static int32 lGetModifierSubjectCount(lua_State * L);
    // XP2 declaration 0x2cb8740
    static int32 lGetModifierSubjects(lua_State * L);
    // XP2 declaration 0x2cb8840
    static int32 lGetModifierTrackedObjectCount(lua_State * L);
    // XP2 declaration 0x2cb88b0
    static int32 lGetModifierTrackedObjects(lua_State * L);
    // XP2 declaration 0x2cb89b0
    static int32 lGetModifierTrackedOjectRequirementSet(lua_State * L);
    // XP2 declaration 0x2cb8a60
    static int32 lGetModifierText(lua_State * L);
    // XP2 declaration 0x2cb8bf0
    static int32 lGetModifierTextKey(lua_State * L);
    // XP2 declaration 0x2cb8d50
    static int32 lGetObjectName(lua_State * L);
    // XP2 declaration 0x2cb8e10
    static int32 lGetObjectReferenceCount(lua_State * L);
    // XP2 declaration 0x2cb8e80
    static int32 lGetObjectString(lua_State * L);
    // XP2 declaration 0x2cb8f40
    static int32 lGetObjectType(lua_State * L);
    // XP2 declaration 0x2cb9000
    static int32 lGetObjectsPlayerId(lua_State * L);
    // XP2 declaration 0x2cb9070
    static int32 lGetRequirementCount(lua_State * L);
    // XP2 declaration 0x2cb90b0
    static int32 lGetRequirements(lua_State * L);
    // XP2 declaration 0x2cb9170
    static int32 lGetRequirementDefinition(lua_State * L);
    // XP2 declaration 0x2cb9480
    static int32 lGetRequirementContext(lua_State * L);
    // XP2 declaration 0x2cb94f0
    static int32 lGetRequirementReferenceCount(lua_State * L);
    // XP2 declaration 0x2cb9560
    static int32 lGetRequirementSubject(lua_State * L);
    // XP2 declaration 0x2cb95d0
    static int32 lGetRequirementState(lua_State * L);
    // XP2 declaration 0x2cb9690
    static int32 lGetRequirementInnerRequirements(lua_State * L);
    // XP2 declaration 0x2cb9790
    static int32 lGetRequirementInnerRequirementSets(lua_State * L);
    // XP2 declaration 0x2cb9890
    static int32 lGetRequirementText(lua_State * L);
    // XP2 declaration 0x2cb99f0
    static int32 lGetRequirementTextKey(lua_State * L);
    // XP2 declaration 0x2cb9b50
    static int32 lGetRequirementSetCount(lua_State * L);
    // XP2 declaration 0x2cb9b90
    static int32 lGetRequirementSets(lua_State * L);
    // XP2 declaration 0x2cb9c50
    static int32 lGetRequirementSetDefinition(lua_State * L);
    // XP2 declaration 0x2cb9e60
    static int32 lGetRequirementSetContext(lua_State * L);
    // XP2 declaration 0x2cb9ed0
    static int32 lGetRequirementSetReferenceCount(lua_State * L);
    // XP2 declaration 0x2cb9f40
    static int32 lGetRequirementSetSubject(lua_State * L);
    // XP2 declaration 0x2cb9fb0
    static int32 lGetRequirementSetState(lua_State * L);
    // XP2 declaration 0x2cba070
    static int32 lGetRequirementSetInnerRequirements(lua_State * L);
};

} // namespace GameCore::Lua

namespace GameCore::Lua {
inline const char * IGameEffects::GetInstanceName() { return "GameEffects"; }
}
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
namespace GameCore::Lua {
inline GameEffects::Instance* IGameEffects::GetInstance(lua_State* L, int) {
    return Context::Globals::GetGame()->GetGameEffects();
}
}
