#include "GameCore/Lua/IGameEras.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Game/Eras.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbd0f0
void IGameEras::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cbd1e0
int32 IGameEras::lGetCurrentEra(lua_State * L) {
    return BasicLuaMethod(L, &Game::Eras::GetCurrentEra);
}

// Linux XP2 RVA 0x2cbd340
const char * IGameEras::GetTypeName() { return "GameEras"; }

// Linux XP2 RVA 0x2cbd080
void IGameEras::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Lua/Lua_IGameEras.cpp",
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
