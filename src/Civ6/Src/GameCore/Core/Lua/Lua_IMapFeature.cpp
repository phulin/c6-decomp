#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapFeature.h"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.parts/ScopedInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"
#include "au/GameCore/Lua/IMapFeature.cpp.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc5c80
void IMapFeature::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetType, 0, "lGetType", 0);
    lua_setfield(L, t, "GetType");
    hks_pushnamedcclosure(L, lGetDirection, 0, "lGetDirection", 0);
    lua_setfield(L, t, "GetDirection");
    hks_pushnamedcclosure(L, lGetPlots, 0, "lGetPlots", 0);
    lua_setfield(L, t, "GetPlots");
}

// Linux XP2 RVA 0x2cc5d10
int32 IMapFeature::lGetType(lua_State* L) {
    lua_pushinteger(L, int(GetInstance(L, 1, true)->GetFeature().GetType()));
    return 1;
}

// Linux XP2 RVA 0x2cc5d60
int32 IMapFeature::lGetDirection(lua_State* L) {
    lua_pushinteger(L, int(GetInstance(L, 1, true)->GetFeature().GetDirection()));
    return 1;
}

// Linux XP2 RVA 0x2cc5db0
int32 IMapFeature::lGetPlots(lua_State* L) {
    auto* view = GetInstance(L, 1, true);
    if (const auto* layout = view->GetFeature().GetLayout()) {
        lua_createtable(L, int(layout->GetPlots().size()), 0);
        int index = 1;
        for (auto plot : layout->GetPlots()) {
            lua_pushinteger(L, plot);
            lua_rawseti(L, -2, index++);
        }
    } else {
        lua_createtable(L, 1, 0);
        lua_pushinteger(L, view->GetIndex());
        lua_rawseti(L, -2, 1);
    }
    return 1;
}

} // namespace GameCore::Lua
