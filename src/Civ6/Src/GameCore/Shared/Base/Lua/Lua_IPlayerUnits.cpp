#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerUnits.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnit.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/InitializationParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cde050
void IPlayerUnits::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lMembersAux, 0, "lMembersAux", 0);
    hks_pushnamedcclosure(L, lMembers, 1, "lMembers", 0);
    lua_setfield(L, t, "Members");
    hks_pushnamedcclosure(L, lGetCount, 0, "lGetCount", 0);
    lua_setfield(L, t, "GetCount");
    hks_pushnamedcclosure(L, lFindID, 0, "lFindID", 0);
    lua_setfield(L, t, "FindID");
    hks_pushnamedcclosure(L, lCreate, 0, "lCreate", 0);
    lua_setfield(L, t, "Create");
    hks_pushnamedcclosure(L, lDestroy, 0, "lDestroy", 0);
    lua_setfield(L, t, "Destroy");
    hks_pushnamedcclosure(L, lIsBuildDisabled, 0, "lIsBuildDisabled", 0);
    lua_setfield(L, t, "IsBuildDisabled");
    hks_pushnamedcclosure(L, lSetBuildDisabled, 0, "lSetBuildDisabled", 0);
    lua_setfield(L, t, "SetBuildDisabled");
    hks_pushnamedcclosure(L, lRecomputeCost, 0, "lRecomputeCost", 0);
    lua_setfield(L, t, "RecomputeCost");
    hks_pushnamedcclosure(L, lRecomputeAllCosts, 0, "lRecomputeAllCosts", 0);
    lua_setfield(L, t, "RecomputeAllCosts");
}

// Linux XP2 RVA 0x2cde2a0
int32 IPlayerUnits::lMembers(lua_State* L) {
    lua_pushvalue(L, -10003);
    lua_pushvalue(L, 1);
    lua_pushinteger(L, 0);
    return 3;
}

// Linux XP2 RVA 0x2cde210
int32 IPlayerUnits::lMembersAux(lua_State* L) {
    auto* collection = GetInstance(L, 1, true);
    int index = lua_tointeger(L, 2);
    const auto* member = index ? collection->GetList().NextIndex(&index) : collection->GetList().BeginIndex(&index);
    if (member) {
        lua_pushinteger(L, index);
        IUnit::Push(L, const_cast<Unit::Instance*>(member));
        return 2;
    }
    return 0;
}

// Linux XP2 RVA 0x2cde2d0
int32 IPlayerUnits::lGetCount(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetList().Size());
    return 1;
}

// Linux XP2 RVA 0x2cde310
int32 IPlayerUnits::lFindID(lua_State* L) {
    auto* instance = GetInstance(L, 1, true);
    IUnit::Push(L, instance->Find(uint(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2cde360
int32 IPlayerUnits::lCreate(lua_State* L) {
    auto* pkInstance = GetInstance(L, 1, true);
    const UnitTypes eUnitType = static_cast<UnitTypes>(lua_tointeger(L, 2));
    const int iPlotX = luaL_optinteger(L, 3, -1);
    const int iPlotY = luaL_optinteger(L, 4, -1);
    if (eUnitType == UnitTypes(-1) ||
        static_cast<uint32>(eUnitType) >= Definitions::GetUnitDefinitions().GetCount()) {
        IUnit::Push(L, nullptr);
        return 1;
    }

    Unit::InitializationParameters kParameters;
    kParameters.m_eUnitTypeHash =
        Definitions::GetUnitDefinitions().At(static_cast<uint32>(eUnitType))->GetTypeHash();
    Unit::Instance* pkUnit;
    if (iPlotX >= 0 && iPlotY >= 0)
        pkUnit = pkInstance->Create(kParameters, iPlotX, iPlotY, nullptr);
    else
        pkUnit = pkInstance->Create(kParameters);
    IUnit::Push(L, pkUnit);
    return 1;
}

// Linux XP2 RVA 0x2cde440
int32 IPlayerUnits::lDestroy(lua_State* L) {
    auto* collection = GetInstance(L, 1, true);
    if (auto* member = IUnit::GetInstance(L, 2, true))
        collection->Destroy(member);
    return 0;
}

// Linux XP2 RVA 0x2cde490
void IPlayerUnits::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
