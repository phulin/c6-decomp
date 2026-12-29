#pragma once
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapStartPositioner.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.parts/StaticInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/Functions.hpp"
namespace GameCore::Lua {
inline const char * IMapStartPositioner::GetInstanceName() { return "StartPositioner"; }
}
namespace GameCore::Lua {
inline Map::StartPositioner* IMapStartPositioner::GetInstance(lua_State*, int) {
    return &Context::Globals::EditMap()->GetStartPositioner();
}
}
