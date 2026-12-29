#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayer.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua::XP1 {

class IPlayer : public GameCore::Cache::Lua::IPlayer {
public:
    // XP2 declaration 0x280ec10
    static void Register(lua_State * L);
    // XP2 declaration 0x280ec80
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280ed20
    static int32 lIsFreeCities(lua_State * L);
    // XP2 declaration 0x280ed50
    static int32 lGetCivilianLoyalty(lua_State * L);
    // XP2 declaration 0x280eda0
    static int32 lGetGovernors(lua_State * L);
public:
    IPlayer();
};

} // namespace GameCore::Cache::Lua::XP1

namespace GameCore::Cache::Lua::XP1 {

// Linux XP2 RVA 0x280edd0
 inline IPlayer::IPlayer() = default;

} // namespace GameCore::Cache::Lua::XP1
