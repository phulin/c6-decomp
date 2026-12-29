#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Reconstruction/inc/GameCore/Cache/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Reconstruction/inc/GameCore/City/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerDiplomacy.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerDiplomacy.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a1c30
void IPlayerDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IPlayerDiplomacy.cpp"),
            38, 51, 0) IPlayerDiplomacy());
    }
}

// Linux XP2 RVA 0x27a1cb0
void IPlayerDiplomacy::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lIsAtWarWithHumans, 0, "lIsAtWarWithHumans", 0);
    lua_setfield(L, t, "IsAtWarWithHumans");
    hks_pushnamedcclosure(L, lIsAtWarWith, 0, "lIsAtWarWith", 0);
    lua_setfield(L, t, "IsAtWarWith");
    hks_pushnamedcclosure(L, lCanDeclareWarOn, 0, "lCanDeclareWarOn", 0);
    lua_setfield(L, t, "CanDeclareWarOn");
    hks_pushnamedcclosure(L, lCanLiberateCityTo, 0, "lCanLiberateCityTo", 0);
    lua_setfield(L, t, "CanLiberateCityTo");
    hks_pushnamedcclosure(L, lCanMakePeaceWith, 0, "lCanMakePeaceWith", 0);
    lua_setfield(L, t, "CanMakePeaceWith");
    hks_pushnamedcclosure(L, lGetAtWarChangeTurn, 0, "lGetAtWarChangeTurn", 0);
    lua_setfield(L, t, "GetAtWarChangeTurn");
    hks_pushnamedcclosure(L, lGetDenounceTurn, 0, "lGetDenounceTurn", 0);
    lua_setfield(L, t, "GetDenounceTurn");
    hks_pushnamedcclosure(L, lGetDeclaredFriendshipTurn, 0, "lGetDeclaredFriendshipTurn", 0);
    lua_setfield(L, t, "GetDeclaredFriendshipTurn");
    hks_pushnamedcclosure(L, lHasMet, 0, "lHasMet", 0);
    lua_setfield(L, t, "HasMet");
    hks_pushnamedcclosure(L, lGetMetTurn, 0, "lGetMetTurn", 0);
    lua_setfield(L, t, "GetMetTurn");
    hks_pushnamedcclosure(L, lGetNumPlayersMet, 0, "lGetNumPlayersMet", 0);
    lua_setfield(L, t, "GetNumPlayersMet");
    hks_pushnamedcclosure(L, lGetPlayersMet, 0, "lGetPlayersMet", 0);
    lua_setfield(L, t, "GetPlayersMet");
    hks_pushnamedcclosure(L, lGetPlayersMetIDs, 0, "lGetPlayersMetIDs", 0);
    lua_setfield(L, t, "GetPlayersMetIDs");
    hks_pushnamedcclosure(L, lGetVisibilityOn, 0, "lGetVisibilityOn", 0);
    lua_setfield(L, t, "GetVisibilityOn");
    hks_pushnamedcclosure(L, lIsVisibilitySourceActive, 0, "lIsVisibilitySourceActive", 0);
    lua_setfield(L, t, "IsVisibilitySourceActive");
    hks_pushnamedcclosure(L, lIsDiplomaticActionValid, 0, "lIsDiplomaticActionValid", 0);
    lua_setfield(L, t, "IsDiplomaticActionValid");
    hks_pushnamedcclosure(L, lHasDelegationAt, 0, "lHasDelegationAt", 0);
    lua_setfield(L, t, "HasDelegationAt");
    hks_pushnamedcclosure(L, lHasEmbassyAt, 0, "lHasEmbassyAt", 0);
    lua_setfield(L, t, "HasEmbassyAt");
    hks_pushnamedcclosure(L, lHasDefensivePact, 0, "lHasDefensivePact", 0);
    lua_setfield(L, t, "HasDefensivePact");
    hks_pushnamedcclosure(L, lIsFightingJointWarAgainst, 0, "lIsFightingJointWarAgainst", 0);
    lua_setfield(L, t, "IsFightingJointWarAgainst");
    hks_pushnamedcclosure(L, lIsFightingAnyJointWarWith, 0, "lIsFightingAnyJointWarWith", 0);
    lua_setfield(L, t, "IsFightingAnyJointWarWith");
    hks_pushnamedcclosure(L, lHasOpenBordersFrom, 0, "lHasOpenBordersFrom", 0);
    lua_setfield(L, t, "HasOpenBordersFrom");
    hks_pushnamedcclosure(L, lGetNextEscapingSpyID, 0, "lGetNextEscapingSpyID", 0);
    lua_setfield(L, t, "GetNextEscapingSpyID");
    hks_pushnamedcclosure(L, lGetNextPursuedSpyID, 0, "lGetNextPursuedSpyID", 0);
    lua_setfield(L, t, "GetNextPursuedSpyID");
    hks_pushnamedcclosure(L, lGetResearchAgreementTech, 0, "lGetResearchAgreementTech", 0);
    lua_setfield(L, t, "GetResearchAgreementTech");
    hks_pushnamedcclosure(L, lComputeResearchAgreementTurns, 0, "lComputeResearchAgreementTurns", 0);
    lua_setfield(L, t, "ComputeResearchAgreementTurns");
    hks_pushnamedcclosure(L, lComputeCityWarmongerPoints, 0, "lComputeCityWarmongerPoints", 0);
    lua_setfield(L, t, "ComputeCityWarmongerPoints");
    hks_pushnamedcclosure(L, lComputeDOWWarmongerPoints, 0, "lComputeDOWWarmongerPoints", 0);
    lua_setfield(L, t, "ComputeDOWWarmongerPoints");
    hks_pushnamedcclosure(L, lGetNumSpiesCaptured, 0, "lGetNumSpiesCaptured", 0);
    lua_setfield(L, t, "GetNumSpiesCaptured");
    hks_pushnamedcclosure(L, lGetNthCapturedSpy, 0, "lGetNthCapturedSpy", 0);
    lua_setfield(L, t, "GetNthCapturedSpy");
    hks_pushnamedcclosure(L, lGetNumSpiesOffMap, 0, "lGetNumSpiesOffMap", 0);
    lua_setfield(L, t, "GetNumSpiesOffMap");
    hks_pushnamedcclosure(L, lGetNthOffMapSpy, 0, "lGetNthOffMapSpy", 0);
    lua_setfield(L, t, "GetNthOffMapSpy");
    hks_pushnamedcclosure(L, lGetSourceTurnsRemaining, 0, "lGetSourceTurnsRemaining", 0);
    lua_setfield(L, t, "GetSourceTurnsRemaining");
    hks_pushnamedcclosure(L, lGetSpyCapacity, 0, "lGetSpyCapacity", 0);
    lua_setfield(L, t, "GetSpyCapacity");
    hks_pushnamedcclosure(L, lGetWarmongerLevel, 0, "lGetWarmongerLevel", 0);
    lua_setfield(L, t, "GetWarmongerLevel");
    hks_pushnamedcclosure(L, lGetDiplomaticActionCost, 0, "lGetDiplomaticActionCost", 0);
    lua_setfield(L, t, "GetDiplomaticActionCost");
    hks_pushnamedcclosure(L, lGetRecentMissions, 0, "lGetRecentMissions", 0);
    lua_setfield(L, t, "GetRecentMissions");
    hks_pushnamedcclosure(L, lGetMission, 0, "lGetMission", 0);
    lua_setfield(L, t, "GetMission");
    hks_pushnamedcclosure(L, lIsPromiseMade, 0, "lIsPromiseMade", 0);
    lua_setfield(L, t, "IsPromiseMade");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a26c0
int32 IPlayerDiplomacy::lComputeDOWWarmongerPoints(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->ComputeDOWWarmongerPoints(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)), static_cast<GameCore::WarTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 3))));
    return 1;
}

// Linux XP2 RVA 0x27a2b80
int32 IPlayerDiplomacy::lGetMission(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    auto* nthSpyMission = instance->GetNthSpyMission(lua_tointeger(L, 3));
    if (nthSpyMission) {
        PushMissionToLua(L, static_cast<GameCore::PlayerTypes>(value), nthSpyMission);
        return 1;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a2c50
void IPlayerDiplomacy::PushMissionToLua(lua_State * L, GameCore::PlayerTypes ePlayer, const GameCore::Player::MissionHistoryRecord * pkRecord) {
    lua_createtable(L, 0, 8);
    lua_pushstring(L, GameCore::Context::Globals::GetPlayer(ePlayer).GetNameManager().GetCitizenNameFromIndex(pkRecord->m_iNameIndex));
    lua_setfield(L, -2, "Name");
    lua_pushinteger(L, static_cast<int>(pkRecord->m_eOperation));
    lua_setfield(L, -2, "Operation");
    auto* city = GameCore::City::CManager::EditCity(GameCore::Player::ComponentID(pkRecord->m_eTargetPlayer, pkRecord->m_uiTargetCityID, static_cast<GameCore::Player::ComponentID::Type>(2)));
    lua_pushstring(L, (city ? city->GetName() : "LOC_GOSSIP_LOST_CITY"));
    lua_setfield(L, -2, "CityName");
    lua_pushinteger(L, pkRecord->m_iCompletionTurn);
    lua_setfield(L, -2, "CompletionTurn");
    lua_pushinteger(L, pkRecord->m_iTargetPlotIndex);
    lua_setfield(L, -2, "PlotIndex");
    lua_pushinteger(L, static_cast<int>(pkRecord->m_eInitialResult));
    lua_setfield(L, -2, "InitialResult");
    lua_pushinteger(L, static_cast<int>(pkRecord->m_eEscapeResult));
    lua_setfield(L, -2, "EscapeResult");
    lua_pushinteger(L, pkRecord->m_iLevelAfterMission);
    lua_setfield(L, -2, "LevelAfter");
    lua_pushinteger(L, pkRecord->m_iLootInfo);
    lua_setfield(L, -2, "LootInfo");
}

// Linux XP2 RVA 0x27a2610
int32 IPlayerDiplomacy::lComputeCityWarmongerPoints(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    auto* instance2 = GameCore::Cache::Lua::ICity::GetInstance(L, 2, false);
    lua_pushinteger(L, instance->ComputeCityWarmongerPoints(instance2->GetComponentID(), static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 3)), lua_toboolean(L, 4)));
    return 1;
}

// Linux XP2 RVA 0x27a2a60
int32 IPlayerDiplomacy::lGetDiplomaticActionCost(lua_State * L) {
    GetInstance(L, 1, true);
    const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 2);
    lua_pushinteger(L, GameCore::Rules::Economic::Get().GetDiplomaticActionCost(numberOrHash));
    return 1;
}

// Linux XP2 RVA 0x27a2720
int32 IPlayerDiplomacy::lGetNthCapturedSpy(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_tointeger(L, 2);
    auto* nthCapturedSpy = instance->GetNthCapturedSpy(lua_tointeger(L, 3));
    if (nthCapturedSpy) {
        lua_createtable(L, 1, 0);
        lua_pushinteger(L, static_cast<int>(nthCapturedSpy->m_eOwningPlayer));
        lua_setfield(L, -2, "OwningPlayer");
        auto& nameManager = GameCore::Context::Globals::GetPlayer(nthCapturedSpy->m_eOwningPlayer).GetNameManager();
        lua_pushstring(L, nameManager.GetCitizenNameFromIndex(nthCapturedSpy->m_iNameIndex));
        lua_setfield(L, -2, "Name");
        lua_pushinteger(L, nthCapturedSpy->m_iLevel);
        lua_setfield(L, -2, "Level");
        lua_pushinteger(L, nthCapturedSpy->m_iNameIndex);
        lua_setfield(L, -2, "NameIndex");
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x27a2830
int32 IPlayerDiplomacy::lGetNthOffMapSpy(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    auto* nthOffMapSpy = instance->GetNthOffMapSpy(lua_tointeger(L, 3));
    lua_createtable(L, 1, 0);
    auto& nameManager = GameCore::Context::Globals::GetPlayer(static_cast<GameCore::PlayerTypes>(value)).GetNameManager();
    lua_pushstring(L, nameManager.GetCitizenNameFromIndex(nthOffMapSpy->m_iNameIndex));
    lua_setfield(L, -2, "Name");
    lua_pushinteger(L, nthOffMapSpy->m_iLevel);
    lua_setfield(L, -2, "Level");
    lua_pushinteger(L, nthOffMapSpy->m_iNameIndex);
    lua_setfield(L, -2, "NameIndex");
    lua_pushinteger(L, nthOffMapSpy->m_iReturnTurn);
    lua_setfield(L, -2, "ReturnTurn");
    lua_pushinteger(L, nthOffMapSpy->m_kReturnLocation.x);
    lua_setfield(L, -2, "XLocation");
    lua_pushinteger(L, nthOffMapSpy->m_kReturnLocation.y);
    lua_setfield(L, -2, "YLocation");
    return 1;
}

// Linux XP2 RVA 0x27a2970
int32 IPlayerDiplomacy::lGetSourceTurnsRemaining(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushinteger(L, instance->GetSourceTurnsRemaining(GameCore::City::CManager::EditCity(GameCore::Cache::Lua::ICity::GetInstance(L, 2, false)->GetComponentID())));
    return 1;
}

// Linux XP2 RVA 0x27a29e0
int32 IPlayerDiplomacy::lGetWarmongerLevel(lua_State * L) {
    GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    auto& value2 = GameCore::Rules::Players::Get();
    lua_pushstring(L, value2.GetWarmongerLevel(value).toUTF8());
    return 1;
}

// Linux XP2 RVA 0x27a2bf0
int32 IPlayerDiplomacy::lIsPromiseMade(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_pushboolean(L, instance->IsPromiseMade(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)), static_cast<GameCore::PromiseTypes>(GameCore::Lua::Utility::GetNumberOrHash(L, 3))));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27a2380
int32 IPlayerDiplomacy::lGetPlayersMet(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_createtable(L, instance->GetNumPlayersMet(), 0);
    auto& wasEverAliveIDs = GameCore::Cache::Player::Manager::GetInstance().GetWasEverAliveIDs();
    auto* begin2 = wasEverAliveIDs.begin();
    auto* end2 = wasEverAliveIDs.end();
    int i2 = 1;
    GameCore::PlayerTypes * it2 = const_cast<GameCore::PlayerTypes *>(begin2);
    while (end2 != it2) {
        const auto met = instance->HasMet(*it2);
        if (met) {
            GameCore::Cache::Lua::IPlayer::PushPlayer(L, *it2);
            lua_rawseti(L, -2, i2);
        }
        i2 = (met ? i2 + 1 : i2);
        ++it2;
    }
    return 1;
}

// Linux XP2 RVA 0x27a2440
int32 IPlayerDiplomacy::lGetPlayersMetIDs(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    lua_createtable(L, instance->GetNumPlayersMet(), 0);
    auto& wasEverAliveIDs = GameCore::Cache::Player::Manager::GetInstance().GetWasEverAliveIDs();
    auto* begin2 = wasEverAliveIDs.begin();
    auto* end2 = wasEverAliveIDs.end();
    int i2 = 1;
    GameCore::PlayerTypes * it2 = const_cast<GameCore::PlayerTypes *>(begin2);
    while (end2 != it2) {
        const auto met = instance->HasMet(*it2);
        if (met) {
            lua_pushinteger(L, static_cast<int>(*it2));
            lua_rawseti(L, -2, i2);
        }
        i2 = (met ? i2 + 1 : i2);
        ++it2;
    }
    return 1;
}

} // namespace GameCore::Cache::Lua

#ifdef _MSC_VER
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
namespace GameCore::Cache::Lua {

int32 IPlayerDiplomacy::lGetRecentMissions(lua_State* L) {
    auto* diplomacy = GetInstance(L, 1, true);
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    int count = lua_tointeger(L, 3);
    const int skip = lua_tointeger(L, 4);
    int remaining = diplomacy->GetCountSpyMissions() - skip;
    if (remaining <= 0) return 0;
    if (count > remaining) count = remaining;
    lua_createtable(L, count, 0);
    for (int i = 1; i <= count; ++i) {
        PushMissionToLua(L, player, diplomacy->GetNthSpyMission(--remaining));
        lua_rawseti(L, -2, i);
    }
    return 1;
}

int32 IPlayerDiplomacy::lIsDiplomaticActionValid(lua_State* L) {
    auto* diplomacy = GetInstance(L, 1, true);
    const int args = lua_gettop(L);
    const auto action = static_cast<GameCore::AI::DiplomaticActions>(GameCore::Lua::Utility::GetNumberOrHash(L, 2));
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 3));
    const bool details = args >= 4 && lua_isboolean(L, 4) && lua_toboolean(L, 4);
    ::Data::TypedVariantMap results(&GameCore::Diplomacy::Action::Instance::GetVariantManager());
    lua_pushboolean(L, diplomacy->IsDiplomaticActionValid(action, player, details ? &results : nullptr));
    if (details) GameCore::Context::Globals::GetScriptSystem()->PushDataVariantMapOrNil(L, results, true);
    return details ? 2 : 1;
}

} // namespace GameCore::Cache::Lua
#endif
