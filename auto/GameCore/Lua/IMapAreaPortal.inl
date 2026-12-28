#pragma once
#include "GameCore/Lua/IMapAreaPortal.hpp"
#include "lua_State.hpp"
namespace GameCore::Lua {
inline void IMapAreaPortal::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Lua {
inline const char * IMapAreaPortal::GetTypeName() { return "MapPortal"; }
}
