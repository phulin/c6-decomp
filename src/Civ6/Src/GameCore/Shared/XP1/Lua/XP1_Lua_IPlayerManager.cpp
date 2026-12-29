#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayer.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/XP1_Lua_IPlayerManager.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"

namespace GameCore::Lua::XP1 {

// Linux XP2 RVA 0x2ceac90
void IPlayerManager::RegisterMembers(lua_State * L) {
    GameCore::Lua::IPlayerManager::RegisterMembers(L);
    RegisterMethod(L, lGetFreeCitiesPlayer, "GetFreeCitiesPlayer");
    RegisterMethod(L, lGetFreeCitiesPlayerID, "GetFreeCitiesPlayerID");
}

// Linux XP2 RVA 0x2ceac20
void IPlayerManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\XP1\Lua\XP1_Lua_IPlayerManager.cpp)", "Shared/XP1/Lua/XP1_Lua_IPlayerManager.cpp"),
            24, 51, 0) IPlayerManager());
    }
    RegisterMethods(L);
}

// Linux XP2 RVA 0x2ceacd0
int32 IPlayerManager::lGetFreeCitiesPlayer(lua_State * L) {
    GameCore::Lua::IPlayer::PushPlayer(L, GameCore::FreeCities::Manager::Get().GetPlayer().GetID());
    return 1;
}

// Linux XP2 RVA 0x2cead00
int32 IPlayerManager::lGetFreeCitiesPlayerID(lua_State * L) {
    lua_pushinteger(L, static_cast<int>(GameCore::FreeCities::Manager::Get().GetPlayer().GetID()));
    return 1;
}

} // namespace GameCore::Lua::XP1
