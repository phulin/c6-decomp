#pragma once
#include "GameCore/Lua/IUnit.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Instance.inl"
#include "lua_State.hpp"
#include "GameCore/Definition/Unit.hpp"
namespace GameCore::Lua {
inline int32 IUnit::lIsHero(lua_State * L) {
    return BasicLuaMethod(L, &Unit::Instance::IsHero);
}
}
namespace GameCore::Lua {
inline int32 IUnit::lSetActionCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::SetActionCharges);
}
}
namespace GameCore::Lua {
inline int32 IUnit::lChangeActionCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Instance::ChangeActionCharges);
}
}
namespace GameCore::Lua {
inline const char * IUnit::GetTypeName() { return "Unit"; }
}
