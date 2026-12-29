#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Game { class Eras; }
struct lua_State;

#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IGameEras : public GameCore::Lua::ScopedInstance<GameCore::Cache::Lua::IGameEras, GameCore::Cache::Game::Eras> {
public:
    // XP2 declaration 0x278c580
    static void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x278dae0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x278eb80
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x278e770
    static int32 lGetCurrentEra(lua_State * L);
    // XP2 declaration 0x278e780
    static int32 lGetCurrentEraStartTurn(lua_State * L);
    // XP2 declaration 0x278e790
    static int32 lGetCurrentEraMinimumEndTurn(lua_State * L);
    // XP2 declaration 0x278e7a0
    static int32 lGetCurrentEraMaximumEndTurn(lua_State * L);
    // XP2 declaration 0x278e7b0
    static int32 lGetCurrentEraNumPlayersMoreAdvanced(lua_State * L);
    // XP2 declaration 0x278e7c0
    static int32 lGetCurrentEraNumPlayersAsOrLessAdvanced(lua_State * L);
    // XP2 declaration 0x278e7d0
    static int32 lGetNextEraCountdown(lua_State * L);
    // XP2 declaration 0x278e7e0
    static int32 lHasGoldenAge(lua_State * L);
    // XP2 declaration 0x278e7f0
    static int32 lHasHeroicGoldenAge(lua_State * L);
    // XP2 declaration 0x278e800
    static int32 lHasDarkAge(lua_State * L);
    // XP2 declaration 0x278e810
    static int32 lGetPlayerCurrentScore(lua_State * L);
    // XP2 declaration 0x278e820
    static int32 lGetPlayerPreviousScore(lua_State * L);
    // XP2 declaration 0x278ca30
    static int32 lGetPlayerCurrentEraScoreBreakdown(lua_State * L);
    // XP2 declaration 0x278cd40
    static int32 lGetPlayerPreviousEraScoreBreakdown(lua_State * L);
    // XP2 declaration 0x278d050
    static int32 lGetPlayerCommemorateChoices(lua_State * L);
    // XP2 declaration 0x278d140
    static int32 lGetPlayerComplimentChoices(lua_State * L);
    // XP2 declaration 0x278d230
    static int32 lGetPlayerActiveCommemorations(lua_State * L);
    // XP2 declaration 0x278e830
    static int32 lGetPlayerNumAllowedCommemorations(lua_State * L);
    // XP2 declaration 0x278e840
    static int32 lGetPlayerGoldenAgeThreshold(lua_State * L);
    // XP2 declaration 0x278e850
    static int32 lGetPlayerDarkAgeThreshold(lua_State * L);
    // XP2 declaration 0x278e860
    static int32 lGetPlayerThresholdBaseline(lua_State * L);
    // XP2 declaration 0x278d320
    static int32 lGetPlayerGoldenAgeThresholdBreakdown(lua_State * L);
    // XP2 declaration 0x278d700
    static int32 lGetPlayerDarkAgeThresholdBreakdown(lua_State * L);
    // XP2 declaration 0x278e870
    static int32 lGetPlayerPreviousGoldenAgeThreshold(lua_State * L);
    // XP2 declaration 0x278e880
    static int32 lGetPlayerPreviousDarkAgeThreshold(lua_State * L);
    // XP2 declaration 0x278e890
    static int32 lIsPlayerAlwaysAllowedCommemorationQuest(lua_State * L);
    // XP2 declaration 0x278e8a0
    static int32 lGetFinalEra(lua_State * L);
    // XP2 declaration 0x278daf0
    static ::String::Basic GetTextForEraScoreType(GameCore::Cache::Game::Eras * pkInstance, GameCore::Game::Eras::EraScoreTypes eEraScoreType, GameCore::PlayerTypes ePlayer, bool bForPreviousEra);
    // XP2 declaration 0x278e3c0
    static ::String::Basic GetTextForThresholdShiftType(GameCore::Cache::Game::Eras * pkInstance, GameCore::Game::Eras::ThresholdShiftTypes eStabilityScoreType, GameCore::PlayerTypes ePlayer, bool bForPreviousEra);
};

} // namespace GameCore::Cache::Lua
