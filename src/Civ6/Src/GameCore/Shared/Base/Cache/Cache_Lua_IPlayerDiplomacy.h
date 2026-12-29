#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Diplomacy; }
namespace GameCore::Player { struct MissionHistoryRecord; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IPlayerDiplomacy : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IPlayerDiplomacy, GameCore::Cache::Player::Diplomacy> {
public:
    // XP2 declaration 0x27a1c30
    static void Register(lua_State * L);
    // XP2 declaration 0x27a1cb0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x27a1ca0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x279e940
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x27a2e10
    static int32 lIsAtWarWithHumans(lua_State * L);
    // XP2 declaration 0x27a2e20
    static int32 lIsAtWarWith(lua_State * L);
    // XP2 declaration 0x27a2e30
    static int32 lCanDeclareWarOn(lua_State * L);
    // XP2 declaration 0x27a2e40
    static int32 lCanLiberateCityTo(lua_State * L);
    // XP2 declaration 0x27a2e50
    static int32 lCanMakePeaceWith(lua_State * L);
    // XP2 declaration 0x27a2e60
    static int32 lGetAtWarChangeTurn(lua_State * L);
    // XP2 declaration 0x27a2e70
    static int32 lGetDenounceTurn(lua_State * L);
    // XP2 declaration 0x27a2e80
    static int32 lGetDeclaredFriendshipTurn(lua_State * L);
    // XP2 declaration 0x27a2e90
    static int32 lHasMet(lua_State * L);
    // XP2 declaration 0x27a2ea0
    static int32 lGetMetTurn(lua_State * L);
    // XP2 declaration 0x27a2eb0
    static int32 lGetNumPlayersMet(lua_State * L);
    // XP2 declaration 0x27a2380
    static int32 lGetPlayersMet(lua_State * L);
    // XP2 declaration 0x27a2440
    static int32 lGetPlayersMetIDs(lua_State * L);
    // XP2 declaration 0x27a2ec0
    static int32 lGetVisibilityOn(lua_State * L);
    // XP2 declaration 0x27a2ed0
    static int32 lIsVisibilitySourceActive(lua_State * L);
    // XP2 declaration 0x27a2500
    static int32 lIsDiplomaticActionValid(lua_State * L);
    // XP2 declaration 0x27a2ee0
    static int32 lHasDelegationAt(lua_State * L);
    // XP2 declaration 0x27a2ef0
    static int32 lHasEmbassyAt(lua_State * L);
    // XP2 declaration 0x27a2f00
    static int32 lHasDefensivePact(lua_State * L);
    // XP2 declaration 0x27a2f10
    static int32 lIsFightingJointWarAgainst(lua_State * L);
    // XP2 declaration 0x27a2f20
    static int32 lIsFightingAnyJointWarWith(lua_State * L);
    // XP2 declaration 0x27a2f30
    static int32 lHasOpenBordersFrom(lua_State * L);
    // XP2 declaration 0x27a2f40
    static int32 lGetNextEscapingSpyID(lua_State * L);
    // XP2 declaration 0x27a2f50
    static int32 lGetNextPursuedSpyID(lua_State * L);
    // XP2 declaration 0x27a2f60
    static int32 lGetResearchAgreementTech(lua_State * L);
    // XP2 declaration 0x27a2f70
    static int32 lComputeResearchAgreementTurns(lua_State * L);
    // XP2 declaration 0x27a2610
    static int32 lComputeCityWarmongerPoints(lua_State * L);
    // XP2 declaration 0x27a26c0
    static int32 lComputeDOWWarmongerPoints(lua_State * L);
    // XP2 declaration 0x27a2f80
    static int32 lGetNumSpiesCaptured(lua_State * L);
    // XP2 declaration 0x27a2720
    static int32 lGetNthCapturedSpy(lua_State * L);
    // XP2 declaration 0x27a2f90
    static int32 lGetNumSpiesOffMap(lua_State * L);
    // XP2 declaration 0x27a2830
    static int32 lGetNthOffMapSpy(lua_State * L);
    // XP2 declaration 0x27a2970
    static int32 lGetSourceTurnsRemaining(lua_State * L);
    // XP2 declaration 0x27a2fa0
    static int32 lGetSpyCapacity(lua_State * L);
    // XP2 declaration 0x27a29e0
    static int32 lGetWarmongerLevel(lua_State * L);
    // XP2 declaration 0x27a2a60
    static int32 lGetDiplomaticActionCost(lua_State * L);
    // XP2 declaration 0x27a2ab0
    static int32 lGetRecentMissions(lua_State * L);
    // XP2 declaration 0x27a2b80
    static int32 lGetMission(lua_State * L);
    // XP2 declaration 0x27a2bf0
    static int32 lIsPromiseMade(lua_State * L);
    // XP2 declaration 0x27a2c50
    static void PushMissionToLua(lua_State * L, GameCore::PlayerTypes ePlayer, const GameCore::Player::MissionHistoryRecord * pkRecord);
};

} // namespace GameCore::Cache::Lua
