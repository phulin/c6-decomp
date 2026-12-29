#pragma once

#include "Reconstruction/inc/Libraries.hpp"

struct lua_State;

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IPlayerGreatPeoplePoints.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua::XP1 {

class IPlayerGreatPeoplePoints : public GameCore::Cache::Lua::IPlayerGreatPeoplePoints {
public:
    // XP2 declaration 0x280f580
    static void Register(lua_State * L);
    // XP2 declaration 0x280f5f0
    virtual void PushMethods(lua_State * L, int t);
protected:
    // XP2 declaration 0x280f650
    static int32 lIsNoPatronageWith(lua_State * L);
};

} // namespace GameCore::Cache::Lua::XP1

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_GreatPeoplePoints.h"
namespace GameCore::Cache::Lua::XP1 {
inline int32 IPlayerGreatPeoplePoints::lIsNoPatronageWith(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Player::GreatPeoplePoints::IsNoPatronageWith);
}
}
