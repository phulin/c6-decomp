#pragma once
#include "GameCore/Lua/IGameGreatPeople.hpp"
namespace GameCore::Lua {
inline const char * IGameGreatPeople::GetTypeName() { return "GameGreatPeople"; }
}
#include "lua_State.hpp"
#include "GameCore/Game/GreatPeople.hpp"
namespace GameCore::Lua {
inline void IGameGreatPeople::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline int32 IGameGreatPeople::lIsClassAvailable(lua_State * L) {
    return BasicLuaMethod(L, &Game::GreatPeople::IsClassAvailable);
}
}
namespace GameCore::Lua {
inline int32 IGameGreatPeople::lCanPatronizePerson(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Game::GreatPeople::CanPatronizePerson);
}
}
namespace GameCore::Lua {
inline int32 IGameGreatPeople::lCanRecruitPerson(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Game::GreatPeople::CanRecruitPerson);
}
}
namespace GameCore::Lua {
inline int32 IGameGreatPeople::lCanRejectPerson(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Game::GreatPeople::CanRejectPerson);
}
}
namespace GameCore::Lua {
inline int32 IGameGreatPeople::lGetPatronizeCost(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Game::GreatPeople::GetPatronizeCost);
}
}
namespace GameCore::Lua {
inline int32 IGameGreatPeople::lGetRecruitCost(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Game::GreatPeople::GetRecruitCost);
}
}
namespace GameCore::Lua {
inline int32 IGameGreatPeople::lGetRejectCost(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Game::GreatPeople::GetRejectCost);
}
}
