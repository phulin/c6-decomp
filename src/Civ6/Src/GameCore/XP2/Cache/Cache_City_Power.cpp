#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x271c9f0
void Power::Fill(const GameCore::City::Power * pkPower, Values & kValues) {
    kValues.m_kVariants.m_xFreePower = pkPower->GetFreePower();
    kValues.m_kVariants.m_xTemporaryPower = pkPower->GetTemporaryPower();
    kValues.m_kVariants.m_xRequiredPower = pkPower->GetRequiredPower();
    kValues.m_kVariants.m_bFullyPowered = pkPower->IsFullyPowered();
    kValues.m_kVariants.m_bFullyPoweredByActiveProject = pkPower->IsFullyPoweredByActiveProject();

    kValues.m_vFreePowerSources.clear();
    for (const auto & kSource : pkPower->GetFreePowerSources()) {
        if (!(kSource.m_xAmount > FixedPoint(0))) continue;
        GameCore::CityPower::Reflection::FreePowerSource1 kValue;
        kValue.m_xAmount = kSource.m_xAmount;
        kValue.m_eSource = kSource.m_eSource;
        kValue.m_iNumUniqueSources = kSource.m_iNumUniqueSources;
        kValue.m_kLocation = kSource.m_kLocation;
        kValues.m_vFreePowerSources.push_back(kValue);
    }

    kValues.m_vTemporaryPowerSources.clear();
    for (const auto & kSource : pkPower->GetTemporaryPowerSources()) {
        if (!(kSource.m_xAmount > FixedPoint(0))) continue;
        GameCore::CityPower::Reflection::TemporaryPowerSource1 kValue;
        kValue.m_xAmount = kSource.m_xAmount;
        kValue.m_eSource = kSource.m_eSource;
        kValue.m_kFromCity = kSource.m_kFromCity;
        kValues.m_vTemporaryPowerSources.push_back(kValue);
    }

    kValues.m_vRequiredPowerSources.clear();
    for (const auto & kSource : pkPower->GetRequiredPowerSources()) {
        if (!(kSource.m_xAmount > FixedPoint(0))) continue;
        GameCore::CityPower::Reflection::RequiredPowerSource1 kValue;
        kValue.m_xAmount = kSource.m_xAmount;
        kValue.m_eBuildingSource = kSource.m_eBuildingSource;
        kValue.m_eProjectSource = kSource.m_eProjectSource;
        kValues.m_vRequiredPowerSources.push_back(kValue);
    }

    kValues.m_vGeneratedPowerSources.clear();
    for (const auto & kSource : pkPower->GetGeneratedPowerSources()) {
        if (!(kSource.m_xAmount > FixedPoint(0))) continue;
        GameCore::CityPower::Reflection::GeneratedPowerSource1 kValue;
        kValue.m_xAmount = kSource.m_xAmount;
        kValue.m_eSource = kSource.m_eSource;
        kValue.m_xSourceConsumed = kSource.m_xSourceConsumed;
        kValue.m_kToCity = kSource.m_kToCity;
        kValue.m_kLocation = kSource.m_kLocation;
        kValues.m_vGeneratedPowerSources.push_back(kValue);
    }
}

// Linux XP2 RVA 0x271c9d0
Power::Power(GameCore::Cache::City::Instance * parent)
    : m_pkParent(parent) {}

// Linux XP2 RVA 0x271d0d0
void Power::Update(const GameCore::Cache::City::EventStream::Entry & kEventData) {
    if (kEventData.m_kPower.m_eCommand == EventStream::Command::UPDATE)
        m_kValues = kEventData.m_kPower.m_kValues;
}

// Linux XP2 RVA 0x271c9e0
void Power::Initialize(const GameCore::City::Power * pkPower, bool bInitializeChildObjects) {
    Fill(pkPower, m_kValues);
}

// Linux XP2 RVA 0x271cce0
void Power::Update(const GameCore::City::Power * pkPower, bool bUpdateChildObjects, bool bSyncCheck) {
    if (bSyncCheck) Check(pkPower, m_kValues);
    Fill(pkPower, m_kValues);
}

// Linux XP2 RVA 0x271cd60
GameCore::FixedPoint Power::CountFreePowerBySource(GameCore::FreePowerSourceTypes eSource) const {
    if (static_cast<int>(eSource) == -1) return FixedPoint(0);
    FixedPoint total(0);
    for (const auto& row : m_kValues.m_vFreePowerSources)
        if (row.m_eSource == eSource) total += row.m_xAmount;
    return total;
}

// Linux XP2 RVA 0x271ce00
uint Power::CountFreePowerByPlots(GameCore::Cache::City::Power::FreePowerSourceFixedList & vFreePowerPlots) const {
    vFreePowerPlots.clear();
    for (const auto& row : m_kValues.m_vFreePowerSources) {
        if (!row.m_kLocation.IsValid() || !(row.m_xAmount > FixedPoint(0))) continue;
        const auto found = eastl::find_if(vFreePowerPlots.begin(), vFreePowerPlots.end(), [row](const GameCore::CityPower::Reflection::FreePowerSource1& item) {
            return item.m_kLocation == row.m_kLocation;
        });
        if (found == nullptr || found == vFreePowerPlots.end()) {
            static_cast<FreePowerSourceFixedList::base_type&>(vFreePowerPlots).push_back(row);
        } else {
            found->m_xAmount += row.m_xAmount;
            found->m_iNumUniqueSources = static_cast<int>(static_cast<uint>(found->m_iNumUniqueSources) + row.m_iNumUniqueSources);
        }
    }
    return static_cast<unsigned int>(vFreePowerPlots.size());
}

// Linux XP2 RVA 0x271cf60
uint Power::CountGeneratedPowerByPlots(GameCore::Cache::City::Power::GeneratedPowerSourceFixedList & vGeneratedPowerPlots) const {
    vGeneratedPowerPlots.clear();
    for (const auto& row : m_kValues.m_vGeneratedPowerSources) {
        if (!row.m_kLocation.IsValid() || !(row.m_xAmount > FixedPoint(0))) continue;
        const auto found = eastl::find_if(vGeneratedPowerPlots.begin(), vGeneratedPowerPlots.end(), [row](const GameCore::CityPower::Reflection::GeneratedPowerSource1& item) {
            return item.m_kLocation == row.m_kLocation && item.m_eSource == row.m_eSource;
        });
        if (found == nullptr || found == vGeneratedPowerPlots.end()) {
            static_cast<GeneratedPowerSourceFixedList::base_type&>(vGeneratedPowerPlots).push_back(row);
        } else {
            found->m_xAmount += row.m_xAmount;
            found->m_xSourceConsumed += row.m_xSourceConsumed;
        }
    }
    return static_cast<unsigned int>(vGeneratedPowerPlots.size());
}

// Linux XP2 RVA 0x271cd10
void Power::Check(const GameCore::City::Power * pkPower, const GameCore::Cache::City::Power::Values & kValues) {
    Values scratch;
    Fill(pkPower, scratch);
}

} // namespace GameCore::Cache::City
