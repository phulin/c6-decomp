#include "GameCore/Cache/Lua/ICityCitizens.hpp"
#include "GameCore/PlotCoordXY.inl"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/City/Citizens.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Context/Functions.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "GameCore/Lua/MethodWrapper.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2773e40
const char * ICityCitizens::GetTypeName() { return "CacheCityCitizens"; }

// Linux XP2 RVA 0x27767b0
void ICityCitizens::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2776740
void ICityCitizens::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityCitizens.cpp",
            28, 51, 0) ICityCitizens());
    }
}

// Linux XP2 RVA 0x27767c0
void ICityCitizens::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lIsPlotWorked, 0, "lIsPlotWorked", 0);
    lua_setfield(L, t, "IsPlotWorked");
    hks_pushnamedcclosure(L, lIsFavoredYield, 0, "lIsFavoredYield", 0);
    lua_setfield(L, t, "IsFavoredYield");
    hks_pushnamedcclosure(L, lIsDisfavoredYield, 0, "lIsDisfavoredYield", 0);
    lua_setfield(L, t, "IsDisfavoredYield");
}

// Linux XP2 RVA 0x2776860
int32 ICityCitizens::lIsPlotWorked(lua_State* L) {
    const int x = lua_tointeger(L, 2);
    const int y = lua_tointeger(L, 3);
    const PlotCoord location(x, y);
    if (Context::GetMap().GetPlot(x, y)) {
        lua_pushboolean(L, GetInstance(L, 1, true)->IsPlotWorked(location));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2776910
int32 ICityCitizens::lIsFavoredYield(lua_State* L) {
    return BasicLuaMethod(L, &City::Citizens::IsFavoredYield);
}

// Linux XP2 RVA 0x2776920
int32 ICityCitizens::lIsDisfavoredYield(lua_State* L) {
    return BasicLuaMethod(L, &City::Citizens::IsDisfavoredYield);
}

} // namespace GameCore::Cache::Lua
