#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitGreatPerson.h"
namespace GameCore::Cache::Lua {
inline const char * IUnitGreatPerson::GetTypeName() { return "CacheUnitGreatPerson"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_GreatPerson.h"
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
