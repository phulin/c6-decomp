#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/Lua_IPlayerGovernors.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/XP1_Lua_IPlayer.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayer.h"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2cea760
void IPlayer::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\XP1\Lua\XP1_Lua_IPlayer.cpp)", "Shared/XP1/Lua/XP1_Lua_IPlayer.cpp"),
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
