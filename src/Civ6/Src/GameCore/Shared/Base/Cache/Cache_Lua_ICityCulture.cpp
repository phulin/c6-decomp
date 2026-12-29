#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityCulture.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Culture.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Culture.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2779c60
void ICityCulture::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_ICityCulture.cpp"),
            27, 51, 0) ICityCulture());
    }
}

// Linux XP2 RVA 0x2779ce0
void ICityCulture::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetCity, 0, "lGetCity", 0);
    lua_setfield(L, t, "GetCity");
    hks_pushnamedcclosure(L, lGetTurnsUntilExpansion, 0, "lGetTurnsUntilExpansion", 0);
    lua_setfield(L, t, "GetTurnsUntilExpansion");
    hks_pushnamedcclosure(L, lGetNextPlotCultureCost, 0, "lGetNextPlotCultureCost", 0);
    lua_setfield(L, t, "GetNextPlotCultureCost");
    hks_pushnamedcclosure(L, lGetNextPlot, 0, "lGetNextPlot", 0);
    lua_setfield(L, t, "GetNextPlot");
    hks_pushnamedcclosure(L, lGetCurrentCulture, 0, "lGetCurrentCulture", 0);
    lua_setfield(L, t, "GetCurrentCulture");
    hks_pushnamedcclosure(L, lGetCultureYield, 0, "lGetCultureYield", 0);
    lua_setfield(L, t, "GetCultureYield");
    hks_pushnamedcclosure(L, lGetTourism, 0, "lGetTourism", 0);
    lua_setfield(L, t, "GetTourism");
}

// Linux XP2 RVA 0x2779e30
int32 ICityCulture::lGetCity(lua_State* L) {
    ICity::Push(L, GetInstance(L, 1, true)->GetCity());
    return 1;
}

// Linux XP2 RVA 0x2779cd0
void ICityCulture::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
