#include "GameCore/Lua/IGameEffects.hpp"
#include "Platform/Memory.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "lua_State.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cb7bb0
void IGameEffects::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetModifierCount, "GetModifierCount");
    RegisterMethod(L, lGetModifiers, "GetModifiers");
    RegisterMethod(L, lGetModifierDefinition, "GetModifierDefinition");
    RegisterMethod(L, lGetModifierActive, "GetModifierActive");
    RegisterMethod(L, lGetModifierArgumentString, "GetModifierArgumentString");
    RegisterMethod(L, lGetModifierOwner, "GetModifierOwner");
    RegisterMethod(L, lGetModifierOwnerRequirementSet, "GetModifierOwnerRequirementSet");
    RegisterMethod(L, lGetModifierReferenceCount, "GetModifierReferenceCount");
    RegisterMethod(L, lGetModifierSubjectCount, "GetModifierSubjectCount");
    RegisterMethod(L, lGetModifierSubjects, "GetModifierSubjects");
    RegisterMethod(L, lGetModifierTrackedObjectCount, "GetModifierTrackedObjectCount");
    RegisterMethod(L, lGetModifierTrackedObjects, "GetModifierTrackedObjects");
    RegisterMethod(L, lGetModifierTrackedOjectRequirementSet, "GetModifierTrackedOjectRequirementSet");
    RegisterMethod(L, lGetModifierText, "GetModifierText");
    RegisterMethod(L, lGetModifierTextKey, "GetModifierTextKey");
    RegisterMethod(L, lGetObjectName, "GetObjectName");
    RegisterMethod(L, lGetObjectReferenceCount, "GetObjectReferenceCount");
    RegisterMethod(L, lGetObjectString, "GetObjectString");
    RegisterMethod(L, lGetObjectType, "GetObjectType");
    RegisterMethod(L, lGetObjectsPlayerId, "GetObjectsPlayerId");
    RegisterMethod(L, lGetRequirementCount, "GetRequirementCount");
    RegisterMethod(L, lGetRequirements, "GetRequirements");
    RegisterMethod(L, lGetRequirementDefinition, "GetRequirementDefinition");
    RegisterMethod(L, lGetRequirementContext, "GetRequirementContext");
    RegisterMethod(L, lGetRequirementReferenceCount, "GetRequirementReferenceCount");
    RegisterMethod(L, lGetRequirementSubject, "GetRequirementSubject");
    RegisterMethod(L, lGetRequirementState, "GetRequirementState");
    RegisterMethod(L, lGetRequirementInnerRequirements, "GetRequirementInnerRequirements");
    RegisterMethod(L, lGetRequirementInnerRequirementSets, "GetRequirementInnerRequirementSets");
    RegisterMethod(L, lGetRequirementText, "GetRequirementText");
    RegisterMethod(L, lGetRequirementTextKey, "GetRequirementTextKey");
    RegisterMethod(L, lGetRequirementSetCount, "GetRequirementSetCount");
    RegisterMethod(L, lGetRequirementSets, "GetRequirementSets");
    RegisterMethod(L, lGetRequirementSetDefinition, "GetRequirementSetDefinition");
    RegisterMethod(L, lGetRequirementSetContext, "GetRequirementSetContext");
    RegisterMethod(L, lGetRequirementSetReferenceCount, "GetRequirementSetReferenceCount");
    RegisterMethod(L, lGetRequirementSetSubject, "GetRequirementSetSubject");
    RegisterMethod(L, lGetRequirementSetState, "GetRequirementSetState");
    RegisterMethod(L, lGetRequirementSetInnerRequirements, "GetRequirementSetInnerRequirements");
}

// Linux XP2 RVA 0x2cbcfb0
const char * IGameEffects::GetInstanceName() { return "GameEffects"; }

// Linux XP2 RVA 0x2cb7b30
void IGameEffects::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameEffects.cpp",
            45, 51, 0) IGameEffects());
    }
    RegisterMethods(L);
}

// Linux XP2 RVA 0x2cb7ba0
GameEffects::Instance* IGameEffects::GetInstance(lua_State* L, int) {
    return Context::Globals::GetGame()->GetGameEffects();
}

} // namespace GameCore::Lua
