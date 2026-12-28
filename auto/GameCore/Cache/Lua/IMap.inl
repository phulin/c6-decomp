#pragma once
#include "GameCore/Cache/Lua/IMap.hpp"
namespace GameCore::Cache::Lua {
inline const char * IMap::GetInstanceName() { return "Map"; }
}
#include "auto/GameCore/Cache/Map/Instance.inl"
#include "GameCore/Cache/Map/Instance.hpp"
#include "lua_State.hpp"
namespace GameCore::Cache::Lua {
inline Map::Instance* IMap::GetInstance(lua_State*, int) {
    return const_cast<Map::Instance*>(&Context::GetMap());
}
}
