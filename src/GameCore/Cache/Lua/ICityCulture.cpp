#include "GameCore/Cache/Lua/ICityCulture.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/City/Culture.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Cache/Lua/ICity.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "GameCore/Lua/MethodWrapper.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2773e80
const char * ICityCulture::GetTypeName() { return "CacheCityCulture"; }

// Linux XP2 RVA 0x2779cd0
void ICityCulture::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2779c60
void ICityCulture::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityCulture.cpp",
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

// Linux XP2 RVA 0x2779e80
int32 ICityCulture::lGetTurnsUntilExpansion(lua_State* L) {
    return BasicLuaMethod(L, &City::Culture::GetTurnsUntilExpansion);
}

// Linux XP2 RVA 0x2779e90
int32 ICityCulture::lGetNextPlotCultureCost(lua_State* L) {
    return BasicLuaMethod(L, &City::Culture::GetNextPlotCultureCost);
}

// Linux XP2 RVA 0x2779ea0
int32 ICityCulture::lGetNextPlot(lua_State* L) {
    return BasicLuaMethod(L, &City::Culture::GetNextPlot);
}

// Linux XP2 RVA 0x2779eb0
int32 ICityCulture::lGetCurrentCulture(lua_State* L) {
    return BasicLuaMethod(L, &City::Culture::GetCurrentCulture);
}

// Linux XP2 RVA 0x2779ec0
int32 ICityCulture::lGetCultureYield(lua_State* L) {
    return BasicLuaMethod(L, &City::Culture::GetCultureYield);
}

// Linux XP2 RVA 0x2779ed0
int32 ICityCulture::lGetTourism(lua_State* L) {
    return BasicLuaMethod(L, &City::Culture::GetTourism);
}

} // namespace GameCore::Cache::Lua
