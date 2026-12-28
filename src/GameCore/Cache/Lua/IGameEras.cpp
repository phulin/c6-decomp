#include "GameCore/CommemorationTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Cache/Lua/IGameEras.hpp"
#include "GameCore/Cache/Game/Eras.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Cache/Lua/IGameEras.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278dae0
void IGameEras::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x278eb80
const char * IGameEras::GetTypeName() { return "CacheGameEras"; }

// Linux XP2 RVA 0x278c580
void IGameEras::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetCurrentEra, 0, "lGetCurrentEra", 0);
    lua_setfield(L, t, "GetCurrentEra");
    hks_pushnamedcclosure(L, lGetCurrentEraStartTurn, 0, "lGetCurrentEraStartTurn", 0);
    lua_setfield(L, t, "GetCurrentEraStartTurn");
    hks_pushnamedcclosure(L, lGetCurrentEraMinimumEndTurn, 0, "lGetCurrentEraMinimumEndTurn", 0);
    lua_setfield(L, t, "GetCurrentEraMinimumEndTurn");
    hks_pushnamedcclosure(L, lGetCurrentEraMaximumEndTurn, 0, "lGetCurrentEraMaximumEndTurn", 0);
    lua_setfield(L, t, "GetCurrentEraMaximumEndTurn");
    hks_pushnamedcclosure(L, lGetCurrentEraNumPlayersMoreAdvanced, 0, "lGetCurrentEraNumPlayersMoreAdvanced", 0);
    lua_setfield(L, t, "GetCurrentEraNumPlayersMoreAdvanced");
    hks_pushnamedcclosure(L, lGetCurrentEraNumPlayersAsOrLessAdvanced, 0, "lGetCurrentEraNumPlayersAsOrLessAdvanced", 0);
    lua_setfield(L, t, "GetCurrentEraNumPlayersAsOrLessAdvanced");
    hks_pushnamedcclosure(L, lGetNextEraCountdown, 0, "lGetNextEraCountdown", 0);
    lua_setfield(L, t, "GetNextEraCountdown");
    hks_pushnamedcclosure(L, lHasGoldenAge, 0, "lHasGoldenAge", 0);
    lua_setfield(L, t, "HasGoldenAge");
    hks_pushnamedcclosure(L, lHasHeroicGoldenAge, 0, "lHasHeroicGoldenAge", 0);
    lua_setfield(L, t, "HasHeroicGoldenAge");
    hks_pushnamedcclosure(L, lHasDarkAge, 0, "lHasDarkAge", 0);
    lua_setfield(L, t, "HasDarkAge");
    hks_pushnamedcclosure(L, lGetPlayerCurrentScore, 0, "lGetPlayerCurrentScore", 0);
    lua_setfield(L, t, "GetPlayerCurrentScore");
    hks_pushnamedcclosure(L, lGetPlayerPreviousScore, 0, "lGetPlayerPreviousScore", 0);
    lua_setfield(L, t, "GetPlayerPreviousScore");
    hks_pushnamedcclosure(L, lGetPlayerCurrentEraScoreBreakdown, 0, "lGetPlayerCurrentEraScoreBreakdown", 0);
    lua_setfield(L, t, "GetPlayerCurrentEraScoreBreakdown");
    hks_pushnamedcclosure(L, lGetPlayerPreviousEraScoreBreakdown, 0, "lGetPlayerPreviousEraScoreBreakdown", 0);
    lua_setfield(L, t, "GetPlayerPreviousEraScoreBreakdown");
    hks_pushnamedcclosure(L, lGetPlayerCommemorateChoices, 0, "lGetPlayerCommemorateChoices", 0);
    lua_setfield(L, t, "GetPlayerCommemorateChoices");
    hks_pushnamedcclosure(L, lGetPlayerComplimentChoices, 0, "lGetPlayerComplimentChoices", 0);
    lua_setfield(L, t, "GetPlayerComplimentChoices");
    hks_pushnamedcclosure(L, lGetPlayerActiveCommemorations, 0, "lGetPlayerActiveCommemorations", 0);
    lua_setfield(L, t, "GetPlayerActiveCommemorations");
    hks_pushnamedcclosure(L, lGetPlayerNumAllowedCommemorations, 0, "lGetPlayerNumAllowedCommemorations", 0);
    lua_setfield(L, t, "GetPlayerNumAllowedCommemorations");
    hks_pushnamedcclosure(L, lGetPlayerGoldenAgeThreshold, 0, "lGetPlayerGoldenAgeThreshold", 0);
    lua_setfield(L, t, "GetPlayerGoldenAgeThreshold");
    hks_pushnamedcclosure(L, lGetPlayerDarkAgeThreshold, 0, "lGetPlayerDarkAgeThreshold", 0);
    lua_setfield(L, t, "GetPlayerDarkAgeThreshold");
    hks_pushnamedcclosure(L, lGetPlayerThresholdBaseline, 0, "lGetPlayerThresholdBaseline", 0);
    lua_setfield(L, t, "GetPlayerThresholdBaseline");
    hks_pushnamedcclosure(L, lGetPlayerGoldenAgeThresholdBreakdown, 0, "lGetPlayerGoldenAgeThresholdBreakdown", 0);
    lua_setfield(L, t, "GetPlayerGoldenAgeThresholdBreakdown");
    hks_pushnamedcclosure(L, lGetPlayerDarkAgeThresholdBreakdown, 0, "lGetPlayerDarkAgeThresholdBreakdown", 0);
    lua_setfield(L, t, "GetPlayerDarkAgeThresholdBreakdown");
    hks_pushnamedcclosure(L, lGetPlayerPreviousGoldenAgeThreshold, 0, "lGetPlayerPreviousGoldenAgeThreshold", 0);
    lua_setfield(L, t, "GetPlayerPreviousGoldenAgeThreshold");
    hks_pushnamedcclosure(L, lGetPlayerPreviousDarkAgeThreshold, 0, "lGetPlayerPreviousDarkAgeThreshold", 0);
    lua_setfield(L, t, "GetPlayerPreviousDarkAgeThreshold");
    hks_pushnamedcclosure(L, lIsPlayerAlwaysAllowedCommemorationQuest, 0, "lIsPlayerAlwaysAllowedCommemorationQuest", 0);
    lua_setfield(L, t, "IsPlayerAlwaysAllowedCommemorationQuest");
    hks_pushnamedcclosure(L, lGetFinalEra, 0, "lGetFinalEra", 0);
    lua_setfield(L, t, "GetFinalEra");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278e770
int32 IGameEras::lGetCurrentEra(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetCurrentEra);
}

// Linux XP2 RVA 0x278e7a0
int32 IGameEras::lGetCurrentEraMaximumEndTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetCurrentEraMaximumEndTurn);
}

// Linux XP2 RVA 0x278e790
int32 IGameEras::lGetCurrentEraMinimumEndTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetCurrentEraMinimumEndTurn);
}

// Linux XP2 RVA 0x278e7c0
int32 IGameEras::lGetCurrentEraNumPlayersAsOrLessAdvanced(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetCurrentEraNumPlayersAsOrLessAdvanced);
}

// Linux XP2 RVA 0x278e7b0
int32 IGameEras::lGetCurrentEraNumPlayersMoreAdvanced(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetCurrentEraNumPlayersMoreAdvanced);
}

// Linux XP2 RVA 0x278e780
int32 IGameEras::lGetCurrentEraStartTurn(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetCurrentEraStartTurn);
}

// Linux XP2 RVA 0x278e8a0
int32 IGameEras::lGetFinalEra(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetFinalEra);
}

// Linux XP2 RVA 0x278e7d0
int32 IGameEras::lGetNextEraCountdown(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetNextEraCountdown);
}

// Linux XP2 RVA 0x278e810
int32 IGameEras::lGetPlayerCurrentScore(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetPlayerCurrentScore);
}

// Linux XP2 RVA 0x278e850
int32 IGameEras::lGetPlayerDarkAgeThreshold(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetPlayerDarkAgeThreshold);
}

// Linux XP2 RVA 0x278e840
int32 IGameEras::lGetPlayerGoldenAgeThreshold(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetPlayerGoldenAgeThreshold);
}

// Linux XP2 RVA 0x278e830
int32 IGameEras::lGetPlayerNumAllowedCommemorations(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetPlayerNumAllowedCommemorations);
}

// Linux XP2 RVA 0x278e880
int32 IGameEras::lGetPlayerPreviousDarkAgeThreshold(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetPlayerPreviousDarkAgeThreshold);
}

// Linux XP2 RVA 0x278e870
int32 IGameEras::lGetPlayerPreviousGoldenAgeThreshold(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetPlayerPreviousGoldenAgeThreshold);
}

// Linux XP2 RVA 0x278e820
int32 IGameEras::lGetPlayerPreviousScore(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetPlayerPreviousScore);
}

// Linux XP2 RVA 0x278e860
int32 IGameEras::lGetPlayerThresholdBaseline(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::GetPlayerThresholdBaseline);
}

// Linux XP2 RVA 0x278e800
int32 IGameEras::lHasDarkAge(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::HasDarkAge);
}

// Linux XP2 RVA 0x278e7e0
int32 IGameEras::lHasGoldenAge(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::HasGoldenAge);
}

// Linux XP2 RVA 0x278e7f0
int32 IGameEras::lHasHeroicGoldenAge(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::HasHeroicGoldenAge);
}

// Linux XP2 RVA 0x278e890
int32 IGameEras::lIsPlayerAlwaysAllowedCommemorationQuest(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Eras::IsPlayerAlwaysAllowedCommemorationQuest);
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x278d230
int32 IGameEras::lGetPlayerActiveCommemorations(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    eastl::vector<GameCore::CommemorationTypes, eastl::allocator> vector;
    instance->GetPlayerActiveCommemorations(static_cast<GameCore::PlayerTypes>(value), vector);
    const auto size2 = vector.size();
    lua_createtable(L, size2, 0);
    if (size2 > 0) {
        auto* begin2 = vector.begin();
        auto* end2 = vector.end();
        if (begin2 != end2) {
            GameCore::CommemorationTypes * it2 = begin2;
            int i2 = 1;
            do {
                lua_pushinteger(L, static_cast<int>(*it2));
                lua_rawseti(L, -2, i2);
                ++it2;
                ++i2;
            } while (end2 != &it2[1]);
            return 1;
        }
        return 1;
    }
    return 1;
}

// Linux XP2 RVA 0x278d050
int32 IGameEras::lGetPlayerCommemorateChoices(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    eastl::vector<GameCore::CommemorationTypes, eastl::allocator> vector;
    instance->GetPlayerCommemorateChoices(static_cast<GameCore::PlayerTypes>(value), vector);
    const auto size2 = vector.size();
    lua_createtable(L, size2, 0);
    if (size2 > 0) {
        auto* begin2 = vector.begin();
        auto* end2 = vector.end();
        if (begin2 != end2) {
            GameCore::CommemorationTypes * it2 = begin2;
            int i2 = 1;
            do {
                lua_pushinteger(L, static_cast<int>(*it2));
                lua_rawseti(L, -2, i2);
                ++it2;
                ++i2;
            } while (end2 != &it2[1]);
            return 1;
        }
        return 1;
    }
    return 1;
}

// Linux XP2 RVA 0x278d140
int32 IGameEras::lGetPlayerComplimentChoices(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    eastl::vector<int, eastl::allocator> vector;
    instance->GetPlayerComplimentChoices(static_cast<GameCore::PlayerTypes>(value), vector);
    const auto size2 = vector.size();
    lua_createtable(L, size2, 0);
    if (size2 > 0) {
        auto* begin2 = vector.begin();
        auto* end2 = vector.end();
        if (begin2 != end2) {
            int * it2 = begin2;
            int i2 = 1;
            do {
                lua_pushinteger(L, *it2);
                lua_rawseti(L, -2, i2);
                ++it2;
                ++i2;
            } while (end2 != &it2[1]);
            return 1;
        }
        return 1;
    }
    return 1;
}

} // namespace GameCore::Cache::Lua
