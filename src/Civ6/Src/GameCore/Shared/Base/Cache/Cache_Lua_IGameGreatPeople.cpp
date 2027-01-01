#include <EASTL/vector.h>
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameGreatPeople.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278efd0
void IGameGreatPeople::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_IGameGreatPeople.cpp)", "Shared/Base/Cache/Cache_Lua_IGameGreatPeople.cpp"),
            25, 51, 0) IGameGreatPeople());
    }
}

// Linux XP2 RVA 0x278f050
void IGameGreatPeople::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetRecruitCost, 0, "lGetRecruitCost", 0);
    lua_setfield(L, t, "GetRecruitCost");
    hks_pushnamedcclosure(L, lCanRecruitPerson, 0, "lCanRecruitPerson", 0);
    lua_setfield(L, t, "CanRecruitPerson");
    hks_pushnamedcclosure(L, lGetRejectCost, 0, "lGetRejectCost", 0);
    lua_setfield(L, t, "GetRejectCost");
    hks_pushnamedcclosure(L, lCanRejectPerson, 0, "lCanRejectPerson", 0);
    lua_setfield(L, t, "CanRejectPerson");
    hks_pushnamedcclosure(L, lGetPatronizeCost, 0, "lGetPatronizeCost", 0);
    lua_setfield(L, t, "GetPatronizeCost");
    hks_pushnamedcclosure(L, lCanPatronizePerson, 0, "lCanPatronizePerson", 0);
    lua_setfield(L, t, "CanPatronizePerson");
    hks_pushnamedcclosure(L, lGetEarnConditionsText, 0, "lGetEarnConditionsText", 0);
    lua_setfield(L, t, "GetEarnConditionsText");
    hks_pushnamedcclosure(L, lCountPeopleReceivedByPlayer, 0, "lCountPeopleReceivedByPlayer", 0);
    lua_setfield(L, t, "CountPeopleReceivedByPlayer");
    hks_pushnamedcclosure(L, lGetTimeline, 0, "lGetTimeline", 0);
    lua_setfield(L, t, "GetTimeline");
    hks_pushnamedcclosure(L, lGetPastTimeline, 0, "lGetPastTimeline", 0);
    lua_setfield(L, t, "GetPastTimeline");
}

// Linux XP2 RVA 0x278f380
int32 IGameGreatPeople::lGetPastTimeline(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator> vector;
    instance->GetPastTimeline(vector);
    lTimelineHelper(L, vector);
    return 1;
}

// Linux XP2 RVA 0x278f310
int32 IGameGreatPeople::lGetTimeline(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    eastl::vector<GameCore::GameGreatPeople::Reflection::TimelineEntry1, eastl::allocator> vector;
    instance->GetTimeline(vector);
    lTimelineHelper(L, vector);
    return 1;
}

// Linux XP2 RVA 0x278f2b0
int32 IGameGreatPeople::lCountPeopleReceivedByPlayer(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
#ifdef _MSC_VER
    const auto personClass = static_cast<GameCore::GreatPersonClassTypes>(lua_tointeger(L, 2));
    lua_pushinteger(L, instance->CountPeopleReceivedByPlayer(personClass, static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 3))));
#else
    lua_pushinteger(L, instance->CountPeopleReceivedByPlayer(static_cast<GameCore::GreatPersonClassTypes>(lua_tointeger(L, 2)), static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 3))));
#endif
    return 1;
}

// Linux XP2 RVA 0x278f220
int32 IGameGreatPeople::lGetEarnConditionsText(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto player = static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2));
    const auto individual = static_cast<GameCore::GreatPersonIndividualTypes>(lua_tointeger(L, 3));
    lua_pushstring(L, instance->GetEarnConditionsText(player, individual).c_str());
    return 1;
}

} // namespace GameCore::Cache::Lua

#include "Civ6/Src/GameCore/Interfaces/GameCore_GameGreatPeople_Reflection.h"
namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278f3f0
int32 IGameGreatPeople::lTimelineHelper(lua_State* L, const Game::GreatPeople::TimelineVector& timeline) {
    lua_createtable(L, timeline.size(), 0);
    int index = 1;
    for (const auto& item : timeline) {
        lua_createtable(L, 0, 11);
        auto number = [L](const char* key, int value, bool missing) {
            if (missing) lua_pushnil(L);
            else lua_pushinteger(L, value);
            lua_setfield(L, -2, key);
        };
        auto text = [&](const char* key, const ::String::Basic& value) {
            if (static_cast<int>(item.m_eIndividual) == -1) lua_pushnil(L);
            else lua_pushstring(L, value.c_str());
            lua_setfield(L, -2, key);
        };
        number("Individual", static_cast<int>(item.m_eIndividual), static_cast<int>(item.m_eIndividual) == -1);
        number("Class", static_cast<int>(item.m_eClass), static_cast<int>(item.m_eClass) == -1);
        number("Era", static_cast<int>(item.m_eEra), static_cast<int>(item.m_eEra) == -1);
        number("Cost", item.m_iCost, item.m_iCost < 0);
        number("Claimant", static_cast<int>(item.m_eClaimant), static_cast<int>(item.m_eClaimant) == -1);
        number("TurnGranted", item.m_iTurnGranted, item.m_iTurnGranted < 0);
        text("ActionNameText", item.m_sActionNameText);
        text("ActionUsageText", item.m_sActionUsageText);
        text("ActionEffectText", item.m_sActionEffectText);
        text("PassiveNameText", item.m_sPassiveNameText);
        text("PassiveEffectText", item.m_sPassiveEffectText);
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278f040
void IGameGreatPeople::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
