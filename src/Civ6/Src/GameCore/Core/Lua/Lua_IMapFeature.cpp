#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapFeature.h"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.parts/FeatureLayout.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"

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

// Linux XP2 RVA 0x2cc5ec0
void IMapFeature::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
