#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnitExperience.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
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

// Linux XP2 RVA 0x27b04f0
void IUnitExperience::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IUnitExperience.cpp"),
            26, 51, 0) IUnitExperience());
    }
}

// Linux XP2 RVA 0x27b0570
void IUnitExperience::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetUnit, 0, "lGetUnit", 0);
    lua_setfield(L, t, "GetUnit");
    hks_pushnamedcclosure(L, lGetExperiencePoints, 0, "lGetExperiencePoints", 0);
    lua_setfield(L, t, "GetExperiencePoints");
    hks_pushnamedcclosure(L, lGetExperienceForNextLevel, 0, "lGetExperienceForNextLevel", 0);
    lua_setfield(L, t, "GetExperienceForNextLevel");
    hks_pushnamedcclosure(L, lGetLevel, 0, "lGetLevel", 0);
    lua_setfield(L, t, "GetLevel");
    hks_pushnamedcclosure(L, lHasPromotion, 0, "lHasPromotion", 0);
    lua_setfield(L, t, "HasPromotion");
    hks_pushnamedcclosure(L, lGetPromotions, 0, "lGetPromotions", 0);
    lua_setfield(L, t, "GetPromotions");
    hks_pushnamedcclosure(L, lGetVeteranName, 0, "lGetVeteranName", 0);
    lua_setfield(L, t, "GetVeteranName");
}

// Linux XP2 RVA 0x27b06c0
int32 IUnitExperience::lGetUnit(lua_State* L) {
    IUnit::Push(L, GetInstance(L, 1, true)->GetUnit());
    return 1;
}

// Linux XP2 RVA 0x27b06f0
int32 IUnitExperience::lGetExperiencePoints(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetExperiencePoints());
    return 1;
}

// Linux XP2 RVA 0x27b0720
int32 IUnitExperience::lGetExperienceForNextLevel(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetExperienceForNextLevel());
    return 1;
}

// Linux XP2 RVA 0x27b0750
int32 IUnitExperience::lGetLevel(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetLevel());
    return 1;
}

// Linux XP2 RVA 0x27b0780
int32 IUnitExperience::lHasPromotion(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    lua_pushboolean(L, unit->HasPromotion(static_cast<UnitPromotionTypes>(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x27b07d0
int32 IUnitExperience::lGetPromotions(lua_State* L) {
    auto* unit = GetInstance(L, 1, true);
    ::Types::Vector<UnitPromotionTypes, ::Types::LinearAlloc::Default<1, 0>> values;
    unit->GetPromotions(values);
    lua_createtable(L, values.size(), 0);
    int index = 1;
    for (auto value : values) {
        lua_pushinteger(L, static_cast<int>(value));
        lua_rawseti(L, -2, index++);
    }
    return 1;
}

// Linux XP2 RVA 0x27b08a0
int32 IUnitExperience::lGetVeteranName(lua_State* L) {
    lua_pushstring(L, GetInstance(L, 1, true)->GetVeteranName());
    return 1;
}

// Linux XP2 RVA 0x27b0560
void IUnitExperience::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
