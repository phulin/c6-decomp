#include "auto/GameCore/Player/ComponentID.inl"
#include "auto/GameCore/Cache/City/Instance.inl"
#include "GameCore/Cache/Lua/ICity.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/WarTypes.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/PromiseTypes.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "Localization/String.hpp"
#include "GameCore/Cache/Lua/IPlayerDiplomacy.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Player/Diplomacy.hpp"
#include "GameCore/Player/MissionHistoryRecord.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IPlayerDiplomacy.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x279e940
const char * IPlayerDiplomacy::GetTypeName() { return "CacheTeamDiplomacy"; }

// Linux XP2 RVA 0x27a1ca0
void IPlayerDiplomacy::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27a1c30
void IPlayerDiplomacy::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerDiplomacy.cpp",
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

// Linux XP2 RVA 0x27a2e30
int32 IPlayerDiplomacy::lCanDeclareWarOn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::CanDeclareWarOn);
}

// Linux XP2 RVA 0x27a2e40
int32 IPlayerDiplomacy::lCanLiberateCityTo(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::CanLiberateCityTo);
}

// Linux XP2 RVA 0x27a2e50
int32 IPlayerDiplomacy::lCanMakePeaceWith(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::CanMakePeaceWith);
}

// Linux XP2 RVA 0x27a2f70
int32 IPlayerDiplomacy::lComputeResearchAgreementTurns(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::ComputeResearchAgreementTurns);
}

// Linux XP2 RVA 0x27a2e60
int32 IPlayerDiplomacy::lGetAtWarChangeTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetAtWarChangeTurn);
}

// Linux XP2 RVA 0x27a2e80
int32 IPlayerDiplomacy::lGetDeclaredFriendshipTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetDeclaredFriendshipTurn);
}

// Linux XP2 RVA 0x27a2e70
int32 IPlayerDiplomacy::lGetDenounceTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetDenounceTurn);
}

// Linux XP2 RVA 0x27a2ea0
int32 IPlayerDiplomacy::lGetMetTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetMetTurn);
}

// Linux XP2 RVA 0x27a2f40
int32 IPlayerDiplomacy::lGetNextEscapingSpyID(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetNextEscapingSpyID);
}

// Linux XP2 RVA 0x27a2f50
int32 IPlayerDiplomacy::lGetNextPursuedSpyID(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetNextPursuedSpyID);
}

// Linux XP2 RVA 0x27a2eb0
int32 IPlayerDiplomacy::lGetNumPlayersMet(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetNumPlayersMet);
}

// Linux XP2 RVA 0x27a2f80
int32 IPlayerDiplomacy::lGetNumSpiesCaptured(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetNumSpiesCaptured);
}

// Linux XP2 RVA 0x27a2f90
int32 IPlayerDiplomacy::lGetNumSpiesOffMap(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetNumSpiesOffMap);
}

// Linux XP2 RVA 0x27a2f60
int32 IPlayerDiplomacy::lGetResearchAgreementTech(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetResearchAgreementTech);
}

// Linux XP2 RVA 0x27a2fa0
int32 IPlayerDiplomacy::lGetSpyCapacity(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetSpyCapacity);
}

// Linux XP2 RVA 0x27a2ec0
int32 IPlayerDiplomacy::lGetVisibilityOn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::GetVisibilityOn);
}

// Linux XP2 RVA 0x27a2f00
int32 IPlayerDiplomacy::lHasDefensivePact(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::HasDefensivePact);
}

// Linux XP2 RVA 0x27a2ee0
int32 IPlayerDiplomacy::lHasDelegationAt(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::HasDelegationAt);
}

// Linux XP2 RVA 0x27a2ef0
int32 IPlayerDiplomacy::lHasEmbassyAt(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::HasEmbassyAt);
}

// Linux XP2 RVA 0x27a2e90
int32 IPlayerDiplomacy::lHasMet(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::HasMet);
}

// Linux XP2 RVA 0x27a2f30
int32 IPlayerDiplomacy::lHasOpenBordersFrom(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::HasOpenBordersFrom);
}

// Linux XP2 RVA 0x27a2e20
int32 IPlayerDiplomacy::lIsAtWarWith(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::IsAtWarWith);
}

// Linux XP2 RVA 0x27a2e10
int32 IPlayerDiplomacy::lIsAtWarWithHumans(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::IsAtWarWithHumans);
}

// Linux XP2 RVA 0x27a2f20
int32 IPlayerDiplomacy::lIsFightingAnyJointWarWith(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::IsFightingAnyJointWarWith);
}

// Linux XP2 RVA 0x27a2f10
int32 IPlayerDiplomacy::lIsFightingJointWarAgainst(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::IsFightingJointWarAgainst);
}

// Linux XP2 RVA 0x27a2ed0
int32 IPlayerDiplomacy::lIsVisibilitySourceActive(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::IsVisibilitySourceActive);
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
    auto& value = GameCore::Rules::Economic::Get();
    lua_pushinteger(L, value.GetDiplomaticActionCost(numberOrHash));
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
