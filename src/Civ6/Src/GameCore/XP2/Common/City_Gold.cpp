#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.parts/Terrain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 11;

// Linux XP2 RVA 0x2887340
OStream& operator<<(OStream& stream, const GameCore::City::Gold& value) {
    stream << CurrentVersion;
    stream << value.m_iPlotCostModifier;
    WriteIndexHashArray(stream, value.m_aiUnitCostModifier.data(),
                        GameCore::Definitions::GetUnitDefinitions());
    WriteIndexHashArray(stream, value.m_aiBuildingCostModifier.data(),
                        GameCore::Definitions::GetBuildingDefinitions());
    WriteIndexHashArray(stream, value.m_aiDistrictCostModifier.data(),
                        GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexHashArray(stream, value.m_aiPlotCostTerrainModifier.data(),
                        GameCore::Definitions::GetTerrainDefinitions());
    stream << value.m_iSiphonedGold;
    WriteIndexHashArray(stream, value.m_aiBuildingFaithPurchaseEnabled.data(),
                        GameCore::Definitions::GetBuildingDefinitions());
    WriteIndexHashArray(stream, value.m_aiUnitFaithPurchaseEnabled.data(),
                        GameCore::Definitions::GetUnitDefinitions());
    stream << value.m_bCanPurchaseDistricts;
    stream << value.m_iGoldFromCitizens;
    return stream;
}

// Linux XP2 RVA 0x2887460
IStream& operator>>(IStream& stream, GameCore::City::Gold& value) {
    int version;
    stream >> version;
    stream >> value.m_iPlotCostModifier;

    if (version <= 5) {
        ReadVersioned(stream, value.m_aiUnitCostModifier, version, 3, value.m_aiUnitCostModifier);
        ReadVersioned(stream, value.m_aiBuildingCostModifier, version, 5, value.m_aiBuildingCostModifier);
    }

    value.m_aiUnitCostModifier.resize(GameCore::Definitions::GetUnitDefinitions().GetCount(), 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiUnitCostModifier.data(),
                                GameCore::Definitions::GetUnitDefinitions(), version, 6, 0);
    value.m_aiBuildingCostModifier.resize(GameCore::Definitions::GetBuildingDefinitions().GetCount(), 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiBuildingCostModifier.data(),
                                GameCore::Definitions::GetBuildingDefinitions(), version, 6, 0);
    value.m_aiDistrictCostModifier.resize(GameCore::Definitions::GetDistrictDefinitions().GetCount(), 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiDistrictCostModifier.data(),
                                GameCore::Definitions::GetDistrictDefinitions(), version, 9, 0);
    value.m_aiPlotCostTerrainModifier.resize(GameCore::Definitions::GetTerrainDefinitions().GetCount(), 0);
    ReadIndexHashArrayVersioned(stream, value.m_aiPlotCostTerrainModifier.data(),
                                GameCore::Definitions::GetTerrainDefinitions(), version, 10, 0);

    ReadVersioned(stream, value.m_iSiphonedGold, version, 2, 0);

    if (version <= 10) {
        ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>> buildingFaith;
        ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>> unitFaith;
        if (version <= 5) {
            ReadVersioned(stream, buildingFaith, version, 4, buildingFaith);
            ReadVersioned(stream, unitFaith, version, 4, unitFaith);
        }
        buildingFaith.resize(GameCore::Definitions::GetBuildingDefinitions().GetCount(), false);
        ReadIndexHashArrayVersioned(stream, buildingFaith.data(),
                                    GameCore::Definitions::GetBuildingDefinitions(), version, 6, false);
        unitFaith.resize(GameCore::Definitions::GetUnitDefinitions().GetCount(), false);
        ReadIndexHashArrayVersioned(stream, unitFaith.data(),
                                    GameCore::Definitions::GetUnitDefinitions(), version, 6, false);
    } else {
        value.m_aiBuildingFaithPurchaseEnabled.resize(
            GameCore::Definitions::GetBuildingDefinitions().GetCount(), 0);
        ReadIndexHashArrayVersioned(stream, value.m_aiBuildingFaithPurchaseEnabled.data(),
                                    GameCore::Definitions::GetBuildingDefinitions(), version, 11, 0);
        value.m_aiUnitFaithPurchaseEnabled.resize(GameCore::Definitions::GetUnitDefinitions().GetCount(), 0);
        ReadIndexHashArrayVersioned(stream, value.m_aiUnitFaithPurchaseEnabled.data(),
                                    GameCore::Definitions::GetUnitDefinitions(), version, 11, 0);
    }

    ReadVersioned(stream, value.m_bCanPurchaseDistricts, version, 7, false);
    ReadVersioned(stream, value.m_iGoldFromCitizens, version, 8, false);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EraParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/DistrictPopulationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TreasuryParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersGoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/RiverDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersStrategy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/OuterDefenseCooldown.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/Functions.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/EnvironmentalResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ConductRaid.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WallAttack.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WMDBlastResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/DamageReduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ForceRetreat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperationEnd.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscape.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscaping.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.inl"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.parts/CivilizationLevel.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/LayeredPlotCoord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"

#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_CityCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivilizationLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Placement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore { extern YieldTypes YIELD_GOLD, YIELD_PRODUCTION; }

namespace GameCore::City {

// Linux XP2 RVA 0x2887a50
void Gold::Initialize(Instance* pCity) {
    {
        ParentPtr<Instance> city(pCity);
        m_pCity = city;
    }
    m_iGoldFromCitizens = 0;
    m_bCanPurchaseDistricts = false;
    m_iPlotCostModifier = m_iSiphonedGold = 0;

    const uint unitCount = Definitions::GetUnitDefinitions().GetCount();
    const uint buildingCount = Definitions::GetBuildingDefinitions().GetCount();
    const uint terrainCount = Definitions::GetTerrainDefinitions().GetCount();
    const uint districtCount = Definitions::GetDistrictDefinitions().GetCount();
    m_aiUnitCostModifier.clear();
    m_aiUnitCostModifier.resize(unitCount, 0);
    m_aiBuildingCostModifier.clear();
    m_aiBuildingCostModifier.resize(buildingCount, 0);
    m_aiDistrictCostModifier.clear();
    m_aiDistrictCostModifier.resize(districtCount, 0);
    m_aiPlotCostTerrainModifier.clear();
    m_aiPlotCostTerrainModifier.resize(terrainCount, 0);
    m_aiBuildingFaithPurchaseEnabled.clear();
    m_aiBuildingFaithPurchaseEnabled.resize(buildingCount, 0);
    m_aiUnitFaithPurchaseEnabled.clear();
    m_aiUnitFaithPurchaseEnabled.resize(unitCount, 0);
}

// Linux XP2 RVA 0x28887b0
int Gold::GetPurchaseCostByHash(GameCore::YieldTypes ePurchaseYield,
    GameCore::HashID itemHash, GameCore::MilitaryFormationTypes eMilitaryFormation) const {
    // Linux XP2 RVA 0x28891d0
    const auto matchesBuilding = [&itemHash](const Definition::Building* building) {
        return building->GetTypeHash() == itemHash;
    };
    const auto building = std::find_if(Definitions::GetBuildingDefinitions().begin(), Definitions::GetBuildingDefinitions().end(), matchesBuilding);
    if (building != Definitions::GetBuildingDefinitions().end())
        return GetBuildingPurchaseCost(ePurchaseYield,
            GameCore::BuildingTypes((*building)->GetCollectionIndex()));

    const auto& units = Definitions::GetUnitDefinitions();
    // Linux XP2 RVA 0x2889200
    const auto matchesUnit = [&itemHash](const Definition::Unit* unit) {
        return unit->GetTypeHash() == itemHash;
    };
    const auto unit = std::find_if(units.begin(), units.end(), matchesUnit);
    if (unit != units.end())
        return GetUnitPurchaseCost(ePurchaseYield, GameCore::UnitTypes((*unit)->GetCollectionIndex()),
            eMilitaryFormation);

    // Linux XP2 RVA 0x2889230
    const auto matchesDistrict = [&itemHash](const Definition::District* district) {
        return district->GetTypeHash() == itemHash;
    };
    const auto district = std::find_if(Definitions::GetDistrictDefinitions().begin(), Definitions::GetDistrictDefinitions().end(), matchesDistrict);
    if (district != Definitions::GetDistrictDefinitions().end())
        return GetDistrictPurchaseCost(ePurchaseYield,
            GameCore::DistrictTypes((*district)->GetCollectionIndex()));
    return 0;
}

// Linux XP2 RVA 0x2888930
::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> Gold::GetPurchasablePlots() const {
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>> plots;
    for (int index = 0; index < CityHexspace::GetNumPlots(); ++index) {
        if (index == 0) continue;
        const auto* map = Context::Globals::GetMap();
        const auto* plot = CityHexspace::GetPlotFromCityIndex(m_pCity.get(), index);
        if (!map || !plot) continue;

        bool found = false;
        const auto cityID = GetCity().GetComponentID();
        map->IterateRing(plot, 1, [&found, &cityID](const Map::Plot::Instance* neighbor) {
            if (neighbor && neighbor->GetCityAttributes().GetOwningCity() == cityID) found = true;
        });
        if (!found) continue;

        if (GetPlotPurchaseCost(plot->GetLocation(), false) <= 0) continue;
        unsigned int plotIndex = plot->GetIndex();
        plots.push_back(static_cast<unsigned int&&>(plotIndex));
    }
    return plots;
}

// Linux XP2 RVA 0x2888a90
bool Gold::CanPurchasePlots(GameCore::City::Commands::ResultsType* pkResults) const {
    if (!(m_pCity != nullptr)) return false;
    const auto owner = GetCity().GetOwner();
    const auto level = Context::Globals::GetPlayer(owner).GetLevel();
    const auto* civilizationLevel = Definitions::GetCivilizationLevelDefinitions().Find(static_cast<uint>(level));
    if (!civilizationLevel) return false;
    if (civilizationLevel->IsCanAnnexTilesWithGold()) {
        auto plots = GetPurchasablePlots();
        if (plots.size() > 0) {
            if (pkResults) pkResults->SetVariant(0x7341ab55u, &plots.front(), plots.size());
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2888fc0
bool Gold::CanPlaceUnitByHash(GameCore::HashID hID) const {
    const auto& units = Definitions::GetUnitDefinitions();
    // Linux XP2 RVA 0x2889380
    const auto matches = [&hID](const Definition::Unit* unit) {
        return unit->GetTypeHash() == hID.ID;
    };
    const auto unit = std::find_if(units.begin(), units.end(), matches);
    if (unit != units.end()) return CanPlaceUnit(GameCore::UnitTypes((*unit)->GetCollectionIndex()));
    return false;
}

// Linux XP2 RVA 0x2888e90
bool Gold::CanPlaceAtLocation(GameCore::UnitTypes eUnit,
    const GameCore::PlotCoord& kLocation) const {
    const auto* map = Context::Globals::GetMap();
    const uint layer = Rules::Placement::GetInstance().GetDefaultMapLayer(eUnit);
    const auto& residentIDs = map->GetUnits().GetUnits(kLocation, layer);
    const auto* unit = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
    const auto eDomain = Definition::Utility::NameToDomainType(unit->GetDomainHash());
    if (eDomain == DomainTypes::DOMAIN_SEA) {
        const auto& cityLocation = GetCity().GetPlot()->GetLocation();
        if (cityLocation == kLocation && !GetCity().CanBuildUnitsOfDomain(DomainTypes::DOMAIN_SEA))
            return false;
    }

    const auto& manager = Unit::Manager::Get();
    for (auto resident = residentIDs.begin(); resident != residentIDs.end(); ++resident) {
        const auto eLocationUnit = Unit::CManager::GetUnit(*resident)->GetType();
        if (manager.AreTheSameType(eUnit, eLocationUnit)) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2888bb0
bool Gold::CanPlaceUnit(GameCore::UnitTypes eUnit) const {
    bool bCanPlace = false;
    if (m_pCity.get()) {
        [[maybe_unused]] const auto* pkMap = Context::Globals::GetMap();
        const auto* unit = Definitions::GetUnitDefinitions().At(static_cast<uint>(eUnit));
        if (unit->IsStackable()) {
            bCanPlace = true;
        } else {
            [[maybe_unused]] const uint uiLayerID = Rules::Placement::GetInstance().GetDefaultMapLayer(eUnit);
            const bool bSpawnAtHolySite = unit->IsTrackReligion() ||
                Game::HeroesManager::Get().IsHeroUnitSpawnAtHolySite(eUnit);
            if (bSpawnAtHolySite) {
                GameCore::PlotCoord location;
                const auto& districtDefinitions = Definitions::GetDistrictDefinitions();
                const auto& districts = GetCity().GetDistricts();
                for (auto districtIndex = districts.Begin(); districtIndex != districts.End(); ++districtIndex) {
                    const auto* district = districts.Find(*districtIndex);
                    if (!district || !district->IsComplete() || district->IsPillaged()) continue;
                    if (districts.IsOccupiedByEnemy(district->GetType())) continue;
                    if (!districtDefinitions.At(static_cast<uint>(district->GetType()))->IsAllowsHolyCity()) continue;
                    location = district->GetPlot()->GetLocation();
                }
                if (location.IsValid()) bCanPlace = CanPlaceAtLocation(eUnit, location);
            } else if (unit->GetCombat() > 0) {
                GameCore::PlotCoord location;
                const auto& districts = GetCity().GetDistricts();
                for (auto districtIndex = districts.Begin(); districtIndex != districts.End(); ++districtIndex) {
                    const auto* district = districts.Find(*districtIndex);
                    if (!district || !district->IsComplete() || district->IsPillaged()) continue;
                    const auto type = district->GetType();
                    if (districts.IsOccupiedByEnemy(type)) continue;
                    if (district->GetMilitaryDomain() !=
                        Definition::Utility::NameToDomainType(unit->GetDomainHash())) continue;
                    location = district->GetPlot()->GetLocation();
                    if (location.IsValid() && CanPlaceAtLocation(eUnit, location)) {
                        bCanPlace = true;
                        break;
                    }
                }
            }

            if (!bCanPlace) {
                const auto& cityLocation = GetCity().GetLocation();
                if (cityLocation.IsValid()) bCanPlace = CanPlaceAtLocation(eUnit, cityLocation);
            }
        }
    }
    return bCanPlace;
}

// Linux XP2 RVA 0x2887bc0
int Gold::GetUnitPurchaseCost(GameCore::YieldTypes ePurchaseYield,
    GameCore::UnitTypes eUnit, GameCore::MilitaryFormationTypes eFormation) const {
    const auto& kUnitTypes = Definitions::GetUnitDefinitions();
    const auto* pkUnitDefinition = kUnitTypes.At(static_cast<uint>(eUnit));
    if (!pkUnitDefinition) return 0;

    auto&& r_ = GetCity();
    const auto& kBuildQueue = r_.GetBuildQueue();
    const int iProductionCost = kBuildQueue.GetUnitProductionCost(eUnit, eFormation);
    int iCost = Rules::Economic::Get().CalculatePurchaseCostFromProductionCost(
        iProductionCost, ePurchaseYield);

    int iDiscount = GetUnitCostModifier(eUnit);
    const auto& kBonuses = Player::Bonuses::Get(r_.GetOwner());
    const GameCore::GovernmentBonusTypes eBonus = ePurchaseYield == YIELD_GOLD
        ? GameCore::GovernmentBonusTypes(0x7530bd65u)
        : GameCore::GovernmentBonusTypes(0xc25143f9u);
    iDiscount += kBonuses.GetTotalBonus(eBonus);
    if (iDiscount != 0) {
        iCost = ((100 - iDiscount) * iCost) / 100;
        if (iCost < 1) iCost = 1;
    }

    const auto& kPlayerUnits = Context::Globals::GetPlayer(r_.GetOwner()).GetUnits();
    if (Definition::Utility::NameToFormationClassType(pkUnitDefinition->GetFormationClassHash()) !=
        static_cast<GameCore::FormationClassTypes>(2)) {
        if (kPlayerUnits.GetFavoredProductionYield() == ePurchaseYield) {
            iCost -= (kPlayerUnits.GetFavoredProductionYieldModifier() *
                GameCore::FixedPoint(iCost)).AsInt();
        } else if (kPlayerUnits.GetFavoredProductionYield() == YIELD_PRODUCTION) {
            if (kPlayerUnits.GetFavoredProductionYieldModifier() >= GameCore::FixedPoint(1)) {
                iCost = Rules::Economic::Get().CalculatePurchaseCostFromProductionCost(
                    kPlayerUnits.GetCost(eUnit), ePurchaseYield);
            } else {
                iCost = (GameCore::FixedPoint(iCost) / (GameCore::FixedPoint(1) -
                    kPlayerUnits.GetFavoredProductionYieldModifier())).AsInt();
            }
        }
    }

    const int iDivisor = Context::Globals::GetParameters()->PURCHASE_DIVISOR();
    return iCost - iCost % iDivisor;
}

// Linux XP2 RVA 0x2887e30
int Gold::GetBuildingPurchaseCost(GameCore::YieldTypes ePurchaseYield,
    GameCore::BuildingTypes eBuilding) const {
    const auto* building = Definitions::GetBuildingDefinitions().Find(static_cast<uint>(eBuilding));
    if (!building) return 0;

    int cost = Rules::Economic::Get().CalculatePurchaseCostFromProductionCost(
        building->GetCost(), ePurchaseYield);
    cost = Rules::Economic::Get().AdjustForGameSpeed(cost);

    int iTotalDiscount;
    if (ePurchaseYield == YIELD_GOLD)
        iTotalDiscount = Player::Bonuses::Get(GetCity().GetOwner()).GetTotalBonus(GameCore::GovernmentBonusTypes(0x7530bd65u));
    else
        iTotalDiscount = Player::Bonuses::Get(GetCity().GetOwner()).GetTotalBonus(GameCore::GovernmentBonusTypes(0xc25143f9u));
    iTotalDiscount += GetBuildingCostModifier(eBuilding);

    const auto majorityReligion = GetCity().GetReligion().GetMajorityReligion();
    if (static_cast<int>(majorityReligion) > 0) {
    auto&& r_ = Game::Religion::Get();
        if (r_.IsEnabledByThisReligion(majorityReligion, eBuilding)) {
            const auto* religionInfo = r_.GetReligion(majorityReligion);
            if (religionInfo && religionInfo->m_eFounder != GameCore::PlayerTypes::NO_PLAYER) {
                const auto& founder = Context::Globals::GetPlayer(religionInfo->m_eFounder);
                iTotalDiscount += founder.GetReligion().GetReligionBuildingDiscount();
            }
        }
    }

    if (iTotalDiscount > 0) {
        cost = ((100 - iTotalDiscount) * cost) / 100;
        if (cost < 1) cost = 1;
    }
    const int divisor = Context::Globals::GetParameters()->PURCHASE_DIVISOR();
    return cost - cost % divisor;
}

// Linux XP2 RVA 0x2887ff0
int Gold::GetDistrictPurchaseCost(GameCore::YieldTypes ePurchaseYield,
    GameCore::DistrictTypes eDistrict) const {
    const auto* district = Definitions::GetDistrictDefinitions().Find(static_cast<uint>(eDistrict));
    if (!district) return 0;

    int cost = Context::Globals::GetPlayer(GetCity().GetOwner()).GetDistricts().GetCost(eDistrict);
    cost = Rules::Economic::Get().CalculatePurchaseCostFromProductionCost(cost, ePurchaseYield);

    const int iDiscount = GetDistrictCostModifier(eDistrict);
    const auto goldYield = YIELD_GOLD;
    const auto& bonuses = Player::Bonuses::Get(GetCity().GetOwner());
    const auto bonusType = ePurchaseYield == goldYield
        ? GameCore::GovernmentBonusTypes(0x7530bd65u)
        : GameCore::GovernmentBonusTypes(0xc25143f9u);
    int iTotalDiscount = bonuses.GetTotalBonus(bonusType);
    iTotalDiscount += iDiscount;
    if (iTotalDiscount > 0) {
        cost = ((100 - iTotalDiscount) * cost) / 100;
        if (cost < 1) cost = 1;
    }

    const int divisor = Context::Globals::GetParameters()->PURCHASE_DIVISOR();
    return cost - cost % divisor;
}

// Linux XP2 RVA 0x28882b0
bool Gold::IsBuildingFaithPurchaseEnabled(GameCore::HashID itemHash) const {
    const auto& buildings = Definitions::GetBuildingDefinitions();
    const auto& enabled = m_aiBuildingFaithPurchaseEnabled;
    // Linux XP2 RVA 0x2889170
    const auto matches = [&itemHash](const Definition::Building* building) {
        return building->GetTypeHash() == itemHash;
    };
    const auto it = std::find_if(buildings.begin(), buildings.end(), matches);
    if (it == buildings.end()) return false;
    const auto index = (*it)->GetCollectionIndex();
    return enabled[index] > 0;
}

// Linux XP2 RVA 0x2888360
bool Gold::IsUnitFaithPurchaseEnabled(GameCore::HashID itemHash) const {
    const auto& units = Definitions::GetUnitDefinitions();
    const auto& enabled = m_aiUnitFaithPurchaseEnabled;
    // Linux XP2 RVA 0x28891a0
    const auto matches = [&itemHash](const Definition::Unit* unit) {
        return unit->GetTypeHash() == itemHash;
    };
    const auto it = std::find_if(units.begin(), units.end(), matches);
    if (it == units.end()) return false;
    const auto index = (*it)->GetCollectionIndex();
    return enabled[index] > 0;
}

// Linux XP2 RVA 0x2888100
void Gold::SetUnitFaithPurchaseByTag(std::string& kTag, bool bNewValue) {
    const auto& units = Definitions::GetUnitDefinitions();
    for (const auto& unit : units) {
    auto&& r_ = Game::HeroesManager::Get();
        if (r_.IsActive()) {
            const auto index = unit->GetCollectionIndex();
            if (static_cast<int>(r_.GetUnitHeroClassType(GameCore::UnitTypes(index))) == -1) {

            }
        }
        const uint unitType = unit->GetTypeHash();
        const auto* tags = Context::Globals::GetTags();
        if (tags->HasTag(unitType, kTag)) {
            if (bNewValue)
                m_aiUnitFaithPurchaseEnabled[unit->GetCollectionIndex()] += 1;
            else
                m_aiUnitFaithPurchaseEnabled[unit->GetCollectionIndex()] -= 1;
        }
    }
}

// Linux XP2 RVA 0x2889060
GameCore::FixedPoint Gold::GetGoldFromCitizens() const {
    GameCore::FixedPoint result(0);
    if (m_iGoldFromCitizens > 0) {
        const int amount = m_pCity->GetPopulation() * m_iGoldFromCitizens;
        result = GameCore::FixedPoint(amount);
    }
    return result;
}

// Linux XP2 RVA 0x28884b0
int Gold::GetPlotPurchaseCost(GameCore::PlotCoord kCoord, bool ignoreAdjacency) const {
    const auto* map = Context::Globals::GetMap();
    const auto* plot = map->GetPlot(kCoord);
    if (!plot->GetLocation().IsValid()) return -1;

    if (map->GetPlotDistance(plot->GetLocation(), GetCity().GetLocation()) > Context::Globals::GetParameters()->CITY_MAX_BUY_PLOT_RANGE()) return -1;
    if (plot->GetOwner() != GameCore::PlayerTypes::NO_PLAYER) return -1;

    int direction = 0;
    for (; direction < 6; ++direction) {
        const auto* neighbor = map->GetAdjacentPlot(plot->GetLocation(),
            static_cast<GameCore::DirectionTypes>(direction));
        if (!neighbor) continue;
        if (!neighbor->GetLocation().IsValid()) continue;
        const auto neighborOwner = neighbor->GetOwner();
        if (neighborOwner == GetCity().GetOwner()) {
            break;
        }
    }
    if (direction == 6 && !ignoreAdjacency) return -1;

    const int distanceMultiplier =
        Context::Globals::GetParameters()->PLOT_INFLUENCE_DISTANCE_MULTIPLIER();
    const int distanceDivisor =
        Context::Globals::GetParameters()->PLOT_INFLUENCE_DISTANCE_DIVISOR();
    const int distance = map->GetPlotDistance(GetCity().GetLocation(), plot->GetLocation());
    const int influenceDistance = distance * distanceMultiplier / distanceDivisor;
    int cost = influenceDistance * Context::Globals::GetParameters()->PLOT_BUY_BASE_COST() / 100;

    const auto owner = GetCity().GetOwner();
    const auto& player = Context::Globals::GetPlayer(owner);
    int progress;
    if (player.GetTechs().GetPercentCompleteAllTechs() > player.GetCulture().GetPercentCompleteAllCivics())
        progress = player.GetTechs().GetPercentCompleteAllTechs();
    else
        progress = player.GetCulture().GetPercentCompleteAllCivics();

    cost = Rules::Economic::Get().ComputeCostEscalation(
        static_cast<GameCore::CostProgressionModels>(1), cost, 500, progress, &player);
    cost = Rules::Economic::Get().AdjustForGameSpeed(cost);
    const int purchaseDivisor = Context::Globals::GetParameters()->PURCHASE_DIVISOR();
    cost -= cost % purchaseDivisor;

    const int plotModifier = GetPlotCostModifier();
    if (plotModifier != 0) cost = (cost * (100 + plotModifier)) / 100;

    if (plot) {
        if (plot->GetTerrainType() != static_cast<GameCore::TerrainTypes>(-1)) {
            const int terrainModifier = GetPlotCostTerrainModifier(plot->GetTerrainType());
            if (terrainModifier != 0) cost = (cost * (100 + terrainModifier)) / 100;
        }
    }
    return cost;
}

// Linux XP2 RVA 0x2888220
void Gold::SetBuildingFaithPurchaseByDistrict(GameCore::DistrictTypes eDistrict, bool bNewValue) {
    const auto& buildings = Definitions::GetBuildingDefinitions();
    for (const auto& building : buildings) {
        const auto& district = building->GetPrereqDistrictReference();
        if (district && district->GetCollectionIndex() == uint(eDistrict)) {
            if (bNewValue) ++m_aiBuildingFaithPurchaseEnabled[building->GetCollectionIndex()];
            else --m_aiBuildingFaithPurchaseEnabled[building->GetCollectionIndex()];
        }
    }
}

} // namespace GameCore::City

// Linux XP2 RVA 0x2889120
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::City::Gold & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::City {
Gold::Gold() = default;
}

namespace GameCore::City {
Gold::~Gold() = default;
}

// Linux XP2 RVA 0x2887bb0
void GameCore::City::Gold::DoFoundCity() {
}

namespace GameCore::City {

// Linux XP2 RVA 0x2887fa0
void Gold::SetUnitFaithPurchaseEnabled(GameCore::UnitTypes unitType, bool bNewValue) {
    if (unitType == GameCore::UnitTypes::NO_UNIT) return;
    const auto* unit = Definitions::GetUnitDefinitions().Find(static_cast<uint>(unitType));
    const int index = static_cast<int>(unit->GetCollectionIndex());
    int& count = m_aiUnitFaithPurchaseEnabled[index];
    int value = count;
    if (bNewValue) value += 1;
    else value -= 1;
    count = value;
}

// Linux XP2 RVA 0x28890c0
AutoVariableString Gold::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("m_iPlotCostModifier=%i", m_iPlotCostModifier);
    return text;
}

} // namespace GameCore::City
