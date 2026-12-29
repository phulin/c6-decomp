#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/Lua_IGameEras.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
#include "au/GameCore/Lua/IGameEras.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbd080
void IGameEras::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP1_LUA("Lua_IGameEras.cpp"),
            21, 51, 0) IGameEras());
    }
}

// Linux XP2 RVA 0x2cbd100
void IGameEras::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetCurrentEra, 0, "lGetCurrentEra", 0);
    lua_setfield(L, t, "GetCurrentEra");
    hks_pushnamedcclosure(L, lChangePlayerEraScore, 0, "lChangePlayerEraScore", 0);
    lua_setfield(L, t, "ChangePlayerEraScore");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbd170
int32 IGameEras::lChangePlayerEraScore(lua_State * L) {
    const auto value = luaL_checkinteger(L, 2);
    const auto value2 = luaL_checkinteger(L, 3);
    if (GameCore::Game::IsInstanced()) {
        GameCore::Game::Eras::Edit().ChangeEraScore(static_cast<GameCore::PlayerTypes>(value), value2, static_cast<GameCore::Game::Eras::EraScoreTypes>(0));
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua
