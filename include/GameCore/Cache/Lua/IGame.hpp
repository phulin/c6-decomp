#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/StaticVirtualInstance.hpp"

namespace GameCore::Cache::Lua {

class IGame : public GameCore::Lua::StaticVirtualInstance<GameCore::Cache::Lua::IGame, GameCore::Cache::Game::Instance> {
public:
    struct CacheRandom {
        virtual ~CacheRandom() = default;
        virtual uint32_t GetTime(bool, bool) = 0;
        virtual void Seed(uint32_t seed) = 0;
    };
    inline static CacheRandom* cacheRandom = nullptr;
    // XP2 declaration 0x2786ad0
    static GameCore::IntRange GetRandNum(GameCore::IntRange iNum, const char * pszLog);
    static void Register(lua_State * L);
    // XP2 declaration 0x2786b60
    static GameCore::Cache::Game::Instance * GetInstance(lua_State *, int);
    virtual void RegisterMembers(lua_State * L);
protected:
    // XP2 declaration 0x2786fd0
    static int32_t lGetComponentID(lua_State * L);
    // XP2 declaration 0x2787010
    static int32_t lGetTradeManager(lua_State * L);
    // XP2 declaration 0x2787040
    static int32_t lGetGreatPeople(lua_State * L);
    // XP2 declaration 0x2787070
    static int32_t lGetQuestsManager(lua_State * L);
    // XP2 declaration 0x27870a0
    static int32_t lGetGossipManager(lua_State * L);
    // XP2 declaration 0x27870d0
    static int32_t lGetReligion(lua_State * L);
    // XP2 declaration 0x2787100
    static int32_t lGetGameDiplomacy(lua_State * L);
    // XP2 declaration 0x2787130
    static int32_t lGetFalloutManager(lua_State * L);
    // XP2 declaration 0x2787160
    static int32_t lGetNationalParks(lua_State * L);
    // XP2 declaration 0x2787190
    static int32_t lGetPhaseName(lua_State * L);
    // XP2 declaration 0x27871c0
    static int32_t lGetPhaseSound(lua_State * L);
    // XP2 declaration 0x27871f0
    static int32_t lGetPlayers(lua_State * L);
    // XP2 declaration 0x2787540
    static int32_t lGetUnits(lua_State * L);
    // XP2 declaration 0x2787870
    static int32_t lGetActivePlayerCount(lua_State * L);
    // XP2 declaration 0x2787890
    static int32_t lGetGreatWorkType(lua_State * L);
    // XP2 declaration 0x2787900
    static int32_t lGetGreatWorkPlayer(lua_State * L);
    // XP2 declaration 0x2787970
    static int32_t lGetArtifactAtPlot(lua_State * L);
    // XP2 declaration 0x27879b0
    static int32_t lGetArtifactByIndex(lua_State * L);
    // XP2 declaration 0x27879d0
    static int32_t lIsVictoryEnabled(lua_State * L);
    // XP2 declaration 0x2787a60
    static int32_t lIsDefeatEnabled(lua_State * L);
    // XP2 declaration 0x2787af0
    static int32_t lGetDefeatRequirements(lua_State * L);
    // XP2 declaration 0x2787bd0
    static int32_t lGetVictoryRequirements(lua_State * L);
    // XP2 declaration 0x2787cb0
    static int32_t lGetVictoryProgressForTeam(lua_State * L);
    // XP2 declaration 0x2787da0
    static int32_t lGetWinningTeam(lua_State * L);
    // XP2 declaration 0x2787e20
    static int32_t lGetGreatWorkDataFromIndex(lua_State * L);
    // XP2 declaration 0x2788070
    static int32_t lGetProperty(lua_State * L);
    // XP2 declaration 0x2788140
    static int32_t lGetProperties(lua_State * L);
    // XP2 declaration 0x2788180
    static int32_t lGetUnitNamePrefix(lua_State * L);
    // XP2 declaration 0x2788230
    static int32_t lGetUnitNameSuffix(lua_State * L);
    // XP2 declaration 0x27882e0
    static int32_t lGenerateUnitName(lua_State * L);
    // XP2 declaration 0x2788460
    static int32_t lGetTechs(lua_State * L);
    // XP2 declaration 0x2788490
    static int32_t lGetCulture(lua_State * L);
    // XP2 declaration 0x27884c0
    static int32_t lGetHeroesManager(lua_State * L);
    // XP2 declaration 0x27884f0
    static int32_t lGetEconomicManager(lua_State * L);
    // XP2 declaration 0x2788520
    static int32_t lGetBarbarianManager(lua_State * L);
private:
    // XP2 declaration 0x2788550
    static const GameCore::Cache::City::Instance * GetCityCenterAtPlot(const GameCore::PlotCoord & kLocation);
public:
    IGame();
protected:
    // XP2 declaration 0x2788750
    static int32_t lGetCurrentGameTurn(lua_State * L);
    // XP2 declaration 0x2788760
    static int32_t lGetMaxGameTurns(lua_State * L);
    // XP2 declaration 0x2788770
    static int32_t lGetGameEndTurn(lua_State * L);
    // XP2 declaration 0x2788780
    static int32_t lGetLocalPlayer(lua_State * L);
    // XP2 declaration 0x2788790
    static int32_t lGetLocalObserver(lua_State * L);
    // XP2 declaration 0x27887a0
    static int32_t lObserverCanSeePlayer(lua_State * L);
    // XP2 declaration 0x27887b0
    static int32_t lIsAllowStrategicCommands(lua_State * L);
    // XP2 declaration 0x27887c0
    static int32_t lIsAllowTacticalCommands(lua_State * L);
    // XP2 declaration 0x27887d0
    static int32_t lGetCurrentTurnPhase(lua_State * L);
    // XP2 declaration 0x27887e0
    static int32_t lGetCurrentTurnPhaseName(lua_State * L);
    // XP2 declaration 0x27887f0
    static int32_t lGetCurrentTurnPhaseSound(lua_State * L);
    // XP2 declaration 0x2788800
    static int32_t lGetCurrentTurnSegment(lua_State * L);
    // XP2 declaration 0x2788810
    static int32_t lGetCurrentTurnSegmentName(lua_State * L);
    // XP2 declaration 0x2788820
    static int32_t lGetGreatWorkTypeFromIndex(lua_State * L);
public:
    // Linux XP2 RVA 0x278b1d0
    static const char* GetInstanceName() { return "Game"; }
};

} // namespace GameCore::Cache::Lua
