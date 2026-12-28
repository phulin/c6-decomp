#include "auto/GameCore/Cache/Player/Instance.inl"
#include "GameCore/Cache/Lua/IPlayerGovernors.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Lua/XP1/IPlayer.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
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

} // namespace GameCore::Cache::Lua::XP1

namespace GameCore::Cache::Lua::XP1 {

} // namespace GameCore::Cache::Lua::XP1

namespace GameCore::Cache::Lua::XP1 {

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
