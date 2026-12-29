#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2c194b0
OStream& operator<<(OStream& stream, const GameCore::Unit::GreatPerson& value) {
    stream << CurrentVersion;
    stream << value.m_eIndividual;
    stream << value.m_eClass;
    stream << value.m_iActionCharges;
    return stream;
}

// Linux XP2 RVA 0x2c19500
IStream& operator>>(IStream& stream, GameCore::Unit::GreatPerson& value) {
    int version;
    stream >> version;
    stream >> value.m_eIndividual;
    stream >> value.m_eClass;
    stream >> value.m_iActionCharges;
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_Movement_PlotList.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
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
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassName.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Disasters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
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
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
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
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.parts/GreatWorkObjectType.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2.auto.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Direction.auto.inl"
#include <algorithm>
#include <utility>

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c19550
GreatPerson::GreatPerson() : m_pUnit(nullptr) {
    Reset();
}

// Linux XP2 RVA 0x2c19570
void GreatPerson::Reset() {
    m_eIndividual = GreatPersonIndividualTypes(-1);
    m_eClass = GreatPersonClassTypes(-1);
    m_iActionCharges = 0;
}

// Linux XP2 RVA 0x2c19580
void GreatPerson::Initialize(GameCore::Unit::Instance * unit) {
    m_pUnit = unit;
    Reset();
}

// Linux XP2 RVA 0x2c195c0
void GreatPerson::ChangeActionCharges(int iChange) {
    if (m_iActionCharges + iChange < 0) return;
    m_iActionCharges += iChange;
    Reporting::Event::Send(0x9c3482f5u, m_pUnit->GetComponentID());
}

// Linux XP2 RVA 0x2c19790
void GreatPerson::Set(GreatPersonIndividualTypes eIndividual, GreatPersonClassTypes eClass, int iActionCharges) {
    m_eIndividual = eIndividual;
    m_eClass = eClass;
    m_iActionCharges = iActionCharges;
    Reporting::Event::Send(0x9c3482f5u, m_pUnit->GetComponentID());
}

// Linux XP2 RVA 0x2c19650
GameCore::Definition::GreatPersonIndividualReference GreatPerson::GetIndividualDefinition() const {
    return GameCore::Definitions::GetGreatPersonIndividualDefinitions().At(
        static_cast<unsigned int>(GetIndividual()));
}

// Linux XP2 RVA 0x2c19680
GameCore::Definition::GreatPersonClassReference GreatPerson::GetClassDefinition() const {
    return GameCore::Definitions::GetGreatPersonClassDefinitions().At(static_cast<unsigned int>(GetClass()));
}

// Linux XP2 RVA 0x2c196b0
bool GreatPerson::HasPassiveEffect() const {
    if (!GameCore::Context::Globals::GetGame()) return false;
    return GameCore::Game::GreatPeople::Get().HasPassiveEffect(GetIndividual());
}

// Linux XP2 RVA 0x2c197e0
GameCore::EraTypes GreatPerson::GetGreatPersonEra() const {
    const GameCore::GreatPersonIndividualTypes gpIndividual = GetIndividual();
    const GameCore::Definition::GreatPersonIndividual * const & individualDef =
        GameCore::Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<unsigned int>(gpIndividual));
    GameCore::EraTypes greatPersonEra = GameCore::EraTypes(-1);
    if (individualDef) {
        const GameCore::Tag::Repository * tags = GameCore::Context::Globals::GetTags();
        const GameCore::Definition::Unit * unitDef = m_pUnit->GetDefinition();
        if (tags->HasTag(unitDef->GetTypeHash(), "CLASS_ALL_ERAS")) {
            const GameCore::Player::Instance & player = GameCore::Context::Globals::GetPlayer(m_pUnit->GetOwner());
            const GameCore::EraTypes playerEra = player.GetEra();
            if (playerEra != GameCore::EraTypes(-1)) return playerEra;
        }

        const GameCore::Definition::Era * era = individualDef->GetEraReference();
        if (era) return GameCore::EraTypes(individualDef->GetEraReference()->GetCollectionIndex());
    }
    return greatPersonEra;
}

// Linux XP2 RVA 0x2c198a0
int GreatPerson::GetGreatPersonEraChronologyIndex() const {
    const GameCore::GreatPersonIndividualTypes gpIndividual = GetIndividual();
    const GameCore::Definition::GreatPersonIndividual * const & individualDef =
        GameCore::Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<unsigned int>(gpIndividual));
    if (!individualDef) return -1;
    if (!individualDef->GetEraReference()) return -1;

    const GameCore::Tag::Repository * tags = GameCore::Context::Globals::GetTags();
    const GameCore::Definition::Unit * unitDef = m_pUnit->GetDefinition();
    if (tags->HasTag(unitDef->GetTypeHash(), "CLASS_ALL_ERAS")) {
        const GameCore::Player::Instance & player = GameCore::Context::Globals::GetPlayer(m_pUnit->GetOwner());
        const GameCore::EraTypes playerEra = player.GetEra();
        if (playerEra != GameCore::EraTypes(-1)) {
            const GameCore::Definition::Era * era = GameCore::Definitions::GetEraDefinitions().At(
                static_cast<unsigned int>(playerEra));
            return era->GetChronologyIndex();
        }
    }
    return individualDef->GetEraReference()->GetChronologyIndex();
}

// Linux XP2 RVA 0x2c19960
bool GreatPerson::CanActivate(GameCore::PlotCoord loc, GameCore::Requirements::Results & res) const {
    if (m_pUnit->IsDelayedDeath() || !m_pUnit->IsGreatPerson() || !m_pUnit->GetDefinition()) {
        res.FullFailure = true;
        return false;
    }
    if (m_pUnit->GetGreatPerson().GetActionCharges() <= 0
        && !GameCore::Game::Culture::Get().CanAddGreatWork(m_pUnit->GetGreatPerson().GetIndividual())
        && !m_pUnit->GetDefinition()->IsFoundReligion()) {
        res.FullFailure = true;
        return false;
    }
    const GameCore::Definition::GreatPersonIndividual * individualDef = GetIndividualDefinition();
    return CanActivate(individualDef, m_pUnit->GetOwner(), m_pUnit->GetDefinition()->IsFoundReligion(), loc, res);
}

// Linux XP2 RVA 0x2c1acb0
void GreatPerson::GetActivationPlots(GameCore::Unit::Movement::PlotList & plotList, int range) const {
    plotList.clear();
    const GameCore::Map::Instance & map = GameCore::Map::GetInstance();
    const GameCore::Map::Player::Visibility::Instance & visibility =
        GameCore::Context::Globals::GetPlayerVisibility(m_pUnit->GetOwner());
    // Linux XP2 RVA 0x2c1adb0
    const auto checkPlot = [this, &visibility, &plotList](const GameCore::Map::Plot::Instance * plot) {
        if (!plot) return;
        if (!visibility.IsRevealed(plot->GetLocation())) return;
        GameCore::Requirements::Results results;
        if (!CanActivate(plot->GetLocation(), results)) return;
        plotList.push_back(GameCore::Unit::Movement::PlotEntry(plot->GetIndex()));
    };
    if (range != -1) {
        map.IterateNeighbors(m_pUnit->GetPlot(), static_cast<unsigned int>(range), checkPlot);
        return;
    }
    for (int i = 0; i < map.GetPlotCount(); ++i) checkPlot(map.GetPlot(i));
}

// Linux XP2 RVA 0x2c1ae90
void GreatPerson::GetActivationPlots(
    GameCore::GreatPersonIndividualTypes eIndividual,
    GameCore::PlayerTypes ePlayer,
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & plotIndices) {
    plotIndices.clear();
    const GameCore::Map::Instance & map = GameCore::Map::GetInstance();
    plotIndices.reserve(static_cast<std::uint64_t>(map.GetPlotCount()));
    const GameCore::Map::Player::Visibility::Instance & visibility =
        GameCore::Context::Globals::GetPlayerVisibility(ePlayer);
    const GameCore::Definition::GreatPersonIndividual * const & individualDef =
        GameCore::Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<unsigned int>(eIndividual));
    GameCore::Requirements::Results results;
    const bool isFoundReligion = individualDef->GetGreatPersonClassReference()->GetMaxPlayerInstances().IsValid()
        && individualDef->GetGreatPersonClassReference()->GetMaxPlayerInstances().Get() > 0;
    // Linux XP2 RVA 0x2c1afb0
    const auto checkPlot = [&visibility, &plotIndices, individualDef, ePlayer, isFoundReligion, &results](
                               const GameCore::Map::Plot::Instance * plot) {
        if (!plot) return;
        if (!visibility.IsRevealed(plot->GetLocation())) return;
        if (!GreatPerson::CanActivate(individualDef, ePlayer, isFoundReligion, plot->GetLocation(), results)) return;
        plotIndices.push_back(static_cast<unsigned int>(plot->GetIndex()));
    };
    const int plotCount = map.GetPlotCount();
    for (int i = 0; i < plotCount; ++i) checkPlot(map.GetPlot(i));
}

// Linux XP2 RVA 0x2c19aa0
bool GreatPerson::CanActivate(
    const GameCore::Definition::GreatPersonIndividualReference & individualDef,
    GameCore::PlayerTypes ePlayer,
    bool isFoundReligion,
    GameCore::PlotCoord loc,
    GameCore::Requirements::Results & res) {
    if (!loc.IsValid()) return true;

    const GameCore::Map::Instance * map = GameCore::Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(loc);
    if (!plot || plot->IsImpassable()) {
        res.FullFailure = true;
        return false;
    }

    bool canActivate = true;
    const GameCore::Player::Instance & player = GameCore::Context::Globals::GetPlayer(ePlayer);
    if (isFoundReligion) {
        if (!player.GetReligion().HasCreatedPantheon()) {
            res.NeedsPantheon = true;
            canActivate = false;
        }
        if (player.GetReligion().HasCreatedReligion()) canActivate = false;
        if (!GameCore::Unit::Operations::FoundReligion::GetEligibleHolyCity(ePlayer, plot)) {
            const GameCore::Definition::District * holySite = GameCore::Definitions::GetDistrictDefinitions().Find(
                0x32b15d10u);
            const auto baseHolySite = static_cast<GameCore::DistrictTypes>(holySite->GetCollectionIndex());
            res.NeededDistrict = player.GetDistricts().GetBuildDistrict(baseHolySite);
            canActivate = false;
        }
        res.MeetsRequirements = canActivate;
        return canActivate;
    }
    if (!individualDef) return false;

    if (individualDef->IsActionRequiresOwnedTile() && plot->GetOwner() != ePlayer) {
        res.NeedsOwnTile = true;
        canActivate = false;
    }
    if (individualDef->IsActionRequiresUnownedTile() && plot->IsOwned()) {
        res.NeedsUnownedTile = true;
        canActivate = false;
    }
    if (individualDef->IsActionRequiresEnemyTerritory()
        && (!plot->IsOwned() || !player.GetDiplomacy().IsAtWarWith(plot->GetOwner()))) {
        res.NeedsEnemyTerritory = true;
        canActivate = false;
    }
    if (individualDef->IsActionRequiresNonHostileTerritory()
        && (!plot->IsOwned() || plot->GetOwner() == player.GetID()
            || player.GetDiplomacy().IsAtWarWith(plot->GetOwner()))) {
        res.NeedsNonHostileTerritory = true;
        canActivate = false;
    }
    if (individualDef->IsActionRequiresCityStateTerritory()
        && (!plot->IsOwned() || !GameCore::Context::Globals::GetPlayer(plot->GetOwner()).IsMinor())) {
        res.NeedsCityStateTerritory = true;
        canActivate = false;
    }
    if (individualDef->IsActionRequiresSuzerainTerritory()) {
        const GameCore::Player::Instance * cityState =
            GameCore::Player::Manager::GetInstance().GetValidPlayer(plot->GetOwner());
        if (!cityState || !cityState->IsMinor() || cityState->GetInfluence().GetSuzerain() != ePlayer) {
            res.NeedsSuzerainTerritory = true;
            canActivate = false;
        }
    }

    if (individualDef->IsActionRequiresAdjacentOwnedTile()) {
        const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
        if (pkMap) {
            GameCore::PlayerTypes ePlayer = player.GetID();
            bool foundAdjacentOwned = false;
            // Linux XP2 RVA 0x2c1b3a0
            const auto inspectOwned = [ePlayer, &foundAdjacentOwned](
                                          const GameCore::Map::Plot::Instance * adjacentPlot) {
                if (adjacentPlot && adjacentPlot->GetOwner() == ePlayer) foundAdjacentOwned = true;
            };
            pkMap->IterateRing(plot, 1, inspectOwned);
            if (!foundAdjacentOwned) {
                res.NeedsAdjacentOwnedTile = true;
                canActivate = false;
            }
        }
    }

    const GameCore::DistrictTypes plotDistrict = plot->GetCityAttributes().GetDistrictType();

    if (individualDef->IsActionRequiresIncompleteWonder()) {
        const GameCore::Definition::District * wonderDistrict = GameCore::Definitions::GetDistrictDefinitions().Find(
            0x62f1b509u);
        if (wonderDistrict) {
            res.NeedsIncompleteWonder = true;
            const GameCore::DistrictTypes requiredDistrict = player.GetDistricts().GetBuildDistrict(
                static_cast<GameCore::DistrictTypes>(wonderDistrict->GetCollectionIndex()));
            if (plotDistrict == requiredDistrict && !plot->GetCityAttributes().IsWonderComplete()) {
                const GameCore::Player::CityID plotCity = plot->GetCityAttributes().GetOwningCity();
                const GameCore::City::Instance * city = GameCore::City::CManager::GetCity(plotCity);
                if (city) {
                    const auto & queue = city->GetBuildQueue();
                    if (queue.GetCurrentProductionBuilding() == plot->GetCityAttributes().GetWonderType()) {
                        res.NeedsIncompleteWonder = false;
                    }
                }
            }
            if (res.NeedsIncompleteWonder) canActivate = false;
        }
    }
    if (individualDef->IsActionRequiresIncompleteSpaceRaceProject()) {
        const GameCore::Player::CityID plotCity = plot->GetCityAttributes().GetOwningCity();
        const GameCore::City::Instance * city = GameCore::City::CManager::GetCity(plotCity);
        if (city) {
            bool incompleteSpaceRaceProject = false;
            const GameCore::ProjectTypes projectType = city->GetBuildQueue().GetCurrentProductionProject();
            if (projectType != GameCore::ProjectTypes(-1)) {
                const auto * project = GameCore::Definitions::GetProjectDefinitions().At(
                    static_cast<unsigned int>(projectType));
                if (project && project->IsSpaceRace()) incompleteSpaceRaceProject = true;
            }
            if (!incompleteSpaceRaceProject) {
                res.NeedsIncompleteSpaceRaceProject = true;
                canActivate = false;
            }
        }
    }

    if (individualDef->IsActionRequiresVisibleLuxury()) {
        res.NeedsVisibleLuxury = true;
        if (!plot->IsDistrict() || plot->GetOwner() == ePlayer) {
            const GameCore::ResourceTypes resourceType = player.GetResources().GetVisibleResource(plot->GetResourceType());
            const GameCore::Definition::Resource * resource = resourceType == GameCore::ResourceTypes(-1)
                ? nullptr : GameCore::Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resourceType));
            if (resource && resource->GetResourceClassTypeHash() == 0xa9f06a65u) {
                const GameCore::DomainTypes domain = GameCore::Definition::Utility::NameToDomainType(
                    individualDef->GetGreatPersonClassReference()->GetUnitReference()->GetDomainHash());
                if (domain != GameCore::DomainTypes(0) || plot->IsWater()) res.NeedsVisibleLuxury = false;
            }
        }
        if (res.NeedsVisibleLuxury) canActivate = false;
    }

    if (individualDef->GetActionRequiresCompletedDistrictType()) {
        const GameCore::Definition::District * requiredDistrictInfo =
            individualDef->GetActionRequiresCompletedDistrictReference();
        if (requiredDistrictInfo) {
            const GameCore::DistrictTypes requiredDistrict = player.GetDistricts().GetBuildDistrict(
                static_cast<GameCore::DistrictTypes>(requiredDistrictInfo->GetCollectionIndex()));
            if ((plotDistrict != requiredDistrict
                 && plotDistrict != static_cast<GameCore::DistrictTypes>(requiredDistrictInfo->GetCollectionIndex()))
            || !plot->GetCityAttributes().IsDistrictComplete() || plot->GetCityAttributes().IsDistrictPillaged()) {
                res.NeededDistrict = requiredDistrict;
                canActivate = false;
            }
        }
    }

    if (individualDef->GetActionRequiresGoldCost().IsValid()) {
        GameCore::FixedPoint activationGoldNeeded(individualDef->GetActionRequiresGoldCost().Get());
        GameCore::FixedPoint treasuryGold = player.GetTreasury().GetGoldBalance();
        if (treasuryGold < activationGoldNeeded) {
            res.NeededGold = activationGoldNeeded - treasuryGold;
            canActivate = false;
        }
    }

    if (individualDef->GetActionRequiresMilitaryUnitDomain()) {
        const GameCore::DomainTypes requiredDomain = GameCore::Definition::Utility::NameToDomainType(
            static_cast<int>(individualDef->GetActionRequiresMilitaryUnitDomainHash()));
        const GameCore::Map::ComponentIDFixedVector & plotUnits =
            GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(loc, static_cast<unsigned int>(0));
        bool militaryUnitFound = false;
        bool requiredDomainFound = false;
        bool experienceFound = !individualDef->IsActionRequiresUnitCanGainExperience();
        for (const GameCore::Player::ComponentID unitID : plotUnits) {
            const GameCore::Unit::Instance * plotUnit = GameCore::Unit::CManager::GetUnit(unitID);
            if (!plotUnit || requiredDomain != plotUnit->GetDomain() || !plotUnit->IsCombat()
                || plotUnit->GetOwner() != ePlayer) continue;
            militaryUnitFound = true;
            requiredDomainFound = true;
            experienceFound = !individualDef->IsActionRequiresUnitCanGainExperience()
                || plotUnit->GetExperience().CanEarnExperience(nullptr);
            if (experienceFound) break;
        }
        if (!militaryUnitFound) {
            res.NeedsMilitaryUnit = true;
            canActivate = false;
        }
        if (!requiredDomainFound) {
            res.NeededDomainType = requiredDomain;
            canActivate = false;
        }
        if (!experienceFound) {
            res.NeedsUnitCanGainExperience = true;
            canActivate = false;
        }
    }

    if (individualDef->IsActionRequiresNoMilitaryUnit()) {
        const GameCore::Map::ComponentIDFixedVector & plotUnits =
            GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(loc, static_cast<unsigned int>(0));
        for (const GameCore::Player::ComponentID unitID : plotUnits) {
            const GameCore::Unit::Instance * plotUnit = GameCore::Unit::CManager::GetUnit(unitID);
            if (!plotUnit || !plotUnit->IsCombat()) continue;
            const GameCore::DomainTypes greatPersonDomain = GameCore::Definition::Utility::NameToDomainType(
                individualDef->GetGreatPersonClassReference()->GetUnitReference()->GetDomainHash());
            if (plotUnit->GetDomain() == greatPersonDomain) {
                res.NeedsNoMilitaryUnit = true;
                canActivate = false;
                break;
            }
        }
    }

    if (individualDef->IsActionRequiresAdjacentBarbarianUnit()) {
        bool foundBarbarian = false;
        for (int i = 0; i < 6; ++i) {
            const GameCore::Map::Plot::Instance * adjacentPlot =
                GameCore::Context::Globals::GetMap()->GetAdjacentPlot(loc, GameCore::DirectionTypes(i));
            if (!adjacentPlot) continue;
            const GameCore::Map::ComponentIDFixedVector & units =
                GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(
                    adjacentPlot->GetLocation(), static_cast<unsigned int>(0));
            for (auto it = units.begin(); it != units.end(); ++it) {
                if (GameCore::Context::Globals::GetPlayer(it->GetOwner()).IsBarbarian()) {
                    foundBarbarian = true;
                    break;
                }
            }
        }
        if (!foundBarbarian) {
            res.NeedsAdjacentBarbarian = true;
            canActivate = false;
        }
    }

    if (individualDef->GetActionRequiresUnitMilitaryFormation()) {
        const GameCore::MilitaryFormationTypes requiredFormation =
            GameCore::Definition::Utility::NameToMilitaryFormationType(
                static_cast<int>(individualDef->GetActionRequiresUnitMilitaryFormationHash()));
        const GameCore::Map::ComponentIDFixedVector & plotUnits =
            GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(loc, static_cast<unsigned int>(0));
        bool requiredFormationFound = false;
        for (const GameCore::Player::ComponentID unitID : plotUnits) {
            const GameCore::Unit::Instance * plotUnit = GameCore::Unit::CManager::GetUnit(unitID);
            if (!plotUnit || requiredFormation != plotUnit->GetMilitaryFormation() || !plotUnit->IsCombat()
                || plotUnit->GetOwner() != ePlayer) continue;
            if (plotUnit->GetDefinition()) {
                const GameCore::Definition::Unit_XP2 * unitXP2Def =
                    GameCore::Definitions::GetUnit_XP2Definitions().Find(plotUnit->GetDefinition()->GetUnitTypeHash());
                if (unitXP2Def && !unitXP2Def->IsCanFormMilitaryFormation()) continue;
            }
            if (plotUnit->GetDefinition() && plotUnit->GetDefinition()->IsUseMaxMeleeTrainedStrength()) continue;
            requiredFormationFound = true;
            break;
        }
        if (!requiredFormationFound) {
            res.NeedsMilitaryUnit = true;
            res.NeededMilitaryFormationType = requiredFormation;
            canActivate = false;
        }
    }

    // XP2 captures canActivate by reference in all four nearby-unit callbacks.
    bool tagUnitAFoundWithinRange = false;
    bool tagUnitBFoundWithinRange = false;
    if (individualDef->GetActionRequiresNearbyUnitWithTagA()) {
        const char * tagA = individualDef->GetActionRequiresNearbyUnitWithTagA();
        if (tagA) {
            // Linux XP2 RVA 0x2c1b490
            const auto inspectTagA = [&tagA, &ePlayer, &tagUnitAFoundWithinRange, &canActivate](
                                         const GameCore::Map::Plot::Instance * nearbyPlot) {
                const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
                const GameCore::PlotCoord kLocation = nearbyPlot->GetLocation();
                const GameCore::Map::ComponentIDFixedVector & plotUnits =
                    pkMap->GetUnits().GetUnits(kLocation, static_cast<unsigned int>(0));
                for (const GameCore::Player::ComponentID unit : plotUnits) {
                    const GameCore::Unit::Instance * plotUnit = GameCore::Unit::CManager::GetUnit(unit);
                    if (!plotUnit || plotUnit->GetOwner() != ePlayer) continue;
                    const GameCore::Definition::Unit * const pkUnitDefinition =
                        GameCore::Definitions::GetUnitDefinitions().At(
                            static_cast<unsigned int>(plotUnit->GetType()));
                    if (!pkUnitDefinition) continue;
                    const unsigned int unitType = pkUnitDefinition->GetTypeHash();
                    const GameCore::Tag::Repository * tags = GameCore::Context::Globals::GetTags();
                    if (tags->HasTag(unitType, tagA)) {
                        tagUnitAFoundWithinRange = true;
                        break;
                    }
                }
            };
            GameCore::Context::Globals::GetMap()->IterateNeighbors(loc, 2, inspectTagA);
        }
    }
    if (individualDef->GetActionRequiresNearbyUnitWithTagB()) {
        const char * tagB = individualDef->GetActionRequiresNearbyUnitWithTagB();
        if (tagB) {
            // Linux XP2 RVA 0x2c1b670
            const auto inspectTagB = [&tagB, &ePlayer, &tagUnitBFoundWithinRange, &canActivate](
                                         const GameCore::Map::Plot::Instance * nearbyPlot) {
                const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
                const GameCore::PlotCoord kLocation = nearbyPlot->GetLocation();
                const GameCore::Map::ComponentIDFixedVector & plotUnits =
                    pkMap->GetUnits().GetUnits(kLocation, static_cast<unsigned int>(0));
                for (const GameCore::Player::ComponentID unit : plotUnits) {
                    const GameCore::Unit::Instance * plotUnit = GameCore::Unit::CManager::GetUnit(unit);
                    if (!plotUnit || plotUnit->GetOwner() != ePlayer) continue;
                    const GameCore::Definition::Unit * const pkUnitDefinition =
                        GameCore::Definitions::GetUnitDefinitions().At(
                            static_cast<unsigned int>(plotUnit->GetType()));
                    if (!pkUnitDefinition) continue;
                    const unsigned int unitType = pkUnitDefinition->GetTypeHash();
                    const GameCore::Tag::Repository * tags = GameCore::Context::Globals::GetTags();
                    if (tags->HasTag(unitType, tagB)) {
                        tagUnitBFoundWithinRange = true;
                        break;
                    }
                }
            };
            GameCore::Context::Globals::GetMap()->IterateNeighbors(loc, 2, inspectTagB);
        }
    }
    if ((individualDef->GetActionRequiresNearbyUnitWithTagA()
         || individualDef->GetActionRequiresNearbyUnitWithTagB())
        && !tagUnitAFoundWithinRange && !tagUnitBFoundWithinRange) {
        res.NeedsNearbyValidUnit = true;
        canActivate = false;
    }

    if (individualDef->GetActionRequiresLandMilitaryUnitWithinXTiles().IsValid()) {
        const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
        const int requiredRange = individualDef->GetActionRequiresLandMilitaryUnitWithinXTiles().Get();
        if (requiredRange >= 0) {
            const unsigned int range = static_cast<unsigned int>(requiredRange < 8 ? requiredRange : 8);
            bool militaryUnitFoundWithinRange = false;
            // Linux XP2 RVA 0x2c1b850
            const auto inspectLandUnit = [&ePlayer, &militaryUnitFoundWithinRange, &canActivate](
                                            const GameCore::Map::Plot::Instance * nearbyPlot) {
                const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
                const GameCore::PlotCoord kLocation = nearbyPlot->GetLocation();
                const GameCore::Map::ComponentIDFixedVector & plotUnits =
                    pkMap->GetUnits().GetUnits(kLocation, static_cast<unsigned int>(0));
                for (const GameCore::Player::ComponentID unit : plotUnits) {
                    const GameCore::Unit::Instance * plotUnit = GameCore::Unit::CManager::GetUnit(unit);
                    if (plotUnit && plotUnit->GetDomain() == GameCore::DomainTypes(2) && plotUnit->IsCombat()
                        && plotUnit->GetOwner() == ePlayer) {
                        militaryUnitFoundWithinRange = true;
                        break;
                    }
                }
            };
            pkMap->IterateNeighbors(loc, range, inspectLandUnit);
            if (!militaryUnitFoundWithinRange) {
                res.NeedsNearbyValidUnit = true;
                canActivate = false;
            }
        }
    }

    if (individualDef->GetActionRequiresEnemyMilitaryUnitWithinXTiles().IsValid()) {
        const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
        const GameCore::Player::Instance & rangePlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
        const int requiredRange = individualDef->GetActionRequiresEnemyMilitaryUnitWithinXTiles().Get();
        if (requiredRange >= 0) {
            const unsigned int range = static_cast<unsigned int>(requiredRange < 8 ? requiredRange : 8);
            bool enemyUnitFoundWithinRange = false;
            // Linux XP2 RVA 0x2c1ba00
            const auto inspectEnemy = [&rangePlayer, &enemyUnitFoundWithinRange, &canActivate](
                                          const GameCore::Map::Plot::Instance * nearbyPlot) {
                const GameCore::Map::Instance * pkMap = GameCore::Context::Globals::GetMap();
                const GameCore::PlotCoord kLocation = nearbyPlot->GetLocation();
                const GameCore::Map::ComponentIDFixedVector & plotUnits =
                    pkMap->GetUnits().GetUnits(kLocation, static_cast<unsigned int>(0));
                for (const GameCore::Player::ComponentID unit : plotUnits) {
                    const GameCore::Unit::Instance * plotUnit = GameCore::Unit::CManager::GetUnit(unit);
                    if (plotUnit && plotUnit->GetOwner() != rangePlayer.GetID()
                        && rangePlayer.GetDiplomacy().IsAtWarWith(plotUnit->GetOwner())) {
                        enemyUnitFoundWithinRange = true;
                        break;
                    }
                }
            };
            pkMap->IterateNeighbors(loc, range, inspectEnemy);
            if (!enemyUnitFoundWithinRange) {
                res.NeedsNearbyValidUnit = true;
                canActivate = false;
            }
        }
    }

    if (individualDef->IsActionRequiresAdjacentMountain()) {
        bool foundMountain = false;
        for (unsigned int i = 0; i < 6; ++i) {
            const GameCore::Map::Plot::Instance * adjacentPlot =
                GameCore::Context::Globals::GetMap()->GetAdjacentPlot(loc, GameCore::DirectionTypes(i));
            if (adjacentPlot && adjacentPlot->IsMountain()) {
                foundMountain = true;
                break;
            }
        }
        if (!foundMountain) {
            res.NeedsAdjacentMountain = true;
            canActivate = false;
        }
    }
    if (individualDef->IsActionRequiresOnOrAdjacentNaturalWonder()) {
        bool foundNaturalWonder = plot->IsNaturalWonder();
        for (unsigned int i = 0; i < 6; ++i) {
            const GameCore::Map::Plot::Instance * adjacentPlot =
                GameCore::Context::Globals::GetMap()->GetAdjacentPlot(loc, GameCore::DirectionTypes(i));
            if (adjacentPlot && adjacentPlot->IsNaturalWonder()) {
                foundNaturalWonder = true;
                break;
            }
        }
        if (!foundNaturalWonder) {
            res.NeedsOnOrAdjacentNaturalWonder = true;
            canActivate = false;
        }
    }

    if (individualDef->GetActionRequiresOnOrAdjacentFeatureType()) {
        bool foundFeature = false;
        const auto * requiredFeature = individualDef->GetActionRequiresOnOrAdjacentFeatureTypeReference();
        GameCore::FeatureTypes featureType = GameCore::FeatureTypes(-1);
        if (requiredFeature) {
            featureType = static_cast<GameCore::FeatureTypes>(requiredFeature->GetCollectionIndex());
        }
        if (featureType != GameCore::FeatureTypes(-1)) {
            foundFeature = plot->GetFeatureType() == featureType;
            if (!foundFeature) {
                for (unsigned int i = 0; i < 6; ++i) {
                    const auto * adjacentPlot = GameCore::Context::Globals::GetMap()->GetAdjacentPlot(
                        loc, GameCore::DirectionTypes(i));
                    if (adjacentPlot && adjacentPlot->GetFeatureType() == featureType) {
                        foundFeature = true;
                        break;
                    }
                }
            }
        }
        if (!foundFeature) {
            res.NeedsOnOrAdjacentFeatureType = featureType;
            canActivate = false;
        }
    }

    if (individualDef->GetActionRequiresCityGreatWorkObjectType()) {
        const auto * requiredObject = individualDef->GetActionRequiresCityGreatWorkObjectTypeReference();
        GameCore::GreatWorkObjectTypes requiredObjectType = GameCore::GreatWorkObjectTypes(-1);
        if (requiredObject) {
            requiredObjectType = static_cast<GameCore::GreatWorkObjectTypes>(requiredObject->GetCollectionIndex());
        }
        if (requiredObjectType != GameCore::GreatWorkObjectTypes(-1)) {
            const GameCore::Player::CityID plotCity = plot->GetCityAttributes().GetOwningCity();
            const GameCore::City::Instance * city = GameCore::City::CManager::GetCity(plotCity);
            if (city && city->GetBuildings().GetNumGreatWorks(requiredObjectType) <= 0) {
                res.NeedsCityGreatWorkObjectType = requiredObjectType;
                canActivate = false;
            }
        } else {
            res.NeedsCityGreatWorkObjectType = GameCore::GreatWorkObjectTypes(-1);
            canActivate = false;
        }
    }

    if (individualDef->IsActionRequiresPlayerRelicSlot()) {
        GameCore::BuildingTypes buildingType;
        int slotIndex;
        if (!player.GetReligion().GetNearestRelicSlot(GameCore::PlotCoord(), buildingType, slotIndex)) {
            res.NeedsPlayerRelicSlot = true;
            canActivate = false;
        }
    }

    if (individualDef->GetActionRequiresMissingBuildingType()) {
        if (individualDef->GetActionRequiresMissingBuildingTypeReference()) {
            const GameCore::BuildingTypes buildingType = static_cast<GameCore::BuildingTypes>(
                individualDef->GetActionRequiresMissingBuildingTypeReference()->GetCollectionIndex());
            if (buildingType != GameCore::BuildingTypes(-1)) {
                const GameCore::Player::CityID plotCity = plot->GetCityAttributes().GetOwningCity();
                const GameCore::City::Instance * city = GameCore::City::CManager::GetCity(plotCity);
                if (city && city->GetBuildings().HasBuilding(buildingType)) {
                    res.NeededMissingBuilding = buildingType;
                    canActivate = false;
                }
            }
        }
    }

    if (individualDef->GetGreatWorkCollection().GetCount() > 0
        && !GameCore::Game::Culture::Get().CanAddGreatWorkToTile(
            ePlayer, static_cast<GameCore::GreatPersonIndividualTypes>(individualDef->GetCollectionIndex()), loc)) {
        res.NeedsGreatWorkBuilding = true;
        canActivate = false;
    }

    res.MeetsRequirements = canActivate;
    return canActivate;
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x2c1b1b0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::GreatPerson & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c196f0
void GreatPerson::GetPassiveNameText(String::Basic& sText) const {
    sText = "";
    if (Context::Globals::GetGame()) Game::GreatPeople::Get().GetPassiveNameText(GetIndividual(), sText);
}

// Linux XP2 RVA 0x2c19740
void GreatPerson::GetPassiveEffectText(String::Basic& sText) const {
    sText = "";
    if (Context::Globals::GetGame()) Game::GreatPeople::Get().GetPassiveEffectText(GetIndividual(), sText);
}

// Linux XP2 RVA 0x2c19610
bool GreatPerson::HasUsedActionCharges() const {
    if (GetIndividualDefinition()) {
        const int maxActionCharges = GetIndividualDefinition()->GetActionCharges();
        const int actionCharges = GetActionCharges();
        return actionCharges < maxActionCharges;
    }
    return false;
}

// Linux XP2 RVA 0x2c1b150
AutoVariableString GreatPerson::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eIndividual: %i, m_eClass: %i, m_iActionCharges: %i",
        m_eIndividual, m_eClass, m_iActionCharges);
    return text;
}

} // namespace GameCore::Unit
