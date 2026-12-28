#pragma once
#include "GameCore/Lua/IMapFeature.hpp"
namespace GameCore::Lua {
inline const char * IMapFeature::GetTypeName() { return "MapFeature"; }
}
#include "lua_State.hpp"
namespace GameCore::Lua {
inline void IMapFeature::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
