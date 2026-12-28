#include "auto/GameCore/Player/Manager.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Cache/Lua/IPlayer.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Lua/IPlayerVisibility.hpp"
#include "GameCore/Lua/PlayerReference.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27aa470
void IPlayerVisibility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27aa910
const char * IPlayerVisibility::GetTypeName() { return "CachePlayerVisibility"; }

// Linux XP2 RVA 0x27aa0e0
void IPlayerVisibility::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lIsRevealed, 0, "lIsRevealed", 0);
    lua_setfield(L, t, "IsRevealed");
    hks_pushnamedcclosure(L, lIsVisible, 0, "lIsVisible", 0);
    lua_setfield(L, t, "IsVisible");
    hks_pushnamedcclosure(L, lIsUnitVisible, 0, "lIsUnitVisible", 0);
    lua_setfield(L, t, "IsUnitVisible");
    hks_pushnamedcclosure(L, lGetState, 0, "lGetState", 0);
    lua_setfield(L, t, "GetState");
    hks_pushnamedcclosure(L, lGetLayerValue, 0, "lGetLayerValue", 0);
    lua_setfield(L, t, "GetLayerValue");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27aa020
int IPlayerVisibility::pRegister(lua_State * L) {
    if (GameCore::Player::Manager::GetInstance().GetPlayerToID()) {
        lua_getglobal(L, "PlayersVisibility");
        if (lua_isnil(L, -1) != 0) {
            lua_pop(L, 1);
            lua_createtable(L, 0, 0);
            lua_pushvalue(L, -1);
            lua_setglobal(L, "PlayersVisibility");
        }
        int i2 = 0;
        do {
            Push(L, &GameCore::Cache::Lua::IPlayer::GetPlayerReference(static_cast<GameCore::PlayerTypes>(i2)));
            lua_rawseti(L, -2, i2);
            ++i2;
        } while ((i2 + 1) != 64);
        return 0;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua
