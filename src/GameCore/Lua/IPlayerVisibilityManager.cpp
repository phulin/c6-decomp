#include "GameCore/Map/Player/Visibility/Functions.hpp"
#include "GameCore/Lua/IUnit.hpp"
#include "GameCore/Lua/IPlayerVisibility.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/Lua/IPlayer.hpp"
#include "GameCore/Lua/IPlayerVisibilityManager.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Lua/IPlayerVisibilityManager.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdf280
void IPlayerVisibilityManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetPlayerVisibility, "GetPlayerVisibility");
    RegisterMethod(L, lIsVisibleToNonOwner, "IsVisibleToNonOwner");
}



} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdf2b0
int32 IPlayerVisibilityManager::lGetPlayerVisibility(lua_State * L) {
    GameCore::Lua::IPlayerVisibility::Push(L, &GameCore::Lua::IPlayer::GetPlayerReference(GameCore::Lua::IPlayer::GetPlayerID(L, 1)));
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdf2e0
int32 IPlayerVisibilityManager::lIsVisibleToNonOwner(lua_State * L) {
    auto* instance = GameCore::Lua::IUnit::GetInstance(L, 2, true);
    lua_pushboolean(L, !instance || GetInstance(L, 1)->IsVisibleToNonOwner(instance));
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdf270
GameCore::Map::Player::Visibility::Manager * IPlayerVisibilityManager::GetInstance(lua_State * arg1, int arg2) {
    return &GameCore::Map::Player::Visibility::Manager::GetInstance();
}

} // namespace GameCore::Lua
