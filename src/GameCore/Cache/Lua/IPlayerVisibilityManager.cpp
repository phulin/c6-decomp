#include "GameCore/Cache/Map/Functions.hpp"
#include "GameCore/Cache/Lua/IUnit.hpp"
#include "GameCore/Cache/Lua/IPlayerVisibility.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "GameCore/Cache/Lua/IPlayer.hpp"
#include "GameCore/Cache/Lua/IPlayerVisibilityManager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Map/Player/Visibility/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IPlayerVisibilityManager.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27aa9a0
void IPlayerVisibilityManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetPlayerVisibility, "GetPlayerVisibility");
    RegisterMethod(L, lIsVisibleToNonOwner, "IsVisibleToNonOwner");
}

// Linux XP2 RVA 0x27aa920
void IPlayerVisibilityManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerVisibilityManager.cpp",
            29, 51, 0) IPlayerVisibilityManager());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27aa9e0
int32 IPlayerVisibilityManager::lGetPlayerVisibility(lua_State * L) {
    GameCore::Cache::Lua::IPlayerVisibility::Push(L, &GameCore::Cache::Lua::IPlayer::GetPlayerReference(GameCore::Cache::Lua::IPlayer::GetPlayerID(L, 1)));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27aaa10
int32 IPlayerVisibilityManager::lIsVisibleToNonOwner(lua_State * L) {
    auto* instance = GameCore::Cache::Lua::IUnit::GetInstance(L, 2, true);
    lua_pushboolean(L, !instance || GetInstance(L, 1)->IsVisibleToNonOwner(instance));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27aa990
GameCore::Cache::Map::Player::Visibility::Manager * IPlayerVisibilityManager::GetInstance(lua_State * arg1, int arg2) {
    return &GameCore::Cache::Map::Player::Visibility::Manager::GetInstance();
}

} // namespace GameCore::Cache::Lua
