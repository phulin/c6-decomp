#pragma once
#include "GameCore/Lua/IUnitGreatPerson.hpp"
namespace GameCore::Lua {
inline const char * IUnitGreatPerson::GetTypeName() { return "Unit::GreatPerson"; }
}
#include "lua_State.hpp"
#include "GameCore/Unit/GreatPerson.hpp"
namespace GameCore::Lua {
inline void IUnitGreatPerson::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IUnitGreatPerson::lGetIndividual(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Unit::GreatPerson::GetIndividual);
}
}
namespace GameCore::Lua {
inline int32 IUnitGreatPerson::lGetClass(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Unit::GreatPerson::GetClass);
}
}
namespace GameCore::Lua {
inline int32 IUnitGreatPerson::lGetActionCharges(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Unit::GreatPerson::GetActionCharges);
}
}
