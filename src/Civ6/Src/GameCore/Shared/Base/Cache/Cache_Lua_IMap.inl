#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IMap.h"
namespace GameCore::Cache::Lua {
inline const char * IMap::GetInstanceName() { return "Map"; }
}
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
