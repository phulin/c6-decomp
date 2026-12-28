#pragma once
#include "GameCore/Cache/Lua/IUnitGreatPerson.hpp"
namespace GameCore::Cache::Lua {
inline const char * IUnitGreatPerson::GetTypeName() { return "CacheUnitGreatPerson"; }
}
#include "lua_State.hpp"
#include "GameCore/Cache/Unit/GreatPerson.hpp"
namespace GameCore::Cache::Lua {
inline void IUnitGreatPerson::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 IUnitGreatPerson::lIsGreatPerson(lua_State* L) {
    return BasicLuaMethod(L, &Unit::GreatPerson::IsGreatPerson);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnitGreatPerson::lGetIndividual(lua_State* L) {
    return BasicLuaMethod(L, &Unit::GreatPerson::GetIndividual);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnitGreatPerson::lGetClass(lua_State* L) {
    return BasicLuaMethod(L, &Unit::GreatPerson::GetClass);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnitGreatPerson::lGetActionCharges(lua_State* L) {
    return BasicLuaMethod(L, &Unit::GreatPerson::GetActionCharges);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnitGreatPerson::lHasPassiveEffect(lua_State* L) {
    return BasicLuaMethod(L, &Unit::GreatPerson::HasPassiveEffect);
}
}
