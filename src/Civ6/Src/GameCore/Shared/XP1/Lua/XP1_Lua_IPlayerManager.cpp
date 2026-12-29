#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayer.h"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP1/Lua/XP1_Lua_IPlayerManager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.parts/StaticVirtualInstance.inl"
#include "au/GameCore/Lua/XP1/IPlayerManager.cpp.h"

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
            C6_SRC_SHARED_XP1_LUA("XP1_Lua_IPlayerManager.cpp"),
            24, 51, 0) IPlayerManager());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Lua::XP1

namespace GameCore::Lua::XP1 {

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
