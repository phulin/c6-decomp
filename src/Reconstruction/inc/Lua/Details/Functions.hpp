#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class ComponentID; }
namespace GameCore { struct PlotCoord; }
struct lua_State;

#include "CivTech/Libs/String/Common/String_Basic.h"

namespace Lua::Details {

template<class T> T Get(lua_State * L, int idx);
// XP2 declaration 0x2ce7790
bool Get(lua_State * L, GameCore::Player::ComponentID * pkValue, int idx);
// XP2 declaration 0x2ce7760
template<> GameCore::Player::ComponentID Get<GameCore::Player::ComponentID>(lua_State * L, int idx);
// XP2 declaration 0x2ce74f0
template<> GameCore::PlotCoord Get<GameCore::PlotCoord>(lua_State * L, int idx);
// XP2 declaration 0x2ce7730
void Push(lua_State * L, const ::String::Basic & kVal);
// XP2 declaration 0x2ce76a0
void Push(lua_State * L, const GameCore::Player::ComponentID & kValue);
// XP2 declaration 0x2ce75d0
void Push(lua_State * L, const GameCore::PlotCoord & kVal);

} // namespace Lua::Details
