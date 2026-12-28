#pragma once
#include "GameCore/Lua/IMapTerritory.hpp"
#include "lua_State.hpp"
namespace GameCore::Lua {
inline const char * IMapTerritory::GetTypeName() { return "Territory"; }
}
namespace GameCore::Lua {
inline void IMapTerritory::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
