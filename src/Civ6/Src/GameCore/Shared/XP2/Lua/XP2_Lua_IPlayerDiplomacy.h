#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerDiplomacy.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Lua::XP2 {

class IPlayerDiplomacy : public GameCore::Lua::IPlayerDiplomacy {
public:
    // XP2 declaration 0x2ceb6e0
    static void Register(lua_State * L);
    // XP2 declaration 0x2ceb750
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x2ceb820
    static int32 lGetFavor(lua_State * L);
    // XP2 declaration 0x2ceb870
    static int32 lChangeFavor(lua_State * L);
    // XP2 declaration 0x2ceb8d0
    static int32 lGetFavorPerTurn(lua_State * L);
    // XP2 declaration 0x2ceb990
    static int32 lCalcFavorPerTurnFromAlliances(lua_State * L);
};

} // namespace GameCore::Lua::XP2

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
namespace GameCore::Lua::XP2 {
inline int32 IPlayerDiplomacy::lCalcFavorPerTurnFromAlliances(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Player::Diplomacy::CalcFavorPerTurnFromAlliances);
}
}
