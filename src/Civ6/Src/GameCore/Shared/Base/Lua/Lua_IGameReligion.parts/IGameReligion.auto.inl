#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameReligion.h"
namespace GameCore::Lua {
inline const char * IGameReligion::GetTypeName() { return "GameReligion"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.h"
namespace GameCore::Lua {
inline void IGameReligion::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IGameReligion::lHasBeenFounded(lua_State * L) {
    return BasicLuaMethod(L, &Game::Religion::HasBeenFounded);
}
}
namespace GameCore::Lua {
inline int32 IGameReligion::lIsTooManyForReligion(lua_State * L) {
    return BasicLuaMethod(L, &Game::Religion::IsTooManyForReligion);
}
}
namespace GameCore::Lua {
inline int32 IGameReligion::lFoundPantheon(lua_State* L) {
    return BasicLuaMethod(L, &GameCore::Game::Religion::FoundPantheon);
}
}
namespace GameCore::Lua {
inline int32 IGameReligion::lHasBeliefEachType(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::HasBeliefEachType);
}
}
namespace GameCore::Lua {
inline int32 IGameReligion::lIsInSomePantheon(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::IsInSomePantheon);
}
}
namespace GameCore::Lua {
inline int32 IGameReligion::lIsInSomeReligion(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::IsInSomeReligion);
}
}
namespace GameCore::Lua {
inline int32 IGameReligion::lIsNewTypeForReligion(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::IsNewTypeForReligion);
}
}
namespace GameCore::Lua {
inline int32 IGameReligion::lFoundReligion(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::FoundReligion);
}
}
namespace GameCore::Lua {
inline int32 IGameReligion::lAddBelief(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::AddBelief);
}
}
namespace GameCore::Lua {
inline int32 IGameReligion::lAddBuilding(lua_State* L) {
    return BasicLuaMethod(L, &Game::Religion::AddBuilding);
}
}
