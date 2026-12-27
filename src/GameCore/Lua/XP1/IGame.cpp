#include "GameCore/Lua/XP1/IGame.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Lua/IGameEras.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
#include "au/GameCore/Lua/XP1/IGame.cpp.h"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2cea470
void IGame::RegisterMembers(lua_State * L) {
    GameCore::Lua::IGame::RegisterMembers(L);
    RegisterMethod(L, lGetEras, "GetEras");
}

// Linux XP2 RVA 0x2cea400
void IGame::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Lua/XP1_Lua_IGame.cpp",
            22, 51, 0) IGame());
    }
    RegisterMethods(L);
}

// Linux XP2 RVA 0x2cea490
int32 IGame::lGetEras(lua_State* L) {
    auto* game = GetInstance(L, 0);
    if (game) {
        IGameEras::Push(L, &Game::Eras::Edit());
        return 1;
    }
    return 0;
}

} // namespace GameCore::Lua::XP1
