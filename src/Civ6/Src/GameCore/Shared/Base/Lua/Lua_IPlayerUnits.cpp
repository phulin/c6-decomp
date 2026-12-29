#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IPlayerUnits.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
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
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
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
