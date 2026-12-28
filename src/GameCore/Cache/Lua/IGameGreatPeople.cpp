#include "GameCore/Cache/Game/GreatPeople.hpp"
#include "GameCore/Cache/Game/Functions.hpp"
#include "GameCore/GreatPersonIndividualTypes.hpp"
#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Cache/Lua/IGameGreatPeople.hpp"
#include "Platform/Memory.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IGameGreatPeople.cpp.h"

namespace GameCore::Cache::Lua {





// Linux XP2 RVA 0x278efd0
void IGameGreatPeople::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameGreatPeople.cpp",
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

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {













} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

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

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278f2b0
int32 IGameGreatPeople::lCountPeopleReceivedByPlayer(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->CountPeopleReceivedByPlayer(static_cast<GameCore::GreatPersonClassTypes>(lua_tointeger(L, 2)), static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 3))));
    return 1;
}

} // namespace GameCore::Cache::Lua
