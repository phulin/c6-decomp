#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/XP1/Cache/XP1_Cache_Lua_IPlayerDiplomacy.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua::XP2 {

class IPlayerDiplomacy : public GameCore::Cache::Lua::XP1::IPlayerDiplomacy {
public:
    // XP2 declaration 0x2813890
    static void Register(lua_State * L);
    // XP2 declaration 0x2813900
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x28139e0
    static int32 lCalcFavorPerTurnFromAlliances(lua_State * L);
    // XP2 declaration 0x2813970
    static int32 lGetGrievancesAgainst(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP2

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Diplomacy.h"
namespace GameCore::Cache::Lua::XP2 {
inline int32 IPlayerDiplomacy::lCalcFavorPerTurnFromAlliances(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::Diplomacy::CalcFavorPerTurnFromAlliances);
}
}
