#include "auto/GameCore/FreeCities/Manager.inl"
#include "GameCore/Player/InstanceID.inl"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/FreeCities/Manager.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Lua/XP1/IPlayerManager.hpp"
#include "Platform/Memory.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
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
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Lua/XP1_Lua_IPlayerManager.cpp",
            24, 51, 0) IPlayerManager());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Lua::XP1

namespace GameCore::Lua::XP1 {

} // namespace GameCore::Lua::XP1

namespace GameCore::Lua::XP1 {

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
