#pragma once
#include "GameCore/Cache/Lua/IUnitArchaeology.hpp"
namespace GameCore::Cache::Lua {
inline const char * IUnitArchaeology::GetTypeName() { return "CacheUnitArchaeology"; }
}
#include "lua_State.hpp"
#include "GameCore/Cache/Unit/Archaeology.hpp"
namespace GameCore::Cache::Lua {
inline void IUnitArchaeology::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }
}
namespace GameCore::Cache::Lua {
inline int32 IUnitArchaeology::lGetArtifactIndex(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Archaeology::GetArtifactIndex);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnitArchaeology::lGetGreatWorkIndex(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Archaeology::GetGreatWorkIndex);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnitArchaeology::lGetHomeCityID(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Archaeology::GetHomeCityID);
}
}
namespace GameCore::Cache::Lua {
inline int32 IUnitArchaeology::lGetHomeBuilding(lua_State* L) {
    return BasicLuaMethod(L, &Unit::Archaeology::GetHomeBuilding);
}
}
