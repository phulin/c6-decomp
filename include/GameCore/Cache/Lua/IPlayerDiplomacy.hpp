#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IPlayerDiplomacy : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy> {
public:
    // Linux XP2 RVA 0x279e940
    static const char* GetTypeName() { return "CacheTeamDiplomacy"; }
    // XP2 declaration 0x27a1c30
    static void Register(lua_State * L);
    // Linux XP2 RVA 0x27a1ca0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
    // XP2 declaration 0x27a1cb0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x27a2380
    static int32_t lGetPlayersMet(lua_State * L);
    // XP2 declaration 0x27a2440
    static int32_t lGetPlayersMetIDs(lua_State * L);
    // XP2 declaration 0x27a2500
    static int32_t lIsDiplomaticActionValid(lua_State * L);
    // XP2 declaration 0x27a2610
    static int32_t lComputeCityWarmongerPoints(lua_State * L);
    // XP2 declaration 0x27a26c0
    static int32_t lComputeDOWWarmongerPoints(lua_State * L);
    // XP2 declaration 0x27a2720
    static int32_t lGetNthCapturedSpy(lua_State * L);
    // XP2 declaration 0x27a2830
    static int32_t lGetNthOffMapSpy(lua_State * L);
    // XP2 declaration 0x27a2970
    static int32_t lGetSourceTurnsRemaining(lua_State * L);
    // XP2 declaration 0x27a29e0
    static int32_t lGetWarmongerLevel(lua_State * L);
    // XP2 declaration 0x27a2a60
    static int32_t lGetDiplomaticActionCost(lua_State * L);
    // XP2 declaration 0x27a2ab0
    static int32_t lGetRecentMissions(lua_State * L);
    // XP2 declaration 0x27a2b80
    static int32_t lGetMission(lua_State * L);
    // XP2 declaration 0x27a2bf0
    static int32_t lIsPromiseMade(lua_State * L);
    // XP2 declaration 0x27a2c50
    static void PushMissionToLua(lua_State * L, GameCore::PlayerTypes ePlayer, const GameCore::Player::MissionHistoryRecord * pkRecord);
public:
    // XP2 declaration 0x27a2df0
    IPlayerDiplomacy();
protected:
    // XP2 declaration 0x27a2e10
    static int32_t lIsAtWarWithHumans(lua_State * L);
    // XP2 declaration 0x27a2e20
    static int32_t lIsAtWarWith(lua_State * L);
    // XP2 declaration 0x27a2e30
    static int32_t lCanDeclareWarOn(lua_State * L);
    // XP2 declaration 0x27a2e40
    static int32_t lCanLiberateCityTo(lua_State * L);
    // XP2 declaration 0x27a2e50
    static int32_t lCanMakePeaceWith(lua_State * L);
    // XP2 declaration 0x27a2e60
    static int32_t lGetAtWarChangeTurn(lua_State * L);
    // XP2 declaration 0x27a2e70
    static int32_t lGetDenounceTurn(lua_State * L);
    // XP2 declaration 0x27a2e80
    static int32_t lGetDeclaredFriendshipTurn(lua_State * L);
    // XP2 declaration 0x27a2e90
    static int32_t lHasMet(lua_State * L);
    // XP2 declaration 0x27a2ea0
    static int32_t lGetMetTurn(lua_State * L);
    // XP2 declaration 0x27a2eb0
    static int32_t lGetNumPlayersMet(lua_State * L);
    // XP2 declaration 0x27a2ec0
    static int32_t lGetVisibilityOn(lua_State * L);
    // XP2 declaration 0x27a2ed0
    static int32_t lIsVisibilitySourceActive(lua_State * L);
    // XP2 declaration 0x27a2ee0
    static int32_t lHasDelegationAt(lua_State * L);
    // XP2 declaration 0x27a2ef0
    static int32_t lHasEmbassyAt(lua_State * L);
    // XP2 declaration 0x27a2f00
    static int32_t lHasDefensivePact(lua_State * L);
    // XP2 declaration 0x27a2f10
    static int32_t lIsFightingJointWarAgainst(lua_State * L);
    // XP2 declaration 0x27a2f20
    static int32_t lIsFightingAnyJointWarWith(lua_State * L);
    // XP2 declaration 0x27a2f30
    static int32_t lHasOpenBordersFrom(lua_State * L);
    // XP2 declaration 0x27a2f40
    static int32_t lGetNextEscapingSpyID(lua_State * L);
    // XP2 declaration 0x27a2f50
    static int32_t lGetNextPursuedSpyID(lua_State * L);
    // XP2 declaration 0x27a2f60
    static int32_t lGetResearchAgreementTech(lua_State * L);
    // XP2 declaration 0x27a2f70
    static int32_t lComputeResearchAgreementTurns(lua_State * L);
    // XP2 declaration 0x27a2f80
    static int32_t lGetNumSpiesCaptured(lua_State * L);
    // XP2 declaration 0x27a2f90
    static int32_t lGetNumSpiesOffMap(lua_State * L);
    // XP2 declaration 0x27a2fa0
    static int32_t lGetSpyCapacity(lua_State * L);
};

} // namespace GameCore::Cache::Lua
