#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDistrict.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/Lua/Details/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/Lua_MethodWrapper.inl"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceOwner.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/XP2/Cache/ReflectedIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_District_Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDistrict.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IUnit.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/DistrictID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"

namespace GameCore { extern YieldTypes YIELD_FAITH; }

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2781610
void IDistrict::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27815a0
void IDistrict::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IDistrict.cpp"),
            32, 51, 0) IDistrict());
    }
}

// Linux XP2 RVA 0x2781620
void IDistrict::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetX, 0, "lGetX", 0);
    lua_setfield(L, t, "GetX");
    hks_pushnamedcclosure(L, lGetY, 0, "lGetY", 0);
    lua_setfield(L, t, "GetY");
    hks_pushnamedcclosure(L, lGetLocation, 0, "lGetLocation", 0);
    lua_setfield(L, t, "GetLocation");
    hks_pushnamedcclosure(L, lGetID, 0, "lGetID", 0);
    lua_setfield(L, t, "GetID");
    hks_pushnamedcclosure(L, lIsComplete, 0, "lIsComplete", 0);
    lua_setfield(L, t, "IsComplete");
    hks_pushnamedcclosure(L, lIsPillaged, 0, "lIsPillaged", 0);
    lua_setfield(L, t, "IsPillaged");
    hks_pushnamedcclosure(L, lGetOwner, 0, "lGetOwner", 0);
    lua_setfield(L, t, "GetOwner");
    hks_pushnamedcclosure(L, lGetCity, 0, "lGetCity", 0);
    lua_setfield(L, t, "GetCity");
    hks_pushnamedcclosure(L, lGetType, 0, "lGetType", 0);
    lua_setfield(L, t, "GetType");
    hks_pushnamedcclosure(L, lGetDamage, 0, "lGetDamage", 0);
    lua_setfield(L, t, "GetDamage");
    hks_pushnamedcclosure(L, lGetMaxDamage, 0, "lGetMaxDamage", 0);
    lua_setfield(L, t, "GetMaxDamage");
    hks_pushnamedcclosure(L, lGetBaseDefenseStrength, 0, "lGetBaseDefenseStrength", 0);
    lua_setfield(L, t, "GetBaseDefenseStrength");
    hks_pushnamedcclosure(L, lGetDefenseStrength, 0, "lGetDefenseStrength", 0);
    lua_setfield(L, t, "GetDefenseStrength");
    hks_pushnamedcclosure(L, lGetAttackStrength, 0, "lGetAttackStrength", 0);
    lua_setfield(L, t, "GetAttackStrength");
    hks_pushnamedcclosure(L, lCanAttack, 0, "lCanAttack", 0);
    lua_setfield(L, t, "CanAttack");
    hks_pushnamedcclosure(L, lGetYield, 0, "lGetYield", 0);
    lua_setfield(L, t, "GetYield");
    hks_pushnamedcclosure(L, lGetAdjacencyYield, 0, "lGetAdjacencyYield", 0);
    lua_setfield(L, t, "GetAdjacencyYield");
    hks_pushnamedcclosure(L, lGetComponentID, 0, "lGetComponentID", 0);
    lua_setfield(L, t, "GetComponentID");
    hks_pushnamedcclosure(L, lGetAirUnitCount, 0, "lGetAirUnitCount", 0);
    lua_setfield(L, t, "GetAirUnitCount");
    hks_pushnamedcclosure(L, lGetAirUnits, 0, "lGetAirUnits", 0);
    lua_setfield(L, t, "GetAirUnits");
    hks_pushnamedcclosure(L, lGetAirSlots, 0, "lGetAirSlots", 0);
    lua_setfield(L, t, "GetAirSlots");
    hks_pushnamedcclosure(L, lGetReligionHealRate, 0, "lGetReligionHealRate", 0);
    lua_setfield(L, t, "GetReligionHealRate");
    hks_pushnamedcclosure(L, lGetExtraRegionalRange, 0, "lGetExtraRegionalRange", 0);
    lua_setfield(L, t, "GetExtraRegionalRange");
    hks_pushnamedcclosure(L, lGetExtraRegionalEntertainment, 0, "lGetExtraRegionalEntertainment", 0);
    lua_setfield(L, t, "GetExtraRegionalEntertainment");
    hks_pushnamedcclosure(L, lIsUnderSiege, 0, "lIsUnderSiege", 0);
    lua_setfield(L, t, "IsUnderSiege");
}

// Linux XP2 RVA 0x2781a80
int32 IDistrict::lGetLocation(lua_State* L) {
    ::Lua::Details::Push(L, GetInstance(L, 1, true)->GetLocation());
    return 1;
}

// Linux XP2 RVA 0x2781ac0
int32 IDistrict::lGetCity(lua_State* L) {
    if (auto* district = GetInstance(L, 1, true)) {
        ICity::Push(L, const_cast<City::Instance*>(City::Manager::GetCity(district->GetCityID())));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2781b20
int32 IDistrict::lGetComponentID(lua_State* L) {
    ::Lua::Details::Push(L, GetInstance(L, 1, true)->GetComponentID());
    return 1;
}

// Linux XP2 RVA 0x2781b60
int32 IDistrict::lGetAirUnits(lua_State* L) {
    ::Types::Vector<GameCore::Player::ComponentID, ::Types::LinearAlloc::Default<1, 0>> unitIDs;
    ::Types::Vector<const Unit::Instance*, ::Types::LinearAlloc::Default<1, 0>> units;
    auto* district = GetInstance(L, 1, true);
    if (district) {
        district->GetAirUnits(unitIDs);
        for (auto it = unitIDs.begin(); it != unitIDs.end(); ++it) {
            if (it->IsValid()) {
                const auto& player = Context::GetPlayer(it->GetOwner());
                if (auto* unit = player.GetUnits().Find(it->GetID())) units.push_back(unit);
            }
        }
    }
    lua_pushboolean(L, units.size() != 0);
    lua_createtable(L, units.size(), 0);
    int index = 1;
    for (auto it = units.begin(); it != units.end(); ++it) {
        IUnit::Push(L, const_cast<Unit::Instance*>(*it));
        lua_rawseti(L, -2, index++);
    }
    return 2;
}

// Linux XP2 RVA 0x2781d10
int32 IDistrict::lGetReligionHealRate(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetYieldIncludingBuildings(GameCore::YIELD_FAITH));
    return 1;
}

// Linux XP2 RVA 0x2781d70
inline int32 IDistrict::lGetX(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetX); }

// Linux XP2 RVA 0x2781d80
inline int32 IDistrict::lGetY(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetY); }

// Linux XP2 RVA 0x2781d90
inline int32 IDistrict::lGetID(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetID); }

// Linux XP2 RVA 0x2781da0
inline int32 IDistrict::lIsComplete(lua_State* L) { return BasicLuaMethod(L, &District::Instance::IsComplete); }

// Linux XP2 RVA 0x2781db0
inline int32 IDistrict::lIsPillaged(lua_State* L) { return BasicLuaMethod(L, &District::Instance::IsPillaged); }

// Linux XP2 RVA 0x2781dc0
inline int32 IDistrict::lGetOwner(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetOwner); }

// Linux XP2 RVA 0x2781dd0
inline int32 IDistrict::lGetType(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetType); }

// Linux XP2 RVA 0x2781de0
inline int32 IDistrict::lGetDamage(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetDamage); }

// Linux XP2 RVA 0x2781df0
inline int32 IDistrict::lGetMaxDamage(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetMaxDamage); }

// Linux XP2 RVA 0x2781e00
inline int32 IDistrict::lGetBaseDefenseStrength(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetBaseDefenseStrength); }

// Linux XP2 RVA 0x2781e10
inline int32 IDistrict::lGetDefenseStrength(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetDefenseStrength); }

// Linux XP2 RVA 0x2781e20
inline int32 IDistrict::lGetAttackStrength(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetAttackStrength); }

// Linux XP2 RVA 0x2781e30
inline int32 IDistrict::lCanAttack(lua_State* L) { return BasicLuaMethod(L, &District::Instance::CanAttack); }

// Linux XP2 RVA 0x2781e40
inline int32 IDistrict::lGetYield(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetYield); }

// Linux XP2 RVA 0x2781e50
inline int32 IDistrict::lGetAdjacencyYield(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetAdjacencyYield); }

// Linux XP2 RVA 0x2781e60
inline int32 IDistrict::lGetAirUnitCount(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetAirUnitCount); }

// Linux XP2 RVA 0x2781e70
inline int32 IDistrict::lGetAirSlots(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetAirSlots); }

// Linux XP2 RVA 0x2781e80
inline int32 IDistrict::lGetExtraRegionalRange(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetExtraRegionalRange); }

// Linux XP2 RVA 0x2781e90
inline int32 IDistrict::lGetExtraRegionalEntertainment(lua_State* L) { return BasicLuaMethod(L, &District::Instance::GetExtraRegionalEntertainment); }

// Linux XP2 RVA 0x2781ea0
inline int32 IDistrict::lIsUnderSiege(lua_State* L) { return BasicLuaMethod(L, &District::Instance::IsUnderSiege); }

} // namespace GameCore::Cache::Lua
