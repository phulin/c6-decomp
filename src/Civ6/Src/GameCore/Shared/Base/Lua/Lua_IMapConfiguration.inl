#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IMapConfiguration.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
namespace GameCore::Lua {
inline const Configuration::Map::Instance* IMapConfiguration::GetInstance(lua_State*, int) {
    return &Context::Globals::GetContext()->GetConfiguration().GetMapConfiguration();
}
}
