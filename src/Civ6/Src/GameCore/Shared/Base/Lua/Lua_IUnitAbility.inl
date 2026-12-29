#pragma once

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnitAbility.h"
namespace GameCore::Lua {
inline const char * IUnitAbility::GetTypeName() { return "UnitAbility"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
namespace GameCore::Lua {
inline void IUnitAbility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
