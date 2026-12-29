#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityCitizens.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.parts/ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.parts/MethodWrapper.inl"
#include "au/GameCore/Cache/Lua/ICityCitizens.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2776740
void ICityCitizens::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_ICityCitizens.cpp"),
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

} // namespace GameCore::Cache::Lua
