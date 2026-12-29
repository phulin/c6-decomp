#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameReligion.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Religion.h"
namespace GameCore::Cache::Lua {
inline const char * IGameReligion::GetTypeName() { return "CacheGameReligion"; }
}
namespace GameCore::Cache::Lua {
inline void IGameReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 IGameReligion::lGetMinimumFaithNextPantheon(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Religion::GetMinimumFaithNextPantheon);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameReligion::lHasBeenFounded(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Religion::HasBeenFounded);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameReligion::lHasBeliefEachType(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Religion::HasBeliefEachType);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameReligion::lIsInSomePantheon(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Religion::IsInSomePantheon);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameReligion::lIsInSomeReligion(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Religion::IsInSomeReligion);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameReligion::lIsNewTypeForReligion(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Religion::IsNewTypeForReligion);
}
}
namespace GameCore::Cache::Lua {
inline int32 IGameReligion::lIsTooManyForReligion(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::Religion::IsTooManyForReligion);
}
}
