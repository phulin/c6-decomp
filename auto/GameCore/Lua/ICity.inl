#pragma once
#include "GameCore/Lua/ICity.hpp"
namespace GameCore::Lua {
inline const char * ICity::GetTypeName() { return "City"; }
}
#include "GameCore/City/Instance.inl"
#include "lua_State.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameEffects/Instance.hpp"
namespace GameCore::Lua {
inline int32 ICity::lGetPopulation(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::GetPopulation);
}
}
namespace GameCore::Lua {
inline int32 ICity::lChangePopulation(lua_State* L) {
    return BasicLuaMethod(L, &City::Instance::ChangePopulation);
}
}
namespace GameCore::Lua {
inline int32 ICity::lSetName(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::City::Instance::SetName);
}
}
