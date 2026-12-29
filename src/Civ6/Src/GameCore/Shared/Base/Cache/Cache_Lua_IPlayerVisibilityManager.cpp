#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerVisibility.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayer.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerVisibilityManager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerVisibilityManager.inl"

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
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IPlayerVisibilityManager.cpp"),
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
