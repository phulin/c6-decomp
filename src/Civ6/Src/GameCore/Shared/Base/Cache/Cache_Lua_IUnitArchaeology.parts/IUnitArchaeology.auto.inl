#pragma once
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitArchaeology.h"
namespace GameCore::Cache::Lua {
inline const char * IUnitArchaeology::GetTypeName() { return "CacheUnitArchaeology"; }
}
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.h"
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
