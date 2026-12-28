#include "GameCore/Game/Functions.hpp"
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/GreatPersonIndividualTypes.hpp"
#include "GameCore/Lua/IGameGreatPeople.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Lua/IGameGreatPeople.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbd770
int32 IGameGreatPeople::lGrantPerson(lua_State * L) {
    Game::GreatPeople * pkInstance = GetInstance(L, 1);
    const Definition::GreatPersonIndividual * const pIndividualInfo =
        Definitions::GetGreatPersonIndividualDefinitions().Find(Utility::GetNumberOrHash(L, 2));
    const GreatPersonIndividualTypes eIndividual =
        static_cast<GreatPersonIndividualTypes>(pIndividualInfo->GetCollectionIndex());
    const Definition::GreatPersonClass * const pClassInfo =
        Definitions::GetGreatPersonClassDefinitions().Find(Utility::GetNumberOrHash(L, 3));
    const GreatPersonClassTypes eClass =
        static_cast<GreatPersonClassTypes>(pClassInfo->GetCollectionIndex());
    const Definition::Era * const pEraInfo =
        Definitions::GetEraDefinitions().Find(Utility::GetNumberOrHash(L, 4));
    const EraTypes eEra = static_cast<EraTypes>(pEraInfo->GetCollectionIndex());
    const int iCost = static_cast<int>(lua_tointeger(L, 5));
    Game::GreatPeople::TimelineEntry kTimeline(eIndividual, eClass, eEra, iCost);
    const bool bLocation = lua_toboolean(L, 7);
    (void)bLocation;
    pkInstance->GrantPerson(kTimeline, static_cast<PlayerTypes>(lua_tointeger(L, 6)), {});
    return 0;
}





// Linux XP2 RVA 0x2cbd350
void IGameGreatPeople::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lIsClassAvailable, 0, "lIsClassAvailable", 0);
    lua_setfield(L, t, "IsClassAvailable");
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
    hks_pushnamedcclosure(L, lGetTimeline, 0, "lGetTimeline", 0);
    lua_setfield(L, t, "GetTimeline");
    hks_pushnamedcclosure(L, lRecruitPerson, 0, "lRecruitPerson", 0);
    lua_setfield(L, t, "RecruitPerson");
    hks_pushnamedcclosure(L, lCreatePerson, 0, "lCreatePerson", 0);
    lua_setfield(L, t, "CreatePerson");
    hks_pushnamedcclosure(L, lGrantPerson, 0, "lGrantPerson", 0);
    lua_setfield(L, t, "GrantPerson");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {













} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbd690
int32 IGameGreatPeople::lRecruitPerson(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    instance->RecruitPerson(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)), static_cast<GameCore::GreatPersonIndividualTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 3)));
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbd6e0
int32 IGameGreatPeople::lCreatePerson(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 3);
    GameCore::PlotCoord plotCoord;
    if (GameCore::Lua::Utility::GetPlotLocation(L, &plotCoord, 4, 0, nullptr)) {
        instance->CreatePerson(static_cast<GameCore::PlayerTypes>(value), static_cast<GameCore::GreatPersonIndividualTypes>(numberOrHash), plotCoord);
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbd540
int32 IGameGreatPeople::lGetTimeline(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_createtable(L, instance->m_vPresentTimeline.get().size(), 0);
    auto* begin2 = instance->m_vPresentTimeline.get().begin();
    auto* end2 = instance->m_vPresentTimeline.get().end();
    int i2 = 1;
    GameCore::Game::GreatPeople::TimelineEntry * it2 = const_cast<GameCore::Game::GreatPeople::TimelineEntry *>(begin2);
    while (it2 != end2) {
        lua_createtable(L, 0, 5);
        lua_pushinteger(L, static_cast<int>(it2->m_eIndividual));
        lua_setfield(L, -2, "Individual");
        lua_pushinteger(L, static_cast<int>(it2->m_eClass));
        lua_setfield(L, -2, "Class");
        lua_pushinteger(L, static_cast<int>(it2->m_eEra));
        lua_setfield(L, -2, "Era");
        lua_pushinteger(L, it2->m_iCost);
        lua_setfield(L, -2, "Cost");
        lua_pushinteger(L, static_cast<int>(it2->m_eClaimant));
        lua_setfield(L, -2, "Claimant");
        lua_rawseti(L, -2, i2);
        ++i2;
        ++it2;
    }
    return 1;
}

} // namespace GameCore::Lua
