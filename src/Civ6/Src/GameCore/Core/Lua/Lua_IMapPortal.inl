#pragma once

#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPortal.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

namespace GameCore::Lua {
inline const char * IMapAreaPortal::GetTypeName() { return "MapPortal"; }
}
