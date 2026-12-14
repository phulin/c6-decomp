#pragma once

#include "xp2/types.hpp"
#include "GameCore/Lua/ScopedInstance.hpp"

namespace GameCore::Cache::Lua {

class IGameEras : public GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras> {
public:
    // XP2 declaration 0x278c580
    static void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x278ca30
    static int32_t lGetPlayerCurrentEraScoreBreakdown(lua_State * L);
    // XP2 declaration 0x278cd40
    static int32_t lGetPlayerPreviousEraScoreBreakdown(lua_State * L);
    // XP2 declaration 0x278d050
    static int32_t lGetPlayerCommemorateChoices(lua_State * L);
    // XP2 declaration 0x278d140
    static int32_t lGetPlayerComplimentChoices(lua_State * L);
    // XP2 declaration 0x278d230
    static int32_t lGetPlayerActiveCommemorations(lua_State * L);
    // XP2 declaration 0x278d320
    static int32_t lGetPlayerGoldenAgeThresholdBreakdown(lua_State * L);
    // XP2 declaration 0x278d700
    static int32_t lGetPlayerDarkAgeThresholdBreakdown(lua_State * L);
public:
    // Linux XP2 RVA 0x278dae0
    static void HandleMissingInstance(lua_State* L) { DefaultHandleMissingInstance(L); }
protected:
    // XP2 declaration 0x278daf0
    // DWARF: static String::Basic GetTextForEraScoreType(GameCore::Cache::Game::Eras * pkInstance, GameCore::Game::Eras::EraScoreTypes eEraScoreType, GameCore::PlayerTypes ePlayer, bool bForPreviousEra);
    static String::Basic GetTextForEraScoreType(GameCore::Cache::Game::Eras * pkInstance, xp2::Type<"GameCore::Game::Eras::EraScoreTypes"> eEraScoreType, GameCore::PlayerTypes ePlayer, bool bForPreviousEra);
    // XP2 declaration 0x278e3c0
    // DWARF: static String::Basic GetTextForThresholdShiftType(GameCore::Cache::Game::Eras * pkInstance, GameCore::Game::Eras::ThresholdShiftTypes eStabilityScoreType, GameCore::PlayerTypes ePlayer, bool bForPreviousEra);
    static String::Basic GetTextForThresholdShiftType(GameCore::Cache::Game::Eras * pkInstance, xp2::Type<"GameCore::Game::Eras::ThresholdShiftTypes"> eStabilityScoreType, GameCore::PlayerTypes ePlayer, bool bForPreviousEra);
    // XP2 declaration 0x278e770
    static int32_t lGetCurrentEra(lua_State * L);
    // XP2 declaration 0x278e780
    static int32_t lGetCurrentEraStartTurn(lua_State * L);
    // XP2 declaration 0x278e790
    static int32_t lGetCurrentEraMinimumEndTurn(lua_State * L);
    // XP2 declaration 0x278e7a0
    static int32_t lGetCurrentEraMaximumEndTurn(lua_State * L);
    // XP2 declaration 0x278e7b0
    static int32_t lGetCurrentEraNumPlayersMoreAdvanced(lua_State * L);
    // XP2 declaration 0x278e7c0
    static int32_t lGetCurrentEraNumPlayersAsOrLessAdvanced(lua_State * L);
    // XP2 declaration 0x278e7d0
    static int32_t lGetNextEraCountdown(lua_State * L);
    // XP2 declaration 0x278e7e0
    static int32_t lHasGoldenAge(lua_State * L);
    // XP2 declaration 0x278e7f0
    static int32_t lHasHeroicGoldenAge(lua_State * L);
    // XP2 declaration 0x278e800
    static int32_t lHasDarkAge(lua_State * L);
    // XP2 declaration 0x278e810
    static int32_t lGetPlayerCurrentScore(lua_State * L);
    // XP2 declaration 0x278e820
    static int32_t lGetPlayerPreviousScore(lua_State * L);
    // XP2 declaration 0x278e830
    static int32_t lGetPlayerNumAllowedCommemorations(lua_State * L);
    // XP2 declaration 0x278e840
    static int32_t lGetPlayerGoldenAgeThreshold(lua_State * L);
    // XP2 declaration 0x278e850
    static int32_t lGetPlayerDarkAgeThreshold(lua_State * L);
    // XP2 declaration 0x278e860
    static int32_t lGetPlayerThresholdBaseline(lua_State * L);
    // XP2 declaration 0x278e870
    static int32_t lGetPlayerPreviousGoldenAgeThreshold(lua_State * L);
    // XP2 declaration 0x278e880
    static int32_t lGetPlayerPreviousDarkAgeThreshold(lua_State * L);
    // XP2 declaration 0x278e890
    static int32_t lIsPlayerAlwaysAllowedCommemorationQuest(lua_State * L);
    // XP2 declaration 0x278e8a0
    static int32_t lGetFinalEra(lua_State * L);
public:
    // Linux XP2 RVA 0x278eb80
    static const char* GetTypeName() { return "CacheGameEras"; }
};

} // namespace GameCore::Cache::Lua
