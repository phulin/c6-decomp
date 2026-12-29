#pragma once
#include "Civ6/Src/GameCore/Shared/Lua_IGameCapabilities.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/inc/GameCore/Game/Capabilities/Functions.hpp"
namespace GameCore::Lua {
inline const char * IGameCapabilities::GetInstanceName() { return "GameCapabilities"; }
}
namespace GameCore::Lua {
inline Game::Capabilities::Manager* IGameCapabilities::GetInstance(lua_State*, int) {
    return const_cast<Game::Capabilities::Manager*>(&Game::Capabilities::Get());
}
}
