#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitArchaeology.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.inl"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceOwner.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27afd60
void IUnitArchaeology::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IUnitArchaeology.cpp"),
            27, 51, 0) IUnitArchaeology());
    }
}

// Linux XP2 RVA 0x27afde0
void IUnitArchaeology::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetUnit, 0, "lGetUnit", 0);
    lua_setfield(L, t, "GetUnit");
    hks_pushnamedcclosure(L, lGetActivationHighlightPlots, 0, "lGetActivationHighlightPlots", 0);
    lua_setfield(L, t, "GetActivationHighlightPlots");
    hks_pushnamedcclosure(L, lGetAreaHighlightPlots, 0, "lGetAreaHighlightPlots", 0);
    lua_setfield(L, t, "GetAreaHighlightPlots");
    hks_pushnamedcclosure(L, lGetArtifactIndex, 0, "lGetArtifactIndex", 0);
    lua_setfield(L, t, "GetArtifactIndex");
    hks_pushnamedcclosure(L, lGetGreatWorkIndex, 0, "lGetGreatWorkIndex", 0);
    lua_setfield(L, t, "GetGreatWorkIndex");
    hks_pushnamedcclosure(L, lGetHomeCityID, 0, "lGetHomeCityID", 0);
    lua_setfield(L, t, "GetHomeCityID");
    hks_pushnamedcclosure(L, lGetHomeBuilding, 0, "lGetHomeBuilding", 0);
    lua_setfield(L, t, "GetHomeBuilding");
}

// Linux XP2 RVA 0x27aff30
int32 IUnitArchaeology::lGetUnit(lua_State* L) {
    IUnit::Push(L, GetInstance(L, 1, true)->GetUnit());
    return 1;
}

// Linux XP2 RVA 0x27aff60
int32 IUnitArchaeology::lGetActivationHighlightPlots(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    const int range = luaL_optinteger(L, 2, -1);
    Unit::PlotList plots;
    unit->GetActivationPlots(plots, range);
    if (plots.size() != 0) {
        lua_createtable(L, plots.size(), 0);
        for (int i = 0; i < static_cast<int>(plots.size()); ++i) {
            lua_pushinteger(L, plots[i].plotIndex);
            lua_rawseti(L, -2, i + 1);
        }
    }
    return 1;
}

// Linux XP2 RVA 0x27b0050
int32 IUnitArchaeology::lGetAreaHighlightPlots(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    Unit::PlotList plots;
    unit->GetAreaHighlightPlots(plots);
    if (plots.size() != 0) {
        lua_createtable(L, plots.size(), 0);
        for (int i = 0; i < static_cast<int>(plots.size()); ++i) {
            lua_pushinteger(L, plots[i].plotIndex);
            lua_rawseti(L, -2, i + 1);
        }
    }
    return 1;
}

// Linux XP2 RVA 0x27afdd0
void IUnitArchaeology::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
