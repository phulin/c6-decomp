#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IPlayerGovernors.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IPlayer.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/XP1/IPlayer.cpp.h"

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280ec80
void IPlayer::PushMethods(lua_State* L, int t) {
    GameCore::Cache::Lua::IPlayer::PushMethods(L, t);
    hks_pushnamedcclosure(L, lIsFreeCities, 0, "lIsFreeCities", 0);
    lua_setfield(L, t, "IsFreeCities");
    hks_pushnamedcclosure(L, lGetCivilianLoyalty, 0, "lGetCivilianLoyalty", 0);
    lua_setfield(L, t, "GetCivilianLoyalty");
    hks_pushnamedcclosure(L, lGetGovernors, 0, "lGetGovernors", 0);
    lua_setfield(L, t, "GetGovernors");
}

} // namespace GameCore::Cache::Lua::XP1

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280ed20
int32 IPlayer::lIsFreeCities(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    lua_pushboolean(L, playerInstance ? playerInstance->IsFreeCities() : false);
    return 1;
}

} // namespace GameCore::Cache::Lua::XP1

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280eda0
int32 IPlayer::lGetGovernors(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        GameCore::Cache::Lua::IPlayerGovernors::Push(L, const_cast<GameCore::Cache::Player::Governors *>(&playerInstance->GetGovernors()));
        return 1;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua::XP1

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280ed50
int32 IPlayer::lGetCivilianLoyalty(lua_State * L) {
    auto* playerInstance = GetPlayerInstance(L);
    if (playerInstance) {
        lua_pushnumber(L, static_cast<double>(playerInstance->GetCivilianLoyalty().AsFloat()));
        return 1;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua::XP1

#ifdef _MSC_VER
#include "Reconstruction/src/Platform/Memory.hpp"
namespace GameCore::Cache::Lua::XP1 {

void IPlayer::Register(lua_State* L) {
    if (!ms_pkInitializer)
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_XP1_CACHE("XP1_Cache_Lua_IPlayer.cpp"),
            27, 51, 0) IPlayer());
    GameCore::Cache::Lua::IPlayer::Register(L);
}

} // namespace GameCore::Cache::Lua::XP1
#endif
