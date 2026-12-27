#include "GameCore/Cache/Lua/IMapPlotUnitList.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Map/ComponentIDFixedVector.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IMapPlotUnitList.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27997c0
const char * IMapPlotUnitList::GetTypeName() { return "CachePlotUnitList"; }

// Linux XP2 RVA 0x2799fc0
void IMapPlotUnitList::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2799f50
void IMapPlotUnitList::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IMapPlotUnitList.cpp",
            31, 51, 0) IMapPlotUnitList());
    }
}

// Linux XP2 RVA 0x2799fd0
void IMapPlotUnitList::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lUnits, 0, "lUnits", 0);
    lua_setfield(L, t, "Units");
    hks_pushnamedcclosure(L, lGetCount, 0, "lGetCount", 0);
    lua_setfield(L, t, "GetCount");
}

} // namespace GameCore::Cache::Lua
