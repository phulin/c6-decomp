#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/StaticVirtualInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IGame : public GameCore::Lua::StaticVirtualInstance<xp2::Type<"GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance">> {
public:
    // XP2 declaration 0x2786ad0
    static GameCore::IntRange GetRandNum(GameCore::IntRange iNum, const char * pszLog);
    // XP2 declaration 0x2786af0
    // DWARF: static void Register(lua_State * L);
    static void Register(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2786b60
    // DWARF: static GameCore::Cache::Game::Instance * GetInstance(lua_State *, int);
    static GameCore::Cache::Game::Instance * GetInstance(xp2::Type<"lua_State"> *, int);
    // XP2 declaration 0x2786b70
    // DWARF: virtual void RegisterMembers(lua_State * L);
    virtual void RegisterMembers(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x2786fd0
    // DWARF: static int32 lGetComponentID(lua_State * L);
    static int32_t lGetComponentID(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2787010
    // DWARF: static int32 lGetTradeManager(lua_State * L);
    static int32_t lGetTradeManager(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2787040
    // DWARF: static int32 lGetGreatPeople(lua_State * L);
    static int32_t lGetGreatPeople(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2787070
    // DWARF: static int32 lGetQuestsManager(lua_State * L);
    static int32_t lGetQuestsManager(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27870a0
    // DWARF: static int32 lGetGossipManager(lua_State * L);
    static int32_t lGetGossipManager(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27870d0
    // DWARF: static int32 lGetReligion(lua_State * L);
    static int32_t lGetReligion(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2787100
    // DWARF: static int32 lGetGameDiplomacy(lua_State * L);
    static int32_t lGetGameDiplomacy(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2787130
    // DWARF: static int32 lGetFalloutManager(lua_State * L);
    static int32_t lGetFalloutManager(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2787160
    // DWARF: static int32 lGetNationalParks(lua_State * L);
    static int32_t lGetNationalParks(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2787190
    // DWARF: static int32 lGetPhaseName(lua_State * L);
    static int32_t lGetPhaseName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27871c0
    // DWARF: static int32 lGetPhaseSound(lua_State * L);
    static int32_t lGetPhaseSound(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27871f0
    // DWARF: static int32 lGetPlayers(lua_State * L);
    static int32_t lGetPlayers(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2787540
    // DWARF: static int32 lGetUnits(lua_State * L);
    static int32_t lGetUnits(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2787870
    // DWARF: static int32 lGetActivePlayerCount(lua_State * L);
    static int32_t lGetActivePlayerCount(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2787890
    // DWARF: static int32 lGetGreatWorkType(lua_State * L);
    static int32_t lGetGreatWorkType(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2787900
    // DWARF: static int32 lGetGreatWorkPlayer(lua_State * L);
    static int32_t lGetGreatWorkPlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2787970
    // DWARF: static int32 lGetArtifactAtPlot(lua_State * L);
    static int32_t lGetArtifactAtPlot(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27879b0
    // DWARF: static int32 lGetArtifactByIndex(lua_State * L);
    static int32_t lGetArtifactByIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27879d0
    // DWARF: static int32 lIsVictoryEnabled(lua_State * L);
    static int32_t lIsVictoryEnabled(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2787a60
    // DWARF: static int32 lIsDefeatEnabled(lua_State * L);
    static int32_t lIsDefeatEnabled(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2787af0
    // DWARF: static int32 lGetDefeatRequirements(lua_State * L);
    static int32_t lGetDefeatRequirements(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2787bd0
    // DWARF: static int32 lGetVictoryRequirements(lua_State * L);
    static int32_t lGetVictoryRequirements(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2787cb0
    // DWARF: static int32 lGetVictoryProgressForTeam(lua_State * L);
    static int32_t lGetVictoryProgressForTeam(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2787da0
    // DWARF: static int32 lGetWinningTeam(lua_State * L);
    static int32_t lGetWinningTeam(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2787e20
    // DWARF: static int32 lGetGreatWorkDataFromIndex(lua_State * L);
    static int32_t lGetGreatWorkDataFromIndex(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2788070
    // DWARF: static int32 lGetProperty(lua_State * L);
    static int32_t lGetProperty(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2788140
    // DWARF: static int32 lGetProperties(lua_State * L);
    static int32_t lGetProperties(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2788180
    // DWARF: static int32 lGetUnitNamePrefix(lua_State * L);
    static int32_t lGetUnitNamePrefix(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2788230
    // DWARF: static int32 lGetUnitNameSuffix(lua_State * L);
    static int32_t lGetUnitNameSuffix(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27882e0
    // DWARF: static int32 lGenerateUnitName(lua_State * L);
    static int32_t lGenerateUnitName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2788460
    // DWARF: static int32 lGetTechs(lua_State * L);
    static int32_t lGetTechs(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2788490
    // DWARF: static int32 lGetCulture(lua_State * L);
    static int32_t lGetCulture(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27884c0
    // DWARF: static int32 lGetHeroesManager(lua_State * L);
    static int32_t lGetHeroesManager(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27884f0
    // DWARF: static int32 lGetEconomicManager(lua_State * L);
    static int32_t lGetEconomicManager(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2788520
    // DWARF: static int32 lGetBarbarianManager(lua_State * L);
    static int32_t lGetBarbarianManager(xp2::Type<"lua_State"> * L);
private:
    // XP2 declaration 0x2788550
    static const GameCore::Cache::City::Instance * GetCityCenterAtPlot(const GameCore::PlotCoord & kLocation);
public:
    // XP2 declaration 0x27886f0
    IGame();
protected:
    // XP2 declaration 0x2788750
    // DWARF: static int32 lGetCurrentGameTurn(lua_State * L);
    static int32_t lGetCurrentGameTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2788760
    // DWARF: static int32 lGetMaxGameTurns(lua_State * L);
    static int32_t lGetMaxGameTurns(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2788770
    // DWARF: static int32 lGetGameEndTurn(lua_State * L);
    static int32_t lGetGameEndTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2788780
    // DWARF: static int32 lGetLocalPlayer(lua_State * L);
    static int32_t lGetLocalPlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2788790
    // DWARF: static int32 lGetLocalObserver(lua_State * L);
    static int32_t lGetLocalObserver(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27887a0
    // DWARF: static int32 lObserverCanSeePlayer(lua_State * L);
    static int32_t lObserverCanSeePlayer(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27887b0
    // DWARF: static int32 lIsAllowStrategicCommands(lua_State * L);
    static int32_t lIsAllowStrategicCommands(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27887c0
    // DWARF: static int32 lIsAllowTacticalCommands(lua_State * L);
    static int32_t lIsAllowTacticalCommands(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27887d0
    // DWARF: static int32 lGetCurrentTurnPhase(lua_State * L);
    static int32_t lGetCurrentTurnPhase(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27887e0
    // DWARF: static int32 lGetCurrentTurnPhaseName(lua_State * L);
    static int32_t lGetCurrentTurnPhaseName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x27887f0
    // DWARF: static int32 lGetCurrentTurnPhaseSound(lua_State * L);
    static int32_t lGetCurrentTurnPhaseSound(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2788800
    // DWARF: static int32 lGetCurrentTurnSegment(lua_State * L);
    static int32_t lGetCurrentTurnSegment(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2788810
    // DWARF: static int32 lGetCurrentTurnSegmentName(lua_State * L);
    static int32_t lGetCurrentTurnSegmentName(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x2788820
    // DWARF: static int32 lGetGreatWorkTypeFromIndex(lua_State * L);
    static int32_t lGetGreatWorkTypeFromIndex(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x278b1d0
    static const char * GetInstanceName();
};

} // namespace xp2::GameCore::Cache::Lua
