#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IPlayer.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IPlayer : public GameCore::Cache::Lua::XP1::IPlayer {
public:
    // XP2 declaration 0x2813060
    static void Register(lua_State * L);
    // XP2 declaration 0x28130d0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2813360
    static int32 lGetFavor(lua_State * L);
    // XP2 declaration 0x2813390
    static int32 lGetFavorPerTurn(lua_State * L);
    // XP2 declaration 0x28133e0
    static int32 lGetFavorPerTurnToolTip(lua_State * L);
    // XP2 declaration 0x2813450
    static int32 lGetFavorEnteringCongress(lua_State * L);
    // XP2 declaration 0x28131c0
    static int32 lGetAgendasAndVisibilities(lua_State * L);
public:
    IPlayer();
};

} // namespace GameCore::Cache::Lua::XP2

namespace GameCore::Cache::Lua::XP2 {

// Linux XP2 RVA 0x2813480
 inline IPlayer::IPlayer() = default;

} // namespace GameCore::Cache::Lua::XP2
