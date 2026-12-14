#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Lua/ScopedInstance.hpp"

namespace xp2::GameCore::Cache::Lua {

class IGameEras : public GameCore::Lua::ScopedInstance<xp2::Type<"GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras">> {
public:
    // XP2 declaration 0x278c580
    // DWARF: static void PushMethods(lua_State * L, int t);
    static void PushMethods(xp2::Type<"lua_State"> * L, int t);
protected:
    // XP2 declaration 0x278ca30
    // DWARF: static int32 lGetPlayerCurrentEraScoreBreakdown(lua_State * L);
    static int32_t lGetPlayerCurrentEraScoreBreakdown(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278cd40
    // DWARF: static int32 lGetPlayerPreviousEraScoreBreakdown(lua_State * L);
    static int32_t lGetPlayerPreviousEraScoreBreakdown(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278d050
    // DWARF: static int32 lGetPlayerCommemorateChoices(lua_State * L);
    static int32_t lGetPlayerCommemorateChoices(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278d140
    // DWARF: static int32 lGetPlayerComplimentChoices(lua_State * L);
    static int32_t lGetPlayerComplimentChoices(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278d230
    // DWARF: static int32 lGetPlayerActiveCommemorations(lua_State * L);
    static int32_t lGetPlayerActiveCommemorations(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278d320
    // DWARF: static int32 lGetPlayerGoldenAgeThresholdBreakdown(lua_State * L);
    static int32_t lGetPlayerGoldenAgeThresholdBreakdown(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278d700
    // DWARF: static int32 lGetPlayerDarkAgeThresholdBreakdown(lua_State * L);
    static int32_t lGetPlayerDarkAgeThresholdBreakdown(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x278dae0
    // DWARF: static void HandleMissingInstance(lua_State * L);
    static void HandleMissingInstance(xp2::Type<"lua_State"> * L);
protected:
    // XP2 declaration 0x278daf0
    // DWARF: static String::Basic GetTextForEraScoreType(GameCore::Cache::Game::Eras * pkInstance, GameCore::Game::Eras::EraScoreTypes eEraScoreType, GameCore::PlayerTypes ePlayer, bool bForPreviousEra);
    static String::Basic GetTextForEraScoreType(GameCore::Cache::Game::Eras * pkInstance, xp2::Type<"GameCore::Game::Eras::EraScoreTypes"> eEraScoreType, GameCore::PlayerTypes ePlayer, bool bForPreviousEra);
    // XP2 declaration 0x278e3c0
    // DWARF: static String::Basic GetTextForThresholdShiftType(GameCore::Cache::Game::Eras * pkInstance, GameCore::Game::Eras::ThresholdShiftTypes eStabilityScoreType, GameCore::PlayerTypes ePlayer, bool bForPreviousEra);
    static String::Basic GetTextForThresholdShiftType(GameCore::Cache::Game::Eras * pkInstance, xp2::Type<"GameCore::Game::Eras::ThresholdShiftTypes"> eStabilityScoreType, GameCore::PlayerTypes ePlayer, bool bForPreviousEra);
    // XP2 declaration 0x278e770
    // DWARF: static int32 lGetCurrentEra(lua_State * L);
    static int32_t lGetCurrentEra(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278e780
    // DWARF: static int32 lGetCurrentEraStartTurn(lua_State * L);
    static int32_t lGetCurrentEraStartTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278e790
    // DWARF: static int32 lGetCurrentEraMinimumEndTurn(lua_State * L);
    static int32_t lGetCurrentEraMinimumEndTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278e7a0
    // DWARF: static int32 lGetCurrentEraMaximumEndTurn(lua_State * L);
    static int32_t lGetCurrentEraMaximumEndTurn(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278e7b0
    // DWARF: static int32 lGetCurrentEraNumPlayersMoreAdvanced(lua_State * L);
    static int32_t lGetCurrentEraNumPlayersMoreAdvanced(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278e7c0
    // DWARF: static int32 lGetCurrentEraNumPlayersAsOrLessAdvanced(lua_State * L);
    static int32_t lGetCurrentEraNumPlayersAsOrLessAdvanced(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278e7d0
    // DWARF: static int32 lGetNextEraCountdown(lua_State * L);
    static int32_t lGetNextEraCountdown(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278e7e0
    // DWARF: static int32 lHasGoldenAge(lua_State * L);
    static int32_t lHasGoldenAge(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278e7f0
    // DWARF: static int32 lHasHeroicGoldenAge(lua_State * L);
    static int32_t lHasHeroicGoldenAge(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278e800
    // DWARF: static int32 lHasDarkAge(lua_State * L);
    static int32_t lHasDarkAge(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278e810
    // DWARF: static int32 lGetPlayerCurrentScore(lua_State * L);
    static int32_t lGetPlayerCurrentScore(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278e820
    // DWARF: static int32 lGetPlayerPreviousScore(lua_State * L);
    static int32_t lGetPlayerPreviousScore(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278e830
    // DWARF: static int32 lGetPlayerNumAllowedCommemorations(lua_State * L);
    static int32_t lGetPlayerNumAllowedCommemorations(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278e840
    // DWARF: static int32 lGetPlayerGoldenAgeThreshold(lua_State * L);
    static int32_t lGetPlayerGoldenAgeThreshold(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278e850
    // DWARF: static int32 lGetPlayerDarkAgeThreshold(lua_State * L);
    static int32_t lGetPlayerDarkAgeThreshold(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278e860
    // DWARF: static int32 lGetPlayerThresholdBaseline(lua_State * L);
    static int32_t lGetPlayerThresholdBaseline(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278e870
    // DWARF: static int32 lGetPlayerPreviousGoldenAgeThreshold(lua_State * L);
    static int32_t lGetPlayerPreviousGoldenAgeThreshold(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278e880
    // DWARF: static int32 lGetPlayerPreviousDarkAgeThreshold(lua_State * L);
    static int32_t lGetPlayerPreviousDarkAgeThreshold(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278e890
    // DWARF: static int32 lIsPlayerAlwaysAllowedCommemorationQuest(lua_State * L);
    static int32_t lIsPlayerAlwaysAllowedCommemorationQuest(xp2::Type<"lua_State"> * L);
    // XP2 declaration 0x278e8a0
    // DWARF: static int32 lGetFinalEra(lua_State * L);
    static int32_t lGetFinalEra(xp2::Type<"lua_State"> * L);
public:
    // XP2 declaration 0x278eb80
    static const char * GetTypeName();
};

} // namespace xp2::GameCore::Cache::Lua
