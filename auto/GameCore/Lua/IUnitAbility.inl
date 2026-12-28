#pragma once
#include "GameCore/Lua/IUnitAbility.hpp"
namespace GameCore::Lua {
inline const char * IUnitAbility::GetTypeName() { return "UnitAbility"; }
}
#include "lua_State.hpp"
namespace GameCore::Lua {
inline void IUnitAbility::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
