#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IPlayerDiplomacy : public GameCore::Lua::ScopedVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy">> {
public:
    // XP2 declaration 0x279e940
    static const char * GetTypeName();
    // XP2 declaration 0x27a1c30
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a1ca0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a1cb0
    // DWARF: virtual void PushMethods(lua_State * L, int t);
    virtual void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x27a2380
    // DWARF: static int32 lGetPlayersMet(lua_State * L);
    static int32_t lGetPlayersMet(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2440
    // DWARF: static int32 lGetPlayersMetIDs(lua_State * L);
    static int32_t lGetPlayersMetIDs(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2500
    // DWARF: static int32 lIsDiplomaticActionValid(lua_State * L);
    static int32_t lIsDiplomaticActionValid(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2610
    // DWARF: static int32 lComputeCityWarmongerPoints(lua_State * L);
    static int32_t lComputeCityWarmongerPoints(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a26c0
    // DWARF: static int32 lComputeDOWWarmongerPoints(lua_State * L);
    static int32_t lComputeDOWWarmongerPoints(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2720
    // DWARF: static int32 lGetNthCapturedSpy(lua_State * L);
    static int32_t lGetNthCapturedSpy(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2830
    // DWARF: static int32 lGetNthOffMapSpy(lua_State * L);
    static int32_t lGetNthOffMapSpy(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2970
    // DWARF: static int32 lGetSourceTurnsRemaining(lua_State * L);
    static int32_t lGetSourceTurnsRemaining(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a29e0
    // DWARF: static int32 lGetWarmongerLevel(lua_State * L);
    static int32_t lGetWarmongerLevel(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2a60
    // DWARF: static int32 lGetDiplomaticActionCost(lua_State * L);
    static int32_t lGetDiplomaticActionCost(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2ab0
    // DWARF: static int32 lGetRecentMissions(lua_State * L);
    static int32_t lGetRecentMissions(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2b80
    // DWARF: static int32 lGetMission(lua_State * L);
    static int32_t lGetMission(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2bf0
    // DWARF: static int32 lIsPromiseMade(lua_State * L);
    static int32_t lIsPromiseMade(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2c50
    // DWARF: static void PushMissionToLua(lua_State * L, GameCore::PlayerTypes ePlayer, const GameCore::Player::MissionHistoryRecord * pkRecord);
    static void PushMissionToLua(xp2::Type<"lua_State"> * L, GameCore::PlayerTypes ePlayer, const GameCore::Player::MissionHistoryRecord * pkRecord);
public:
    // XP2 declaration 0x27a2df0
    IPlayerDiplomacy();
protected:
    // XP2 declaration 0x27a2e10
    // DWARF: static int32 lIsAtWarWithHumans(lua_State * L);
    static int32_t lIsAtWarWithHumans(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2e20
    // DWARF: static int32 lIsAtWarWith(lua_State * L);
    static int32_t lIsAtWarWith(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2e30
    // DWARF: static int32 lCanDeclareWarOn(lua_State * L);
    static int32_t lCanDeclareWarOn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2e40
    // DWARF: static int32 lCanLiberateCityTo(lua_State * L);
    static int32_t lCanLiberateCityTo(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2e50
    // DWARF: static int32 lCanMakePeaceWith(lua_State * L);
    static int32_t lCanMakePeaceWith(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2e60
    // DWARF: static int32 lGetAtWarChangeTurn(lua_State * L);
    static int32_t lGetAtWarChangeTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2e70
    // DWARF: static int32 lGetDenounceTurn(lua_State * L);
    static int32_t lGetDenounceTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2e80
    // DWARF: static int32 lGetDeclaredFriendshipTurn(lua_State * L);
    static int32_t lGetDeclaredFriendshipTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2e90
    // DWARF: static int32 lHasMet(lua_State * L);
    static int32_t lHasMet(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2ea0
    // DWARF: static int32 lGetMetTurn(lua_State * L);
    static int32_t lGetMetTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2eb0
    // DWARF: static int32 lGetNumPlayersMet(lua_State * L);
    static int32_t lGetNumPlayersMet(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2ec0
    // DWARF: static int32 lGetVisibilityOn(lua_State * L);
    static int32_t lGetVisibilityOn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2ed0
    // DWARF: static int32 lIsVisibilitySourceActive(lua_State * L);
    static int32_t lIsVisibilitySourceActive(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2ee0
    // DWARF: static int32 lHasDelegationAt(lua_State * L);
    static int32_t lHasDelegationAt(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2ef0
    // DWARF: static int32 lHasEmbassyAt(lua_State * L);
    static int32_t lHasEmbassyAt(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2f00
    // DWARF: static int32 lHasDefensivePact(lua_State * L);
    static int32_t lHasDefensivePact(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2f10
    // DWARF: static int32 lIsFightingJointWarAgainst(lua_State * L);
    static int32_t lIsFightingJointWarAgainst(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2f20
    // DWARF: static int32 lIsFightingAnyJointWarWith(lua_State * L);
    static int32_t lIsFightingAnyJointWarWith(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2f30
    // DWARF: static int32 lHasOpenBordersFrom(lua_State * L);
    static int32_t lHasOpenBordersFrom(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2f40
    // DWARF: static int32 lGetNextEscapingSpyID(lua_State * L);
    static int32_t lGetNextEscapingSpyID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2f50
    // DWARF: static int32 lGetNextPursuedSpyID(lua_State * L);
    static int32_t lGetNextPursuedSpyID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2f60
    // DWARF: static int32 lGetResearchAgreementTech(lua_State * L);
    static int32_t lGetResearchAgreementTech(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2f70
    // DWARF: static int32 lComputeResearchAgreementTurns(lua_State * L);
    static int32_t lComputeResearchAgreementTurns(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2f80
    // DWARF: static int32 lGetNumSpiesCaptured(lua_State * L);
    static int32_t lGetNumSpiesCaptured(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2f90
    // DWARF: static int32 lGetNumSpiesOffMap(lua_State * L);
    static int32_t lGetNumSpiesOffMap(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27a2fa0
    // DWARF: static int32 lGetSpyCapacity(lua_State * L);
    static int32_t lGetSpyCapacity(xp2::Type<"lua_State"> * L);
};

} // namespace xp2::GameCore::Cache::Lua
