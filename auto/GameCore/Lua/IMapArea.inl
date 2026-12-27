#pragma once
#include "GameCore/Lua/IMapArea.hpp"
#include "lua_State.hpp"
namespace GameCore::Lua {
inline void IMapArea::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline const char * IMapArea::GetTypeName() { return "Area"; }
}
