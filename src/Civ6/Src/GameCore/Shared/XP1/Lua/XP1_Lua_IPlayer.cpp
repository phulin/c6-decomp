#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/Lua_IPlayerGovernors.h"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/XP1_Lua_IPlayer.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
#include "au/GameCore/Lua/XP1/IPlayer.cpp.h"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2cea760
void IPlayer::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP1_LUA("XP1_Lua_IPlayer.cpp"),
            25, 51, 0) IPlayer());
    }
    GameCore::Lua::IPlayer::Register(L);
}

// Linux XP2 RVA 0x2cea7d0
void IPlayer::PushMethods(lua_State* L, int t) {
    GameCore::Lua::IPlayer::PushMethods(L, t);
    hks_pushnamedcclosure(L, lGetGovernors, 0, "lGetGovernors", 0);
    lua_setfield(L, t, "GetGovernors");
}

} // namespace GameCore::Lua::XP1

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2cea810
int32 IPlayer::lGetGovernors(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Lua::IPlayerGovernors::Push(L, &GameCore::Player::Governors::Edit(playerInstance));
        return 1;
    }
    return 0;
}

} // namespace GameCore::Lua::XP1
