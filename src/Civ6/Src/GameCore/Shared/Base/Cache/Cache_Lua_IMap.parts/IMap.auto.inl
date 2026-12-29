#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IMap.h"
namespace GameCore::Cache::Lua {
inline const char * IMap::GetInstanceName() { return "Map"; }
}
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Cache::Lua {
inline Map::Instance* IMap::GetInstance(lua_State*, int) {
    return const_cast<Map::Instance*>(&Context::GetMap());
}
}
