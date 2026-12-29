#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameGreatPeople.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline const char * IGameGreatPeople::GetTypeName() { return "CacheGameGreatPeople"; }
}
namespace GameCore::Cache::Lua {
inline void IGameGreatPeople::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 IGameGreatPeople::lCanPatronizePerson(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::GreatPeople::CanPatronizePerson);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameGreatPeople::lCanRecruitPerson(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::GreatPeople::CanRecruitPerson);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameGreatPeople::lCanRejectPerson(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::GreatPeople::CanRejectPerson);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameGreatPeople::lGetPatronizeCost(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::GreatPeople::GetPatronizeCost);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameGreatPeople::lGetRecruitCost(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::GreatPeople::GetRecruitCost);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameGreatPeople::lGetRejectCost(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::GreatPeople::GetRejectCost);
}
}
