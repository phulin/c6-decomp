#include "Civ6/Src/GameCore/Shared/XP1/Lua/XP1_Lua_IGame.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/Lua_IGameEras.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.parts/StaticVirtualInstance.inl"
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
            C6_SRC_SHARED_XP1_LUA("XP1_Lua_IGame.cpp"),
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
