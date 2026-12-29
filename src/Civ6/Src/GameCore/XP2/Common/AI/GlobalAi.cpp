#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Reconstruction/src/GameCore/AI/Lists/QueryValue.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiBuildSpecialization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiOperationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CityEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SavingType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SettlementPreference.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Reconstruction/src/GameCore/Definition/AgendaAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiOperationType.parts/AiOperationType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/Agenda.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiBuildSpecialization.parts/AiBuildSpecialization.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiOperationType.parts/AiOperationType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.parts/AiScoutUse.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CityEvent.parts/CityEvent.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SavingType.parts/SavingType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SettlementPreference.parts/SettlementPreference.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.parts/Strategy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.parts/UnitPromotionClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include <type_traits>

#ifdef C6_LINUX
// XP2 calls the shared assignment operator from the FixedPoint copy constructor.
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
extern template FixedPointT<8>& FixedPointT<8>::operator=(const FixedPointT<8>&);
#endif

#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/MemberDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsFinalDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/AttackType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsDamage.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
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
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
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
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"

namespace GameCore::AI {

// Linux XP2 RVA 0x20f5870
void MayhemTracker::LogCapture(const GameCore::Unit::Instance * attacker,
                               const GameCore::Unit::Instance * defender) {
    float newMayhem = static_cast<float>(
        Context::Globals::GetParameters()->MAYHEM_CAPTURE_CIVILIAN());
    m_currentMayhem += newMayhem;

    GameCore::Interfaces::ILogFile1 * log =
        Context::Globals::GetLogging()->GetLogFile(AI_MAYHEM_TRACKER);
    if (log) {
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f",
            Context::Globals::GetGame()->GetCurrentGameTurn(), "Unit Capture",
            attacker->GetOwner(),
            Definitions::GetUnitDefinitions().At(static_cast<unsigned>(attacker->GetType()))->GetUnitType(),
            defender->GetOwner(),
            Definitions::GetUnitDefinitions().At(static_cast<unsigned>(defender->GetType()))->GetUnitType(),
            newMayhem, m_currentMayhem);
    }
}

// Linux XP2 RVA 0x20f4d90
void MayhemTracker::LogDeath(const Unit::Instance* attacker, const District::Instance* deadDistrict,
                             PlayerTypes districtOwner) {
    const DistrictTypes districtType = deadDistrict->GetType();
    const bool isCity =
        Definitions::GetDistrictDefinitions().At(static_cast<uint>(districtType))->IsCityCenter();
    float mayhem = isCity ? Context::Globals::GetParameters()->MAYHEM_CITY_DEATH()
                          : Context::Globals::GetParameters()->MAYHEM_DISTRICT_DEATH();
    const char* description = "District Death";
    if (attacker->IsBarbarian()) {
        mayhem = isCity ? Context::Globals::GetParameters()->MAYHEM_CITY_DEATH_WITH_BARBARIANS()
                        : Context::Globals::GetParameters()->MAYHEM_DISTRICT_DEATH_WITH_BARBARIANS();
        description = "Barb District Death";
    }
    m_currentMayhem += mayhem;

    if (Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x4be7ead8u))
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f", Context::Globals::GetGame()->GetCurrentGameTurn(),
                     description, attacker->GetOwner(),
                     Definitions::GetUnitDefinitions().At(static_cast<uint>(attacker->GetType()))->GetUnitType(),
                     districtOwner,
                     Definitions::GetDistrictDefinitions()
                         .At(static_cast<uint>(deadDistrict->GetType()))->GetDistrictType(),
                     mayhem, m_currentMayhem);
}

// Linux XP2 RVA 0x20f52f0
void MayhemTracker::LogPlayerDestruction(GameCore::Player::Instance * player) {
    float newMayhem = Context::Globals::GetParameters()->MAYHEM_PLAYER_DESTROYED();
    if (player->IsBarbarian())
        return;
    m_currentMayhem += newMayhem;

    GameCore::Interfaces::ILogFile1 * log =
        Context::Globals::GetLogging()->GetLogFile(AI_MAYHEM_TRACKER);
    if (log) {
        log->Message("%d, %s, %d, %s, %s, %s, %2.1f, %3.1f",
            Context::Globals::GetGame()->GetCurrentGameTurn(),
            "Player Destroyed", player->GetID(), "", "", "",
            newMayhem, m_currentMayhem);
    }
}

// Linux XP2 RVA 0x20f5790
void MayhemTracker::LogDenouncement(const GameCore::Player::Instance * team1,
                                    const GameCore::Player::Instance * team2) {
    float newMayhem = static_cast<float>(
        Context::Globals::GetParameters()->MAYHEM_DENOUNCEMENT());
    m_currentMayhem += newMayhem;

    GameCore::Interfaces::ILogFile1 * log =
        Context::Globals::GetLogging()->GetLogFile(AI_MAYHEM_TRACKER);
    if (log) {
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f",
            Context::Globals::GetGame()->GetCurrentGameTurn(),
            "Denounce Player", team1->GetID(), "", team2->GetID(), "",
            newMayhem, m_currentMayhem);
    }
}

// Linux XP2 RVA 0x20f54c0
void MayhemTracker::LogBuildingPillageEvent(const GameCore::City::Instance * city,
                                            GameCore::BuildingTypes building) {
    float newMayhem = Context::Globals::GetParameters()->MAYHEM_BUILDING_PILLAGED();
    m_currentMayhem += newMayhem;

    GameCore::Interfaces::ILogFile1 * log =
        Context::Globals::GetLogging()->GetLogFile(AI_MAYHEM_TRACKER);
    if (log) {
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f",
            Context::Globals::GetGame()->GetCurrentGameTurn(),
            "Building Pillaged", -1, "", city->GetOwner(),
            Definitions::GetBuildingDefinitions().At(static_cast<unsigned>(building))->GetBuildingType(),
            newMayhem, m_currentMayhem);
    }
}

// Linux XP2 RVA 0x20f56a0
void MayhemTracker::LogPillageEvent(GameCore::Map::Plot::Instance * plot,
                                    GameCore::ImprovementTypes improvement) {
    float newMayhem = Context::Globals::GetParameters()->MAYHEM_IMPROVEMENT_PILLAGED();
    m_currentMayhem += newMayhem;

    GameCore::Interfaces::ILogFile1 * log =
        Context::Globals::GetLogging()->GetLogFile(AI_MAYHEM_TRACKER);
    if (log) {
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f",
            Context::Globals::GetGame()->GetCurrentGameTurn(),
            "Improvement Pillaged", -1, "", plot->GetOwner(),
            Definitions::GetImprovementDefinitions().At(static_cast<unsigned>(improvement))->GetImprovementType(),
            newMayhem, m_currentMayhem);
    }
}

// Linux XP2 RVA 0x20f55b0
void MayhemTracker::LogDistrictPillageEvent(const GameCore::District::Instance * district) {
    float newMayhem = Context::Globals::GetParameters()->MAYHEM_BUILDING_PILLAGED();
    m_currentMayhem += newMayhem;

    GameCore::Interfaces::ILogFile1 * log =
        Context::Globals::GetLogging()->GetLogFile(AI_MAYHEM_TRACKER);
    if (log) {
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f",
            Context::Globals::GetGame()->GetCurrentGameTurn(),
            "District Pillaged", -1, "", district->GetOwner(),
            Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(district->GetType()))->GetDistrictType(),
            newMayhem, m_currentMayhem);
    }
}

// Linux XP2 RVA 0x20f51d0
void MayhemTracker::LogWarDeclaration(const GameCore::Player::Instance * attacker,
                                      const GameCore::Player::Instance * defender,
                                      GameCore::WarTypes warType) {
    float newMayhem = static_cast<float>(
        Context::Globals::GetParameters()->MAYHEM_DECLARATION_OF_WAR());
    if (attacker->IsBarbarian() || defender->IsBarbarian())
        return;
    if (static_cast<unsigned>(warType) == 0x4396d725u)
        newMayhem += newMayhem;
    else if (static_cast<unsigned>(warType) == 0x73b8c966u)
        newMayhem *= 0.5f;
    m_currentMayhem += newMayhem;

    GameCore::Interfaces::ILogFile1 * log =
        Context::Globals::GetLogging()->GetLogFile(AI_MAYHEM_TRACKER);
    if (log) {
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f",
            Context::Globals::GetGame()->GetCurrentGameTurn(),
            "Declare war", attacker->GetID(), "", defender->GetID(), "",
            newMayhem, m_currentMayhem);
    }
}

// Linux XP2 RVA 0x20f4c60
void MayhemTracker::LogDeath(const GameCore::District::Instance * attacker,
                             const GameCore::Unit::Instance * deadUnit) {
    float newMayhem = Context::Globals::GetParameters()->MAYHEM_UNIT_DEATH();
    m_currentMayhem += newMayhem;

    GameCore::Interfaces::ILogFile1 * log =
        Context::Globals::GetLogging()->GetLogFile(AI_MAYHEM_TRACKER);
    if (log) {
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f",
            Context::Globals::GetGame()->GetCurrentGameTurn(), "Death",
            attacker->GetOwner(),
            Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(attacker->GetType()))->GetDistrictType(),
            deadUnit->GetOwner(),
            Definitions::GetUnitDefinitions().At(static_cast<unsigned>(deadUnit->GetType()))->GetUnitType(),
            newMayhem, m_currentMayhem);
    }
}

// Linux XP2 RVA 0x20f4af0
void MayhemTracker::LogDeath(const GameCore::Unit::Instance * attacker,
                             const GameCore::Unit::Instance * deadDefender) {
    float newMayhem = Context::Globals::GetParameters()->MAYHEM_UNIT_DEATH();
    bool involvesBarbarians = attacker->IsBarbarian() || deadDefender->IsBarbarian();
    const char * deathType = involvesBarbarians ? "Barb Death" : "Death";
    if (involvesBarbarians)
        newMayhem = Context::Globals::GetParameters()->MAYHEM_UNIT_DEATH_WITH_BARBARIANS();
    m_currentMayhem += newMayhem;

    GameCore::Interfaces::ILogFile1 * log =
        Context::Globals::GetLogging()->GetLogFile(AI_MAYHEM_TRACKER);
    if (log) {
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f",
            Context::Globals::GetGame()->GetCurrentGameTurn(), deathType,
            attacker->GetOwner(),
            Definitions::GetUnitDefinitions().At(static_cast<unsigned>(attacker->GetType()))->GetUnitType(),
            deadDefender->GetOwner(),
            Definitions::GetUnitDefinitions().At(static_cast<unsigned>(deadDefender->GetType()))->GetUnitType(),
            newMayhem, m_currentMayhem);
    }
}

// Linux XP2 RVA 0x20f4750
void MayhemTracker::LogCombatEvent(const GameCore::Combat::Results & results) {
    using GameCore::Combat::CombatMemberTypes;
    bool involvesBarbarians;
    float newMayhem = Context::Globals::GetParameters()->MAYHEM_UNIT_COMBAT();
    const GameCore::Unit::Instance * attackingUnit =
        results.GetUnit(static_cast<CombatMemberTypes>(0));
    const GameCore::Unit::Instance * defendingUnit =
        results.GetUnit(static_cast<CombatMemberTypes>(1));
    const GameCore::Unit::Instance * interceptorUnit =
        results.GetUnit(static_cast<CombatMemberTypes>(2));
    const GameCore::District::Instance * attackingDistrict =
        results.GetDistrict(static_cast<CombatMemberTypes>(0));
    const GameCore::District::Instance * defendingDistrict =
        results.GetDistrict(static_cast<CombatMemberTypes>(1));

    GameCore::PlayerTypes attackingPlayer;
    if (attackingUnit)
        attackingPlayer = attackingUnit->GetOwner();
    else
        attackingPlayer = attackingDistrict->GetOwner();

    GameCore::PlayerTypes defendingPlayer;
    if (defendingUnit) {
        defendingPlayer = defendingUnit->GetOwner();
    } else if (defendingDistrict) {
        defendingPlayer =
            results.GetCombatMember(static_cast<CombatMemberTypes>(1))->GetPlayer();
    } else {
        const GameCore::Map::Plot::Instance * plot =
            Context::Globals::GetMap()->GetPlot(results.GetLocation());
        defendingPlayer = plot ? plot->GetOwner() : static_cast<GameCore::PlayerTypes>(-1);
    }

    involvesBarbarians =
        GameCore::Player::Manager::GetInstance().IsBarbarian(attackingPlayer)
        || GameCore::Player::Manager::GetInstance().IsBarbarian(defendingPlayer);
    const char * combatType = "Combat";
    if (involvesBarbarians) {
        newMayhem =
            Context::Globals::GetParameters()->MAYHEM_UNIT_COMBAT_WITH_BARBARIANS();
        combatType = "Barb Combat";
    }
    m_currentMayhem += newMayhem;

    GameCore::Interfaces::ILogFile1 * log =
        Context::Globals::GetLogging()->GetLogFile(AI_MAYHEM_TRACKER);
    if (log) {
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f",
            Context::Globals::GetGame()->GetCurrentGameTurn(), combatType,
            attackingPlayer,
            attackingUnit
                ? Definitions::GetUnitDefinitions()
                    .At(static_cast<unsigned>(attackingUnit->GetType()))->GetUnitType()
                : "District",
            defendingPlayer,
            defendingUnit
                ? Definitions::GetUnitDefinitions()
                    .At(static_cast<unsigned>(defendingUnit->GetType()))->GetUnitType()
                : "District",
            newMayhem, m_currentMayhem);
    }

    if (attackingUnit && defendingUnit) {
        if (defendingUnit->IsDead())
            LogDeath(attackingUnit, defendingUnit);
        else if (attackingUnit->IsDead())
            LogDeath(defendingUnit, attackingUnit);
    } else if (defendingUnit && attackingDistrict) {
        if (defendingUnit->IsDead())
            LogDeath(attackingDistrict, defendingUnit);
        else if (attackingDistrict->HasMaxDamage())
            LogDeath(defendingUnit, attackingDistrict, defendingPlayer);
    } else if (attackingUnit && defendingDistrict) {
        if (defendingDistrict->HasMaxDamage())
            LogDeath(attackingUnit, defendingDistrict, defendingPlayer);
        else if (attackingUnit->IsDead())
            LogDeath(defendingDistrict, attackingUnit);
    }

    (void) interceptorUnit;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x20f4610
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::MayhemTracker & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableCopy.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"

#include "Reconstruction/inc/GameCore/AI/BehaviorTree/Functions.hpp"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Reconstruction/inc/GameCore/AI/Lists/Functions.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PlotEvalCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TriggeredBehaviorTree.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/Blackboard.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAiAnalyzers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameEffectAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionBestOption.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/TradeItem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/DiscussionEmergency.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderCivilizations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/ResolutionEras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionEvaluators.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiEvent.parts/AiEvent.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AllowedMove.parts/AllowedMove.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostHandler.parts/BoostHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.parts/BoostName.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.parts/Discussion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.parts/GovernorPromotion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/Leader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PlotEvalCondition.parts/PlotEvalCondition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TriggeredBehaviorTree.parts/TriggeredBehaviorTree.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Reconstruction/auto/GameCore/Interfaces/IEngineUtility1.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentProcessor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"

namespace Platform {

class JobManager {
public:
    static JobListHandle CreateJobList();
    static void FreeJobList(JobListHandle);
    static void PushJobOntoList(JobListHandle, Job *, JobSet *, JobID);
    static void SpawnList(JobListHandle);
};

} // namespace Platform

namespace GameCore::AI {

int GlobalAi::s_barbarianLeader = -1;

// Linux XP2 RVA 0x20f59a0
GlobalAi::GlobalAi()
    : m_syncArchive(*this, AutoVariableString("GlobalAI"), AutoVariable::GetSyncManager()),
      m_yieldAdvantage(AutoVariableString("m_yieldAdvantage"), m_syncArchive),
      m_yieldError(AutoVariableString("m_yieldError"), m_syncArchive),
      m_numStartingCities(AutoVariableString("m_numStartingCities"), m_syncArchive, 0u, false),
      m_processingAis(AutoVariableString("m_processingAis"), m_syncArchive, 0, false),
      m_defaultAiDiscount(AutoVariableString("m_defaultAiDiscount"), m_syncArchive, FixedPoint{2}, false),
      m_valueHorizons(AutoVariableString("m_valueHorizons"), m_syncArchive),
      m_mayhemTracker(AutoVariableString("m_mayhemTracker"), m_syncArchive),
      m_controlFactory(AutoVariableString("m_controlFactory"), m_syncArchive),
      m_aiJobList(0) {
    m_eState = InitializationState::UNINITIALIZED;
    m_bJobsRunning = false;
    m_bJobsReleasedGameCoreLock = false;
    s_barbarianLeader = -1;
}

// Linux XP2 RVA 0x20f50a0
void MayhemTracker::LogNuclearLaunch(const Unit::Instance* attacker, const Map::Plot::Instance*, WMDTypes) {
    const float amount = Context::Globals::GetParameters()->MAYHEM_NUCLEAR_LAUNCH();
    m_currentMayhem += amount;
    if (auto* log = Context::Globals::GetLogging()->GetLogFile(AI_MAYHEM_TRACKER)) {
        if (attacker) {
            log->Message("%d, %s, %d, %s, , , %2.1f, %3.1f",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), "Nuclear Strike",
                         static_cast<int>(attacker->GetOwner()),
                         Definitions::GetUnitDefinitions().At(static_cast<uint>(attacker->GetType()))->GetUnitType(),
                         amount, m_currentMayhem);
        } else {
            log->Message("%d, %s, No Unit, No Unit, , , %2.1f, %3.1f",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), "Nuclear Strike", amount, m_currentMayhem);
        }
    }
}

// Linux XP2 RVA 0x20f9a40
void GlobalAi::InitializeModifierAnalyzers() {
    if (!Context::Globals::GetGame()) return;

    const auto& databaseUtility = Context::Globals::GetGame()->GetGameEffects()->GetDatabaseUtility();
    const auto& alliances = Definitions::GetAllianceDefinitions();
    for (int i = 0; i < 4; ++i)
        m_allianceModifiers[i].reserve(alliances.GetCount());
    const char* modQuery = GameEffects::DatabaseUtility::GetAllianceModifiersSql();
    for (const auto& allianceDef : alliances) {
        ::String::Basic level;
        for (int i = 0; i < 4; ++i) {
            level.Format("%d", i + 1);
            auto modifiers = databaseUtility.GetModifierDefinitions(
                modQuery, allianceDef->GetAllianceType(), level.c_str());
            auto& modifierList = m_allianceModifiers[i].emplace_back();
            modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
            for (const auto& mod : modifiers) {
                auto& analyzer = modifierList.emplace_back();
                m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
            }
        }
    }

    const auto& buildings = Definitions::GetBuildingDefinitions();
    m_buildingModifiers.reserve(buildings.GetCount());
    modQuery = GameEffects::DatabaseUtility::GetBuildingModifiersSql();
    for (const auto& buildingDef : buildings) {
        auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, buildingDef->GetBuildingType());
        auto& modifierList = m_buildingModifiers.emplace_back();
        modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
        for (const auto& mod : modifiers) {
            auto& analyzer = modifierList.emplace_back();
            m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
        }
    }

    const auto& commemorations = Definitions::GetCommemorationTypeDefinitions();
    m_commemorationModifiers.reserve(commemorations.GetCount());
    modQuery = GameEffects::DatabaseUtility::GetCommemorationModifiersSql();
    for (const auto& commemorationDef : commemorations) {
        auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, commemorationDef->GetCommemorationType());
        auto& modifierList = m_commemorationModifiers.emplace_back();
        modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
        for (const auto& mod : modifiers) {
            auto& analyzer = modifierList.emplace_back();
            m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
        }
    }

    const auto& congressResolutions = Definitions::GetResolutionDefinitions();
    m_congressResolutionOptOneModifiers.reserve(congressResolutions.GetCount());
    m_congressResolutionOptTwoModifiers.reserve(congressResolutions.GetCount());
    modQuery = GameEffects::DatabaseUtility::GetCongressResolutionModifiersSql();
    for (const auto& resolutionDef : congressResolutions) {
        auto modifiers = databaseUtility.GetModifierDefinitions(
            modQuery, resolutionDef->GetResolutionType(), "1");
        auto& modifierOneList = m_congressResolutionOptOneModifiers.emplace_back();
        modifierOneList.reserve(static_cast<unsigned int>(modifiers.size()));
        for (const auto& mod : modifiers) {
            auto& analyzer = modifierOneList.emplace_back();
            m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
        }

        modifiers = databaseUtility.GetModifierDefinitions(
            modQuery, resolutionDef->GetResolutionType(), "2");
        auto& modifierTwoList = m_congressResolutionOptTwoModifiers.emplace_back();
        modifierTwoList.reserve(static_cast<unsigned int>(modifiers.size()));
        for (const auto& mod : modifiers) {
            auto& analyzer = modifierTwoList.emplace_back();
            m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
        }
    }

    const auto& districts = Definitions::GetDistrictDefinitions();
    m_districtModifiers.reserve(districts.GetCount());
    modQuery = GameEffects::DatabaseUtility::GetDistrictModifiersSql();
    for (const auto& districtDef : districts) {
        auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, districtDef->GetDistrictType());
        auto& modifierList = m_districtModifiers.emplace_back();
        modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
        for (const auto& mod : modifiers) {
            auto& analyzer = modifierList.emplace_back();
            m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
        }
    }

    const auto& governors = Definitions::GetGovernorDefinitions();
    m_governorModifiers.reserve(governors.GetCount());
    modQuery = GameEffects::DatabaseUtility::GetGovernorModifiersSql();
    for (const auto& governorDef : governors) {
        auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, governorDef->GetGovernorType());
        auto& modifierList = m_governorModifiers.emplace_back();
        modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
        for (const auto& mod : modifiers) {
            auto& analyzer = modifierList.emplace_back();
            m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
        }
    }

    const auto& govPromotions = Definitions::GetGovernorPromotionDefinitions();
    m_governorPromotionModifiers.reserve(govPromotions.GetCount());
    modQuery = GameEffects::DatabaseUtility::GetGovernorPromotionsModifiersSql();
    for (const auto& promotionDef : govPromotions) {
        auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, promotionDef->GetGovernorPromotionType());
        auto& modifierList = m_governorPromotionModifiers.emplace_back();
        modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
        for (const auto& mod : modifiers) {
            auto& analyzer = modifierList.emplace_back();
            m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
        }
    }

    const auto& improvements = Definitions::GetImprovementDefinitions();
    m_improvementModifiers.reserve(improvements.GetCount());
    modQuery = GameEffects::DatabaseUtility::GetImprovementModifiersSql();
    for (const auto& improvementDef : improvements) {
        auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, improvementDef->GetImprovementType());
        auto& modifierList = m_improvementModifiers.emplace_back();
        modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
        for (const auto& mod : modifiers) {
            auto& analyzer = modifierList.emplace_back();
            m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
        }
    }

    const auto& leaders = Definitions::GetLeaderDefinitions();
    m_playerModifiers.reserve(leaders.GetCount());
    modQuery = GameEffects::DatabaseUtility::GetPlayerTraitModifiersSql();
    for (const auto& leaderDef : leaders) {
        auto& modifierList = m_playerModifiers.emplace_back();
        int numCivsForLeader = 0;
        for (const auto& civilizationDef : leaderDef->GetCivilizationCollection()) {
            if (numCivsForLeader++ != 0) break;
            auto modifiers = databaseUtility.GetModifierDefinitions(
                modQuery, leaderDef->GetLeaderType(), civilizationDef->GetCivilizationType());
            modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
            for (const auto& mod : modifiers) {
                auto& analyzer = modifierList.emplace_back();
                m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
            }
        }
    }

    const auto& projects = Definitions::GetProjectDefinitions();
    m_projectModifiers.reserve(projects.GetCount());
    modQuery = GameEffects::DatabaseUtility::GetProjectModifiersSql();
    for (const auto& projectDef : projects) {
        auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, projectDef->GetProjectType());
        auto& modifierList = m_projectModifiers.emplace_back();
        modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
        for (const auto& mod : modifiers) {
            auto& analyzer = modifierList.emplace_back();
            m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
        }
    }

    const auto& policies = Definitions::GetPolicyDefinitions();
    m_policyModifiers.reserve(policies.GetCount());
    modQuery = GameEffects::DatabaseUtility::GetPolicyModifiersSql();
    for (const auto& policyDef : policies) {
        auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, policyDef->GetPolicyType());
        auto& modifierList = m_policyModifiers.emplace_back();
        modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
        for (const auto& mod : modifiers) {
            auto& analyzer = modifierList.emplace_back();
            m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
        }
    }

    const auto& units = Definitions::GetUnitDefinitions();
    m_unitAbilityModifiers.reserve(units.GetCount());
    modQuery = GameEffects::DatabaseUtility::GetUnitAbilityModifiersForUnitSql();
    for (const auto& unitDef : units) {
        auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, unitDef->GetUnitType());
        auto& modifierList = m_unitAbilityModifiers.emplace_back();
        modifierList.reserve(static_cast<unsigned int>(modifiers.size()));
        for (const auto& mod : modifiers) {
            auto& analyzer = modifierList.emplace_back();
            m_gameEffectsAnalyzer.InitializeModifierAnalysis(mod, analyzer);
        }
    }
}

// Linux XP2 RVA 0x20f6b10
void GlobalAi::Initialize() {
    m_eState = InitializationState::INITIALIZING;
    s_barbarianLeader = -1;
    InitializeIndices();
    BehaviorTree::InitializeBehaviorTreeNodeIndices();
    Operation::OperationEvaluator::StartupGame();
    m_aiJobList = Platform::JobManager::CreateJobList();
    m_controlFactory.edit().Initialize();
    m_unitEfficiencies.Initialize();
    m_boostSupport.Initialize();
    m_congressSupport.Initialize();
    m_diplomaticSupport.Initialize();
    m_operationsSupport.Initialize();
    m_victorySupport.Initialize();
    m_mayhemTracker.edit().Reset(*this);
    m_diplomaticActionEvaluators.reset(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.cpp",
        535, 0x33, 0) DiplomaticActionEvaluators());
    m_diplomaticActionEvaluators->Initialize();
    m_processingAis = 0;
    m_defaultAiDiscount = Rules::Economic::Get().AdjustForGameSpeedInverted(
        FixedPoint{Context::Globals::GetParameters()->AI_DISCOUNT_RATE()});
    m_valueHorizons.edit().assign(4, 0);
    m_valueHorizons.edit()[0] = Rules::Economic::Get().AdjustForGameSpeed(50);
    m_valueHorizons.edit()[1] = Rules::Economic::Get().AdjustForGameSpeed(100);
    m_valueHorizons.edit()[2] = Rules::Economic::Get().AdjustForGameSpeed(200);
    m_valueHorizons.edit()[3] = 50;
    const int yieldCount = Definitions::GetYieldDefinitions().GetCount();
    m_yieldAdvantage.edit().assign(yieldCount, FixedPoint{0.0f});
    m_yieldError.edit().assign(yieldCount, FixedPoint{0.0f});

    m_citySettlementQuery.Initialize("SettlementPreferences", "PreferenceType", 0,
        Definitions::GetSettlementPreferenceDefinitions(),
        // Linux XP2 RVA 0x20fb320
        [](Player::Instance& player) -> auto& {
            return player.GetGrandStrategicAI().EditSettlementValues();
        });
    m_citySpecializationQuery.Initialize("AiBuildSpecializations", "SpecializationType", 0,
        Definitions::GetAiBuildSpecializationDefinitions(), {});
    m_favoredAgendaQuery.Initialize("Agendas", "AgendaType", 0,
        Definitions::GetAgendaDefinitions(),
        // Linux XP2 RVA 0x20fb3e0
        [](Player::Instance& player) -> auto& {
            return player.GetGrandStrategicAI().EditFavoredAgendas();
        });
    m_favoredCivicQuery.Initialize("Civics", "CivicType", false,
        Definitions::GetCivicDefinitions(), {});
    m_favoredPolicyQuery.Initialize("Policies", "PolicyType", false,
        Definitions::GetPolicyDefinitions(), {});
    m_favoredTechQuery.Initialize("Technologies", "TechnologyType", false,
        Definitions::GetTechnologyDefinitions(),
        // Linux XP2 RVA 0x20fb4a0
        [](Player::Instance& player) -> auto& {
            return player.GetResearchAI().EditFavoredTechs();
        });
    m_savingsQuery.Initialize("SavingTypes", "SavingType", 0,
        Definitions::GetSavingTypeDefinitions(), {});
    m_cityTriggersQuery.Initialize("CityEvents", "EventType", ::String::Basic(nullptr),
        Definitions::GetCityEventDefinitions(), {});

    const auto& projects = Definitions::GetProjectDefinitions();
    m_favoredProjectQuery.Initialize("Projects", "ProjectType", "Projects", 0,
        // Linux XP2 RVA 0x20fb680
        [&projects] { return projects.GetCount(); },
        // Linux XP2 RVA 0x20fb780
        [&projects](int row) { return projects.AtRow(row)->GetCollectionIndex(); },
        [](::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x20fb910
        [](Database::IDatabaseQuery1* query, int& value, bool remove) {
            value += (remove ? -1 : 1) * (Lists::GetQueryVal<bool>(query) ? 1 : -1);
        },
        // Linux XP2 RVA 0x20fb9f0
        [](Player::Instance& player) -> auto& {
            return player.GetGrandStrategicAI().EditFavoredProjects();
        });

    const auto& resolutions = Definitions::GetResolutionDefinitions();
    m_favoredResolutionQuery.Initialize("Resolutions", "ResolutionType", "Resolutions", 0,
        // Linux XP2 RVA 0x20fbbd0
        [&resolutions] { return resolutions.GetCount(); },
        // Linux XP2 RVA 0x20fbcd0
        [&resolutions](int row) { return resolutions.AtRow(row)->GetCollectionIndex(); },
        [](::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x20fbe60
        [](Database::IDatabaseQuery1* query, int& value, bool remove) {
            value += (remove ? -1 : 1) * (Lists::GetQueryVal<bool>(query) ? 1 : -1);
        },
        // Linux XP2 RVA 0x20fbf40
        [](Player::Instance& player) -> auto& {
            return player.GetCultureAI().EditFavoredResolutions();
        });

    const auto& discussions = Definitions::GetDiscussionDefinitions();
    m_favoredDiscussionQuery.Initialize("Discussions", "DiscussionType", "Discussions", 0,
        // Linux XP2 RVA 0x20fc120
        [&discussions] { return discussions.GetCount(); },
        // Linux XP2 RVA 0x20fc220
        [&discussions](int row) { return discussions.AtRow(row)->GetCollectionIndex(); },
        [](::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x20fc3b0
        [](Database::IDatabaseQuery1* query, int& value, bool remove) {
            value += (remove ? -1 : 1) * (Lists::GetQueryVal<bool>(query) ? 1 : -1);
        },
        // Linux XP2 RVA 0x20fc490
        [](Player::Instance& player) -> auto& {
            return player.GetCultureAI().EditFavoredDiscussions();
        });

    m_playerPseudoYieldBonusQuery.Initialize("PseudoYields", "PseudoYieldType", FixedPoint{0},
        Definitions::GetPseudoYieldDefinitions(),
        // Linux XP2 RVA 0x20fc550
        [](Player::Instance& player) -> auto& {
            return player.GetGrandStrategicAI().GetPseudoyieldPriorityBoosts();
        });
    m_scoutUseQuery.Initialize("AiScoutUses", "ScoutUseType", FixedPoint{0},
        Definitions::GetAiScoutUseDefinitions(),
        // Linux XP2 RVA 0x20fc610
        [](Player::Instance& player) -> auto& { return player.GetMilitaryAI().GetScoutUses(); });
    m_playerYieldBonusQuery.Initialize("Yields", "YieldType", FixedPoint{0},
        Definitions::GetYieldDefinitions(),
        // Linux XP2 RVA 0x20fc6d0
        [](Player::Instance& player) -> auto& {
            return player.GetGrandStrategicAI().GetYieldPriorityBoosts();
        });
    m_unitPreferenceQuery.Initialize("UnitPromotionClasses", "PromotionClassType", FixedPoint{1},
        Definitions::GetUnitPromotionClassDefinitions(), {});
    m_playerYieldSensitivityQuery.Initialize("Yields", "YieldType", "YieldSensitivities", FixedPoint{0},
        Definitions::GetYieldDefinitions(),
        // Linux XP2 RVA 0x20fc790
        [](Player::Instance& player) -> auto& {
            return player.GetGrandStrategicAI().GetYieldSensitivities();
        });

    if (Context::Globals::GetGame()) {
        auto& signals = Context::Globals::GetGame()->GetSignals();
        signals.OnCombatOccurred.Unsubscribe(m_combatHandle);
        m_combatHandle = signals.OnCombatOccurred.Subscribe(
            // Linux XP2 RVA 0x20fc870
            [this](const Combat::Results& results) {
                m_mayhemTracker.edit().LogCombatEvent(results);
            });
        signals.OnWarDeclared.Unsubscribe(m_warHandle);
        m_warHandle = signals.OnWarDeclared.Subscribe(
            // Linux XP2 RVA 0x20fc960
            [this](const Player::Instance* attacker, const Player::Instance* defender,
                   WarTypes warType, bool) {
                m_mayhemTracker.edit().LogWarDeclaration(attacker, defender, warType);
            });
        signals.OnPlayerDenounced.Unsubscribe(m_denounceHandle);
        m_denounceHandle = signals.OnPlayerDenounced.Subscribe(
            // Linux XP2 RVA 0x20fca70
            [this](const Player::Instance* denouncer, const Player::Instance* denounced) {
                m_mayhemTracker.edit().LogDenouncement(denouncer, denounced);
            });
        signals.OnBuildingPillageChanged.Unsubscribe(m_buildingPillageHandle);
        m_buildingPillageHandle = signals.OnBuildingPillageChanged.Subscribe(
            // Linux XP2 RVA 0x20fcb70
            [this](const City::Instance* city, BuildingTypes building, bool pillaged) {
                if (pillaged) m_mayhemTracker.edit().LogBuildingPillageEvent(city, building);
            });
        signals.OnDistrictPillaged.Unsubscribe(m_districtPillageHandle);
        m_districtPillageHandle = signals.OnDistrictPillaged.Subscribe(
            // Linux XP2 RVA 0x20fcc80
            [this](District::Instance* district) {
                m_mayhemTracker.edit().LogDistrictPillageEvent(district);
            });
        signals.OnImprovementPillaged.Unsubscribe(m_pillageHandle);
        m_pillageHandle = signals.OnImprovementPillaged.Subscribe(
            // Linux XP2 RVA 0x20fcd70
            [this](Map::Plot::Instance* plot, ImprovementTypes improvement) {
                m_mayhemTracker.edit().LogPillageEvent(plot, improvement);
            });
        signals.OnPlayerDestroyed.Unsubscribe(m_playerLostHandle);
        m_playerLostHandle = signals.OnPlayerDestroyed.Subscribe(
            // Linux XP2 RVA 0x20fce70
            [this](Player::Instance* player) {
                m_mayhemTracker.edit().LogPlayerDestruction(player);
            });
        signals.OnUnitWMDStrike.Unsubscribe(m_nuclearLaunchHandle);
        m_nuclearLaunchHandle = signals.OnUnitWMDStrike.Subscribe(
            // Linux XP2 RVA 0x20fcf60
            [this](Unit::Instance* unit, const Map::Plot::Instance* plot, WMDTypes type) {
                m_mayhemTracker.edit().LogNuclearLaunch(unit, plot, type);
            });
        signals.OnPlayerIntroduced.Unsubscribe(m_playerIntroducedHandle);
        m_playerIntroducedHandle = signals.OnPlayerIntroduced.Subscribe(
            Message::Slot(this, &GlobalAi::OnPlayerIntroduced));
    }

    const auto& events = Definitions::GetAiEventDefinitions();
    const auto& triggeredTrees = Definitions::GetTriggeredBehaviorTreeDefinitions();
    m_triggeredBehaviorTreesQuery.Initialize("TriggeredBehaviorTrees", "TriggerType", "TriggeredTrees",
        TriggeredTreeInfo{},
        // Linux XP2 RVA 0x20fd160
        [&events] { return events.GetCount(); },
        // Linux XP2 RVA 0x20fd260
        [&triggeredTrees](int row) {
            return triggeredTrees.AtRow(row)->GetEventReference()->GetCollectionIndex();
        },
        [](::Types::Vector<TriggeredTreeInfo, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x20fd420
        [&triggeredTrees](Database::IDatabaseQuery1* query, TriggeredTreeInfo& info, bool remove) {
            if (remove) {
                info.TreeName.Empty();
                info.OpName.Empty();
            } else if (info.TreeName.IsEmpty() && info.OpName.IsEmpty()) {
                const auto* tree = triggeredTrees.AtRow(Lists::Handler<TriggeredTreeInfo>::GetIndexRow(query));
                info.TreeName = tree->GetTreeName();
                info.OpName = tree->GetOperationName();
                info.Priority = tree->GetPriority();
            }
        },
        // Linux XP2 RVA 0x20fd580
        [](Player::Instance& player) -> auto& {
            return player.GetBehaviorTreeManager().EditTriggeredTrees();
        });

    const auto& buildings = Definitions::GetBuildingDefinitions();
    m_favoredWonderQuery.Initialize("Buildings", "BuildingType", "Buildings", 0,
        // Linux XP2 RVA 0x20fd760
        [&buildings] { return buildings.GetCount(); },
        // Linux XP2 RVA 0x20fd860
        [&buildings](int row) { return buildings.AtRow(row)->GetCollectionIndex(); },
        [](::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x20fd9f0
        [](Database::IDatabaseQuery1* query, int& value, bool remove) {
            value += (remove ? -1 : 1) * (Lists::GetQueryVal<bool>(query) ? 1 : -1);
        }, {});

    const auto& districts = Definitions::GetDistrictDefinitions();
    m_favoredDistrictQuery.Initialize("Districts", "DistrictType", "Districts", 0,
        // Linux XP2 RVA 0x20fdbf0
        [&districts] { return districts.GetCount(); },
        // Linux XP2 RVA 0x20fdcf0
        [&districts](int row) { return districts.AtRow(row)->GetCollectionIndex(); },
        [](::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x20fde80
        [](Database::IDatabaseQuery1* query, int& value, bool remove) {
            value += (remove ? -1 : 1) * (Lists::GetQueryVal<bool>(query) ? 1 : -1);
        },
        // Linux XP2 RVA 0x20fdf60
        [](Player::Instance& player) -> auto& {
            return player.GetGrandStrategicAI().GetCityPlanner().EditDistrictPreferences();
        });

    const auto& commemorations = Definitions::GetCommemorationTypeDefinitions();
    m_favoredCommemorationsQuery.Initialize("CommemorationTypes", "CommemorationType", "Commemorations", 0,
        // Linux XP2 RVA 0x20fe150
        [&commemorations] { return commemorations.GetCount(); },
        // Linux XP2 RVA 0x20fe250
        [&commemorations](int row) { return commemorations.AtRow(row)->GetCollectionIndex(); },
        [](::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x20fe3e0
        [](Database::IDatabaseQuery1* query, int& value, bool remove) {
            value += (remove ? -1 : 1) * (Lists::GetQueryVal<bool>(query) ? 1 : -1);
        },
        // Linux XP2 RVA 0x20fe4c0
        [](Player::Instance& player) -> auto& {
            return player.GetGrandStrategicAI().EditFavoredCommemorations();
        });

    const auto& alliances = Definitions::GetAllianceDefinitions();
    m_favoredAllianceQuery.Initialize("Alliances", "AllianceType", "Alliances", DiplomaticPreference::NEUTRAL,
        // Linux XP2 RVA 0x20fe6a0
        [&alliances] { return alliances.GetCount(); },
        // Linux XP2 RVA 0x20fe7a0
        [&alliances](int row) { return alliances.AtRow(row)->GetCollectionIndex(); },
        [](::Types::Vector<DiplomaticPreference, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x20fe930
        [](Database::IDatabaseQuery1* query, DiplomaticPreference& value, bool remove) {
            value = Lists::GetQueryVal<bool>(query) != remove
                ? DiplomaticPreference::FAVORED : DiplomaticPreference::DISFAVORED;
        },
        // Linux XP2 RVA 0x20fea10
        [](Player::Instance& player) -> auto& {
            return player.GetDiplomaticAI().EditAlliancePreferences().edit();
        });

    const auto& actions = Definitions::GetDiplomaticActionDefinitions();
    m_favoredDiploActionQuery.Initialize("DiplomaticActions", "DiplomaticActionType", "DiplomaticActions", 0,
        // Linux XP2 RVA 0x20fec00
        [&actions] { return actions.GetCount(); },
        // Linux XP2 RVA 0x20fed00
        [&actions](int row) { return actions.AtRow(row)->GetCollectionIndex(); },
        [](::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x20fee90
        [](Database::IDatabaseQuery1* query, int& value, bool remove) {
            value += (remove ? -1 : 1) * (Lists::GetQueryVal<bool>(query) ? 1 : -1);
        },
        // Linux XP2 RVA 0x20fef70
        [](Player::Instance& player) -> auto& {
            return player.GetDiplomaticAI().EditDiplomaticPreferences();
        });

    const auto& conditions = Definitions::GetPlotEvalConditionDefinitions();
    m_citySiteQuery.Initialize("PlotEvalConditions", "ConditionType", "PlotEvaluations", CitySiteEvaluation{},
        // Linux XP2 RVA 0x20ff160
        [&conditions] { return conditions.GetCount(); },
        // Linux XP2 RVA 0x20ff260
        [&conditions](int row) { return conditions.AtRow(row)->GetCollectionIndex(); },
        // Linux XP2 RVA 0x20ff370
        [&conditions](::Types::Vector<CitySiteEvaluation, ::Types::LinearAlloc::Default<1, 0> >& list) {
            for (unsigned int i = 0; i < conditions.GetCount(); ++i)
                list[i].Initialize(i);
        },
        // Linux XP2 RVA 0x20ff480
        [](Database::IDatabaseQuery1* query, CitySiteEvaluation& site, bool remove) {
            int delta = Lists::GetQueryVal<int>(query);
            delta = remove ? -delta : delta;
            if (Lists::GetQueryVal<bool>(query))
                site.ThresholdValue += delta;
            else
                site.Value += delta;
            site.AddSubValue(delta, Lists::GetQueryVal<::String::Basic>(query));
            site.TooltipString = Lists::GetTooltipString(query).IsEmpty()
                ? site.TooltipString : Lists::GetTooltipString(query);
        },
        // Linux XP2 RVA 0x20ff630
        [](Player::Instance& player) -> auto& {
            return player.GetGrandStrategicAI().GetCityPlanner().GetSettlePreferences();
        });

    const auto& boostNames = Definitions::GetBoostNameDefinitions();
    const auto& boostHandlers = Definitions::GetBoostHandlerDefinitions();
    m_techBoostSupportQuery.Initialize("BoostHandlers", "HandlerId", "TechBoosts", BoostSupport{},
        // Linux XP2 RVA 0x20ff830
        [&boostNames] { return boostNames.GetCount(); },
        // Linux XP2 RVA 0x20ff930
        [&boostHandlers](int row) {
            return boostHandlers.AtRow(row)->GetBoostTypeReference()->GetBoostValue();
        },
        [](::Types::Vector<BoostSupport, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x20ffaf0
        [&boostHandlers](Database::IDatabaseQuery1* query, BoostSupport& support, bool) {
            const auto* handler = boostHandlers.AtRow(Lists::Handler<BoostSupport>::GetIndexRow(query));
            support.BehaviorTreeName.Assign(handler->GetBehaviorTree());
            support.OperationNameHash = handler->GetOperationNameHash();
            support.UniquenessHash = handler->GetUniquenessTagHash();
            support.TestFunctionHash = handler->GetWinnowFunctionHash();
        }, {});

    const auto& moves = Definitions::GetAllowedMoveDefinitions();
    m_homelandMoveQuery.Initialize("AllowedMoves", "AllowedMoveType", "Homeland", -1,
        // Linux XP2 RVA 0x20ffd20
        [&moves] { return moves.GetCount(); },
        // Linux XP2 RVA 0x20ffe20
        [&moves](int row) { return moves.AtRow(row)->GetCollectionIndex(); },
        [](::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x20fffb0
        [](Database::IDatabaseQuery1* query, int& priority, bool) {
            const int value = Lists::GetQueryVal<int>(query) > 0
                ? Lists::GetQueryVal<int>(query) : Lists::Handler<int>::GetRow(query);
            priority += value;
        }, {});
    m_tacticalMoveQuery.Initialize("AllowedMoves", "AllowedMoveType", "Tactics", -1,
        // Linux XP2 RVA 0x21001b0
        [&moves] { return moves.GetCount(); },
        // Linux XP2 RVA 0x21002b0
        [&moves](int row) { return moves.AtRow(row)->GetCollectionIndex(); },
        [](::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x2100440
        [](Database::IDatabaseQuery1* query, int& priority, bool) {
            const int value = Lists::GetQueryVal<int>(query) > 0
                ? Lists::GetQueryVal<int>(query) : Lists::Handler<int>::GetRow(query);
            priority += value;
        }, {});

    const auto& operationTypes = Definitions::GetAiOperationTypeDefinitions();
    m_operationsQuery.Initialize("AiOperationTypes", "OperationType", 0,
        Definitions::GetAiOperationTypeDefinitions(),
        // Linux XP2 RVA 0x2100520
        [](Player::Instance& player) -> auto& {
            return player.GetMilitaryAI().GetAllowedOperationTypes();
        });
    m_perWarOperationsQuery.Initialize("AiOperationTypes", "OperationType", "PerWarOperationTypes", 0,
        // Linux XP2 RVA 0x2100700
        [&operationTypes] { return operationTypes.GetCount(); },
        // Linux XP2 RVA 0x2100800
        [&operationTypes](int row) { return operationTypes.AtRow(row)->GetCollectionIndex(); },
        [](::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> >&) {},
        // Linux XP2 RVA 0x2100990
        [](Database::IDatabaseQuery1* query, int& current, bool remove) {
            const int value = Lists::GetQueryVal<int>(query);
            current += remove ? -value : value;
        }, {});
    m_unitPriorityQuery.Initialize("Units", "UnitType", 0, Definitions::GetUnitDefinitions(), {});
    m_victoryStrategyQuery.Initialize("Strategies", "StrategyType", 0,
        Definitions::GetStrategyDefinitions(), {});

    InitArchive();
    m_eState = InitializationState::INITIALIZED;
}

// Linux XP2 RVA 0x20faff0
GameCore::FixedPoint GlobalAi::GetAverageYieldError(GameCore::YieldTypes yield) const {
    return m_yieldError.get()[static_cast<std::uint64_t>(static_cast<int>(yield))];
}

// Linux XP2 RVA 0x20fafc0
GameCore::FixedPoint GlobalAi::GetAverageYield(GameCore::YieldTypes yield) const {
    return m_yieldAdvantage.get()[static_cast<std::uint64_t>(static_cast<int>(yield))];
}

// Linux XP2 RVA 0x20faa30
void GlobalAi::WaitForJobs() {
    m_aiJobs.Wait(nullptr, 0);
    m_bJobsRunning = false;
    if (m_bJobsReleasedGameCoreLock) {
        Context::Globals::GetEngineUtility()->GetGameCoreLock();
    }
    m_bJobsReleasedGameCoreLock = false;
}

// Linux XP2 RVA 0x20fb070
void GlobalAi::RunJobs() {
    if (!m_bJobsRunning) {
        m_bJobsReleasedGameCoreLock = Context::Globals::GetEngineUtility()->HasGameCoreLock();
        if (m_bJobsReleasedGameCoreLock) {
            Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
        }
        m_bJobsRunning = true;
    }
    Platform::JobManager::SpawnList(m_aiJobList);
}

// Linux XP2 RVA 0x20fb020
void GlobalAi::SubmitJob(Platform::Job & job, const char * jobName) {
    const Platform::JobListHandle jobList = m_aiJobList;
    Platform::JobSet * pkJobSet = &m_aiJobs;
    Platform::JobID jobID(jobName, 31);
    Platform::JobManager::PushJobOntoList(jobList, &job, pkJobSet, jobID);
}

// Linux XP2 RVA 0x20fb0f0
GameCore::LeaderTypes GlobalAi::GetLeaderType(const GameCore::Player::Instance * player) {
    if (player->IsBarbarian()) {
        if (s_barbarianLeader < 0) {
            const GameCore::Definition::LeaderCollection & leaders = Definitions::GetLeaderDefinitions();
            for (auto it = leaders.begin(); it != leaders.end(); ++it) {
                if ((*it)->IsIsBarbarianLeader()) {
                    s_barbarianLeader = (*it)->GetCollectionIndex();
                    break;
                }
            }
        }
        return static_cast<GameCore::LeaderTypes>(s_barbarianLeader);
    }

    const GameCore::Configuration::Player::Instance & kConfig =
        Context::Globals::GetConfiguration()->GetPlayerConfiguration(
            static_cast<unsigned int>(player->GetID()));
    GameCore::LeaderTypes eLeaderType = kConfig.GetLeaderTypeID();
    return Types::GetIndex(eLeaderType);
}

// Linux XP2 RVA 0x20f9a10
void GlobalAi::InitializeAiSystems() {
    m_espionageManager.Initialize();
    m_religiousManager.Initialize();
}

// Linux XP2 RVA 0x20f9a30
void GlobalAi::InitializeAnalyzers() {
    InitializeModifierAnalyzers();
}

// Linux XP2 RVA 0x20fb200
const GameCore::AI::GlobalAi & GlobalAi::Get() {
    const GameCore::Game::Instance & game = GameCore::Game::Instance::Get();
    return game.GetGlobalAi();
}

// Linux XP2 RVA 0x20fb240
bool GlobalAi::IsInstanced() {
    if (!GameCore::Game::Instance::IsInstanced()) {
        return false;
    }
    const GameCore::Game::Instance & game = GameCore::Game::Instance::Get();
    return game.HasGlobalAi();
}

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include <cmath>

namespace GameCore::AI {

// Linux XP2 RVA 0x20fb210
const GlobalAi & GlobalAi::Get(const GameCore::Game::IInstance * pkGame) {
    return static_cast<const GameCore::Game::Instance *>(pkGame)->GetGlobalAi();
}

// Linux XP2 RVA 0x20fb260
bool GlobalAi::IsInstanced(const GameCore::Game::IInstance * pkGame) {
    return pkGame && static_cast<const GameCore::Game::Instance *>(pkGame)->HasGlobalAi();
}

// Linux XP2 RVA 0x20fb190
GameCore::AgendaTypes GlobalAi::GetHistoricalAgenda(const GameCore::Player::Instance * pkPlayer) {
    if (pkPlayer->IsBarbarian()) {
        return GameCore::AgendaTypes::NO_AGENDUM;
    }

    const auto * configuration = Context::Globals::GetConfiguration();
    const GameCore::AgendaTypes eAgendaType = configuration->GetPlayerConfiguration(
        static_cast<uint>(pkPlayer->GetID())).GetAgendaTypeID();
    if (static_cast<uint>(eAgendaType) + 1u <= 1u) {
        return GameCore::AgendaTypes::NO_AGENDUM;
    }

    const auto & agenda = Definitions::GetAgendaDefinitions().Find(static_cast<uint>(eAgendaType));
    if (agenda) return static_cast<GameCore::AgendaTypes>(agenda->GetCollectionIndex());
    return GameCore::AgendaTypes::NO_AGENDUM;
}

// Linux XP2 RVA 0x20f41d0
void GlobalAi::Write(Serialization::OStream & stream) const {
    const uint version = 4;
    stream << version;
    stream << m_numStartingCities;
    stream << m_mayhemTracker;
    stream << m_controlFactory;
    stream << m_espionageManager;
    stream << m_religiousManager;
    stream << m_defaultAiDiscount;
    stream << m_valueHorizons;
    Serialization::WriteIndexHashArray(stream, &m_yieldAdvantage.get().front(),
                                       Definitions::GetYieldDefinitions());
    Serialization::WriteIndexHashArray(stream, &m_yieldError.get().front(),
                                       Definitions::GetYieldDefinitions());
}

// Linux XP2 RVA 0x20fa820
void GlobalAi::Uninitialize() {
    m_eState = InitializationState::UNINITIALIZING;
    WaitForJobs();
    m_unitEfficiencies.Uninitialize();
    m_boostSupport.Uninitialize();
    m_operationsSupport.Uninitialize();
    m_victorySupport.Uninitialize();
    m_congressSupport.Uninitialize();
    m_diplomaticSupport.Uninitialize();
    Platform::JobManager::FreeJobList(m_aiJobList);
    m_aiJobList = 0;
    if (m_diplomaticActionEvaluators) {
        m_diplomaticActionEvaluators->Uninitialize();
        m_diplomaticActionEvaluators.reset();
    }
    m_espionageManager.Destroy();
    m_religiousManager.Destroy();
    m_yieldAdvantage.edit().clear();
    m_yieldError.edit().clear();
    m_favoredCivicQuery.Uninitialize();
    m_favoredPolicyQuery.Uninitialize();
    m_favoredTechQuery.Uninitialize();
    m_favoredWonderQuery.Uninitialize();
    m_triggeredBehaviorTreesQuery.Uninitialize();
    m_homelandMoveQuery.Uninitialize();
    m_savingsQuery.Uninitialize();
    m_tacticalMoveQuery.Uninitialize();
    m_techBoostSupportQuery.Uninitialize();
    m_cityTriggersQuery.Uninitialize();
    m_playerYieldBonusQuery.Uninitialize();
    m_playerYieldSensitivityQuery.Uninitialize();
    m_unitPreferenceQuery.Uninitialize();
    Operation::OperationEvaluator::ShutdownGame();
    m_combatHandle.Unsubscribe();
    m_warHandle.Unsubscribe();
    m_denounceHandle.Unsubscribe();
    m_buildingPillageHandle.Unsubscribe();
    m_districtPillageHandle.Unsubscribe();
    m_pillageHandle.Unsubscribe();
    m_playerLostHandle.Unsubscribe();
    m_nuclearLaunchHandle.Unsubscribe();
    m_playerIntroducedHandle.Unsubscribe();
    m_eState = InitializationState::UNINITIALIZED;
}

// Linux XP2 RVA 0x20f42d0
void GlobalAi::Read(Serialization::IStream & stream) {
    InitializeAnalyzers();
    uint version;
    stream >> version;
    stream >> m_numStartingCities;
    stream >> m_mayhemTracker;
    stream >> m_controlFactory;
    if (version > 1) {
        stream >> m_espionageManager;
    }
    stream >> m_religiousManager;
    Serialization::ReadVersioned(stream, m_defaultAiDiscount, version, 3, FixedPoint{2});
    Serialization::ReadVersioned(stream, m_valueHorizons, version, 3, m_valueHorizons);
    m_processingAis = 0;

    Serialization::ReadIndexHashArrayVersioned(
        stream, &m_yieldAdvantage.edit().front(), Definitions::GetYieldDefinitions(),
        version, 4, FixedPoint{0});
    Serialization::ReadIndexHashArrayVersioned(
        stream, &m_yieldError.edit().front(), Definitions::GetYieldDefinitions(),
        version, 4, FixedPoint{0});

    if (version < 4) {
        ::Types::Vector<float, ::Types::LinearAlloc::Default<1, 0> > yieldInfo;
        yieldInfo.assign(Definitions::GetYieldDefinitions().size(), 0.0f);
        Serialization::ReadIndexHashArray(stream, &yieldInfo.front(), Definitions::GetYieldDefinitions());
        for (uint i = 0; i < yieldInfo.size(); ++i) {
            m_yieldAdvantage.edit()[i] = FixedPoint{yieldInfo[i]};
        }
        Serialization::ReadIndexHashArray(stream, &yieldInfo.front(), Definitions::GetYieldDefinitions());
        for (uint i = 0; i < yieldInfo.size(); ++i) {
            m_yieldError.edit()[i] = FixedPoint{yieldInfo[i]};
        }
    }
    InitArchive();
}

// Linux XP2 RVA 0x20faa70
void GlobalAi::InitializeFromStartPositions() {
    const uint numYields = Definitions::GetYieldDefinitions().GetCount();
    m_numStartingCities = 0u;
    int numHexesChecked = 0;

    for (GameCore::Player::Instance * pkPlayer : GameCore::Player::Manager::GetInstance().GetAlive()) {
        if (pkPlayer->IsBarbarian()) {
            continue;
        }
        ++m_numStartingCities;
        const GameCore::PlayerTypes ePlayer = pkPlayer->GetID();
        const GameCore::PlotCoord kStartPlot = pkPlayer->GetStartingValues().GetLocation();
        for (int x = -1; x < 2; ++x) {
            for (int y = -1; y <= 1; ++y) {
                const GameCore::Map::Plot::Instance * plot =
                    Context::Globals::GetMap()->GetPlotFromDeltaWithRangeCheck(kStartPlot, x, y, 1);
                if (!plot) {
                    continue;
                }
                ++numHexesChecked;
                for (uint yield = 0; yield < numYields; ++yield) {
                    m_yieldAdvantage.edit()[yield] +=
                        plot->GetYield(static_cast<GameCore::YieldTypes>(yield), ePlayer, false);
                }
            }
        }
    }

    if (numHexesChecked > 0) {
        for (uint yield = 0; yield < numYields; ++yield) {
            m_yieldAdvantage.edit()[yield] /= FixedPoint{numHexesChecked};
        }
    }

    for (GameCore::Player::Instance * pkPlayer : GameCore::Player::Manager::GetInstance().GetAlive()) {
        if (pkPlayer->IsBarbarian()) {
            continue;
        }
        const GameCore::PlayerTypes ePlayer = pkPlayer->GetID();
        const GameCore::PlotCoord kStartPlot = pkPlayer->GetStartingValues().GetLocation();
        for (int x = -1; x < 2; ++x) {
            for (int y = -1; y < 2; ++y) {
                if (x != 0 && x == y) {
                    continue;
                }
                const GameCore::Map::Plot::Instance * plot =
                    Context::Globals::GetMap()->GetPlotAtHex(kStartPlot.x + x, kStartPlot.y + y);
                if (!plot || !numYields) {
                    continue;
                }
                for (uint yield = 0; yield < numYields; ++yield) {
                    const FixedPoint average = m_yieldAdvantage.edit()[yield];
                    const FixedPoint plotYield(
                        plot->GetYield(static_cast<GameCore::YieldTypes>(yield), ePlayer, false));
                    m_yieldError.edit()[yield] +=
                        (plotYield - average) * (plotYield - average);
                }
            }
        }
    }

    if (numHexesChecked < 2) {
        return;
    }
    for (uint yield = 0; yield < numYields; ++yield) {
        float value = m_yieldError.edit()[yield].AsFloat();
        value /= static_cast<float>(numHexesChecked - 1);
        value = std::sqrt(value);
        m_yieldError.edit()[yield] = value;
    }
}

// Linux XP2 RVA 0x20fb0d0
bool GlobalAi::HasAiPersonality(const GameCore::Player::Instance * player) {
    if (player->IsBarbarian()) return true;
    return player->WasEverAlive();
}

} // namespace GameCore::AI

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::AI {
GlobalAi::~GlobalAi() = default;
}

namespace GameCore::AI {

void GlobalAi::EndAiProcessing() {
    --m_processingAis;
}

void GlobalAi::ProcessAi() {
    ++m_processingAis;
}

} // namespace GameCore::AI

namespace GameCore::AI::Lists {

template<class T>
void Handler<T>::Uninitialize() {
    m_leaderQuery.reset();
    m_civilizationQuery.reset();
    m_agendaQuery.reset();
}

template<class T>
int Handler<T>::GetRow(::Database::IDatabaseQuery1* query) {
    return query->GetInt(5);
}

template<class T>
int Handler<T>::GetIndexRow(::Database::IDatabaseQuery1* query) {
    return query->GetInt(0);
}

template<class T>
void Handler<T>::ExecuteLeaderQuery(LIST& list, const char* leaderName, CivilizationTypes civ, HandicapTypes handicap) {
    if (!m_leaderQuery) return;
    m_leaderQuery->Reset();
    m_leaderQuery->BindText(1, leaderName, -1);
    list.clear();
    list.resize(m_countFcn(), m_defaultValue);
    m_listInitializationFcn(list);
    const int level = static_cast<int>(handicap);
    while (m_leaderQuery->Step()) {
        if (m_leaderQuery->ColumnType(6) != ::Database::ColumnTypes::COLTYPE_NULL &&
            m_leaderQuery->GetInt(6) - 1 > level) continue;
        if (m_leaderQuery->ColumnType(7) != ::Database::ColumnTypes::COLTYPE_NULL &&
            m_leaderQuery->GetInt(7) <= level) continue;
        if (m_leaderQuery->GetInt(0) > 0) {
            const int index = m_indexFcn(m_leaderQuery->GetInt(0));
            m_modValueFcn(m_leaderQuery.get(), list[index], false);
        }
    }
    m_leaderQuery->Reset();
    const auto* civilization = Definitions::GetCivilizationDefinitions().Find(static_cast<unsigned>(civ));
    if (!civilization) return;
    const char* name = civilization->GetCivilizationType();
    m_civilizationQuery->Reset();
    m_civilizationQuery->BindText(1, name, -1);
    while (m_civilizationQuery->Step()) {
        if (m_civilizationQuery->ColumnType(6) != ::Database::ColumnTypes::COLTYPE_NULL &&
            m_civilizationQuery->GetInt(6) - 1 > level) return;
        if (m_civilizationQuery->ColumnType(7) != ::Database::ColumnTypes::COLTYPE_NULL &&
            m_civilizationQuery->GetInt(7) <= level) return;
        if (m_civilizationQuery->GetInt(0) > 0) {
            const int index = m_indexFcn(m_civilizationQuery->GetInt(0));
            m_modValueFcn(m_civilizationQuery.get(), list[index], false);
        }
    }
    m_civilizationQuery->Reset();
}

template<class T>
void Handler<T>::ExecuteAgendaQuery(LIST& list, AgendaTypes agenda, HandicapTypes handicap) {
    if (!m_agendaQuery || agenda == static_cast<AgendaTypes>(-1)) return;
    const char* name = Definitions::GetAgendaDefinitions().At(static_cast<unsigned>(agenda))->GetAgendaType();
    m_agendaQuery->Reset();
    m_agendaQuery->BindText(1, name, -1);
    const int level = static_cast<int>(handicap);
    while (m_agendaQuery->Step()) {
        if (m_agendaQuery->ColumnType(6) != ::Database::ColumnTypes::COLTYPE_NULL &&
            m_agendaQuery->GetInt(6) - 1 > level) return;
        if (m_agendaQuery->ColumnType(7) != ::Database::ColumnTypes::COLTYPE_NULL &&
            m_agendaQuery->GetInt(7) <= level) return;
        if (m_agendaQuery->GetInt(0) > 0) {
            const int index = m_indexFcn(m_agendaQuery->GetInt(0));
            m_modValueFcn(m_agendaQuery.get(), list[index], false);
        }
    }
    m_agendaQuery->Reset();
}

template<class T>
void Handler<T>::AddListDirectly(const char* name, Player::Instance& player, HandicapTypes handicap, bool remove) {
    if (!m_listRetrievalFcn || !m_listQuery || !name) return;
    auto& list = m_listRetrievalFcn(player);
    if (!list.size()) return;
    m_listQuery->Reset();
    m_listQuery->BindText(1, name, -1);
    const int level = static_cast<int>(handicap);
    while (m_listQuery->Step()) {
        if (m_listQuery->ColumnType(6) != ::Database::ColumnTypes::COLTYPE_NULL &&
            m_listQuery->GetInt(6) - 1 > level) continue;
        if (m_listQuery->ColumnType(7) != ::Database::ColumnTypes::COLTYPE_NULL &&
            m_listQuery->GetInt(7) <= level) continue;
        if (m_listQuery->GetInt(0) > 0) {
            const int index = m_indexFcn(m_listQuery->GetInt(0));
            m_modValueFcn(m_listQuery.get(), list[index], remove);
        }
    }
    m_listQuery->Reset();
}

// Linux XP2 RVA 0x2100d40
template Handler<int>::Handler();
// Linux XP2 RVA 0x2100d90
template Handler<bool>::Handler();
// Linux XP2 RVA 0x2100de0
template Handler<TriggeredTreeInfo>::Handler();
// Linux XP2 RVA 0x2100f10
template Handler<BoostSupport>::Handler();
// Linux XP2 RVA 0x2101040
template Handler<DiplomaticPreference>::Handler();
// Linux XP2 RVA 0x2101090
template Handler<CitySiteEvaluation>::Handler();
// Linux XP2 RVA 0x21011c0
template Handler<FixedPointT<8>>::Handler();
// Linux XP2 RVA 0x2101220
template Handler<::String::Basic>::Handler();

// Linux XP2 RVA 0x2103d10
template void Handler<bool>::Uninitialize();
// Linux XP2 RVA 0x2103d60
template void Handler<int>::Uninitialize();
// Linux XP2 RVA 0x2103db0
template void Handler<TriggeredTreeInfo>::Uninitialize();
// Linux XP2 RVA 0x2103e00
template void Handler<BoostSupport>::Uninitialize();
// Linux XP2 RVA 0x2103e50
template void Handler<::String::Basic>::Uninitialize();
// Linux XP2 RVA 0x2103ea0
template void Handler<FixedPointT<8>>::Uninitialize();

// Linux XP2 RVA 0x2113d00
template int Handler<int>::GetRow(::Database::IDatabaseQuery1*);

// Linux XP2 RVA 0x21124a0
template int Handler<TriggeredTreeInfo>::GetIndexRow(::Database::IDatabaseQuery1*);
// Linux XP2 RVA 0x21139f0
template int Handler<BoostSupport>::GetIndexRow(::Database::IDatabaseQuery1*);

// Linux XP2 RVA 0x1fcc350
template void Handler<BoostSupport>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);
// Linux XP2 RVA 0x1fe4280
template void Handler<::String::Basic>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);
// Linux XP2 RVA 0x203a940
template void Handler<bool>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);
// Linux XP2 RVA 0x203ac30
template void Handler<int>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);
// Linux XP2 RVA 0x206e330
template void Handler<DiplomaticPreference>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);
// Linux XP2 RVA 0x2126580
template void Handler<CitySiteEvaluation>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);
// Linux XP2 RVA 0x21274d0
template void Handler<FixedPointT<8>>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);
// Linux XP2 RVA 0x26e5c30
template void Handler<TriggeredTreeInfo>::ExecuteLeaderQuery(LIST&, const char*, CivilizationTypes, HandicapTypes);

// Linux XP2 RVA 0x1fcc660
template void Handler<BoostSupport>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);
// Linux XP2 RVA 0x1fe4530
template void Handler<::String::Basic>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);
// Linux XP2 RVA 0x203b170
template void Handler<bool>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);
// Linux XP2 RVA 0x203b2e0
template void Handler<int>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);
// Linux XP2 RVA 0x206ee80
template void Handler<DiplomaticPreference>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);
// Linux XP2 RVA 0x2126830
template void Handler<CitySiteEvaluation>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);
// Linux XP2 RVA 0x2127350
template void Handler<FixedPointT<8>>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);
// Linux XP2 RVA 0x26e5fe0
template void Handler<TriggeredTreeInfo>::ExecuteAgendaQuery(LIST&, AgendaTypes, HandicapTypes);

// Linux XP2 RVA 0x21dd620
template void Handler<FixedPointT<8>>::AddListDirectly(const char*, Player::Instance&, HandicapTypes, bool);
// Linux XP2 RVA 0x21dd7b0
template void Handler<CitySiteEvaluation>::AddListDirectly(const char*, Player::Instance&, HandicapTypes, bool);
// Linux XP2 RVA 0x21dd940
template void Handler<bool>::AddListDirectly(const char*, Player::Instance&, HandicapTypes, bool);
// Linux XP2 RVA 0x21ddae0
template void Handler<TriggeredTreeInfo>::AddListDirectly(const char*, Player::Instance&, HandicapTypes, bool);
// Linux XP2 RVA 0x21ddc70
template void Handler<int>::AddListDirectly(const char*, Player::Instance&, HandicapTypes, bool);

// XP2 defines the five callbacks inside each overload. Forwarding between
// overloads would change the callback types stored in the handler.
template<class T>
template<class Repository>
void Handler<T>::Initialize(const char* table, const char* column, const T&& initial,
                            const Repository& repository, LISTFUNC&& retrieve) {
    m_leaderQuery = Factory::MakeLeaderQuery(table, column, table);
    m_civilizationQuery = Factory::MakeCivilizationQuery(table, column, table);
    m_agendaQuery = Factory::MakeAgendaQuery(table, column, table);
    m_listQuery = Factory::MakeListQuery(table, column, table);
    m_defaultValue = initial;
    m_listInitializationFcn = [](LIST&) {};
    m_primaryValueFcn = [](::Database::IDatabaseQuery1* query) {
        return C6If(std::is_same<T, FixedPointT<8>>(),
            [&](auto id) { return T(GetQueryVal<int>(id(query))); },
            [&](auto id) { return GetQueryVal<T>(id(query)); });
    };
    m_modValueFcn = [](::Database::IDatabaseQuery1* query, T& value_, bool remove) {
        C6If(std::is_same<T, FixedPointT<8>>(), [&](auto id) { auto& value = id(value_);
            if (remove) value -= FixedPointT<8>(GetQueryVal<int>(query) * 0.01f);
            else value += FixedPointT<8>(GetQueryVal<int>(query) * 0.01f);
        }, [&](auto) { C6If(std::is_same<T, int>(), [&](auto id) { auto& value = id(value_);
            const unsigned delta = GetQueryVal<int>(query);
            value += remove ? -delta : delta;
        }, [&](auto id) { auto& value = id(value_);
            value = GetQueryVal<T>(query);
        }); });
    };
    m_countFcn = [&repository] { return repository.GetCount(); };
    m_indexFcn = [&repository](int row) { return repository.AtRow(row)->GetCollectionIndex(); };
    m_listRetrievalFcn = retrieve;
}

template<class T>
template<class Repository>
void Handler<T>::Initialize(const char* table, const char* column, const char* system, const T&& initial,
                            const Repository& repository, LISTFUNC&& retrieve) {
    m_leaderQuery = Factory::MakeLeaderQuery(table, column, system);
    m_civilizationQuery = Factory::MakeCivilizationQuery(table, column, system);
    m_agendaQuery = Factory::MakeAgendaQuery(table, column, system);
    m_listQuery = Factory::MakeListQuery(table, column, system);
    m_defaultValue = initial;
    m_listInitializationFcn = [](LIST&) {};
    m_primaryValueFcn = [](::Database::IDatabaseQuery1* query) {
        return C6If(std::is_same<T, FixedPointT<8>>(),
            [&](auto id) { return T(GetQueryVal<int>(id(query))); },
            [&](auto id) { return GetQueryVal<T>(id(query)); });
    };
    m_modValueFcn = [](::Database::IDatabaseQuery1* query, T& value_, bool remove) {
        C6If(std::is_same<T, FixedPointT<8>>(), [&](auto id) { auto& value = id(value_);
            if (remove) value -= FixedPointT<8>(GetQueryVal<int>(query) * 0.01f);
            else value += FixedPointT<8>(GetQueryVal<int>(query) * 0.01f);
        }, [&](auto) { C6If(std::is_same<T, int>(), [&](auto id) { auto& value = id(value_);
            const unsigned delta = GetQueryVal<int>(query);
            value += remove ? -delta : delta;
        }, [&](auto id) { auto& value = id(value_);
            value = GetQueryVal<T>(query);
        }); });
    };
    m_countFcn = [&repository] { return repository.GetCount(); };
    m_indexFcn = [&repository](int row) { return repository.AtRow(row)->GetCollectionIndex(); };
    m_listRetrievalFcn = retrieve;
}

// Linux XP2 RVA 0x21099e0  initialize list
// Linux XP2 RVA 0x2109c50  read value
// Linux XP2 RVA 0x2109ec0  modify value
// Linux XP2 RVA 0x210a170  count
// Linux XP2 RVA 0x210a420  index
// Linux XP2 RVA 0x2101c40
template void Handler<int>::Initialize(const char*, const char*, const int&&,
    const Definition::SettlementPreferenceCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x210a8e0  initialize list
// Linux XP2 RVA 0x210a9c0  read value
// Linux XP2 RVA 0x210aaa0  modify value
// Linux XP2 RVA 0x210abc0  count
// Linux XP2 RVA 0x210ace0  index
// Linux XP2 RVA 0x2101e10
template void Handler<int>::Initialize(const char*, const char*, const int&&,
    const Definition::AiBuildSpecializationCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x210af80  initialize list
// Linux XP2 RVA 0x210b060  read value
// Linux XP2 RVA 0x210b150  modify value
// Linux XP2 RVA 0x210b270  count
// Linux XP2 RVA 0x210b390  index
// Linux XP2 RVA 0x2101fc0
template void Handler<int>::Initialize(const char*, const char*, const int&&,
    const Definition::AgendaCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x210b800  initialize list
// Linux XP2 RVA 0x210ba80  read value
// Linux XP2 RVA 0x210bd00  modify value
// Linux XP2 RVA 0x210be20  count
// Linux XP2 RVA 0x210bf20  index
// Linux XP2 RVA 0x2102170
template void Handler<bool>::Initialize(const char*, const char*, const bool&&,
    const Definition::CivicCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x210c3a0  initialize list
// Linux XP2 RVA 0x210c480  read value
// Linux XP2 RVA 0x210c560  modify value
// Linux XP2 RVA 0x210c660  count
// Linux XP2 RVA 0x210c760  index
// Linux XP2 RVA 0x2102340
template void Handler<bool>::Initialize(const char*, const char*, const bool&&,
    const Definition::PolicyCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x210c9f0  initialize list
// Linux XP2 RVA 0x210cad0  read value
// Linux XP2 RVA 0x210cbb0  modify value
// Linux XP2 RVA 0x210ccb0  count
// Linux XP2 RVA 0x210cdb0  index
// Linux XP2 RVA 0x21024f0
template void Handler<bool>::Initialize(const char*, const char*, const bool&&,
    const Definition::TechnologyCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x210d0d0  initialize list
// Linux XP2 RVA 0x210d1c0  read value
// Linux XP2 RVA 0x210d2a0  modify value
// Linux XP2 RVA 0x210d3c0  count
// Linux XP2 RVA 0x210d4e0  index
// Linux XP2 RVA 0x21026a0
template void Handler<int>::Initialize(const char*, const char*, const int&&,
    const Definition::SavingTypeCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x210d950  initialize list
// Linux XP2 RVA 0x210dbf0  read value
// Linux XP2 RVA 0x210de80  modify value
// Linux XP2 RVA 0x210dfc0  count
// Linux XP2 RVA 0x210e0e0  index
// Linux XP2 RVA 0x2102850
template void Handler<::String::Basic>::Initialize(const char*, const char*, const ::String::Basic&&,
    const Definition::CityEventCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x210e8a0  initialize list
// Linux XP2 RVA 0x210eb30  read value
// Linux XP2 RVA 0x210edb0  modify value
// Linux XP2 RVA 0x210ef20  count
// Linux XP2 RVA 0x210f020  index
// Linux XP2 RVA 0x2102a20
template void Handler<FixedPointT<8>>::Initialize(const char*, const char*, const FixedPointT<8>&&,
    const Definition::PseudoYieldCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x210f4c0  initialize list
// Linux XP2 RVA 0x210f5d0  read value
// Linux XP2 RVA 0x210f6c0  modify value
// Linux XP2 RVA 0x210f820  count
// Linux XP2 RVA 0x210f940  index
// Linux XP2 RVA 0x2102bf0
template void Handler<FixedPointT<8>>::Initialize(const char*, const char*, const FixedPointT<8>&&,
    const Definition::AiScoutUseCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x210fc60  initialize list
// Linux XP2 RVA 0x210fd60  read value
// Linux XP2 RVA 0x210fe50  modify value
// Linux XP2 RVA 0x210ffb0  count
// Linux XP2 RVA 0x21100b0  index
// Linux XP2 RVA 0x2102da0
template void Handler<FixedPointT<8>>::Initialize(const char*, const char*, const FixedPointT<8>&&,
    const Definition::YieldCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x2110350  initialize list
// Linux XP2 RVA 0x2110450  read value
// Linux XP2 RVA 0x2110550  modify value
// Linux XP2 RVA 0x21106b0  count
// Linux XP2 RVA 0x21107b0  index
// Linux XP2 RVA 0x2102f50
template void Handler<FixedPointT<8>>::Initialize(const char*, const char*, const FixedPointT<8>&&,
    const Definition::UnitPromotionClassCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x2110a40  initialize list
// Linux XP2 RVA 0x2110b40  read value
// Linux XP2 RVA 0x2110c30  modify value
// Linux XP2 RVA 0x2110d90  count
// Linux XP2 RVA 0x2110e90  index
// Linux XP2 RVA 0x2103100
template void Handler<FixedPointT<8>>::Initialize(const char*, const char*, const char*, const FixedPointT<8>&&,
    const Definition::YieldCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x2113f30  initialize list
// Linux XP2 RVA 0x2114010  read value
// Linux XP2 RVA 0x21140f0  modify value
// Linux XP2 RVA 0x2114210  count
// Linux XP2 RVA 0x2114330  index
// Linux XP2 RVA 0x2103800
template void Handler<int>::Initialize(const char*, const char*, const int&&,
    const Definition::AiOperationTypeCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x2114620  initialize list
// Linux XP2 RVA 0x2114700  read value
// Linux XP2 RVA 0x21147e0  modify value
// Linux XP2 RVA 0x2114900  count
// Linux XP2 RVA 0x2114a00  index
// Linux XP2 RVA 0x21039b0
template void Handler<int>::Initialize(const char*, const char*, const int&&,
    const Definition::UnitCollection&, LISTFUNC&&);

// Linux XP2 RVA 0x2114c90  initialize list
// Linux XP2 RVA 0x2114d70  read value
// Linux XP2 RVA 0x2114e50  modify value
// Linux XP2 RVA 0x2114f70  count
// Linux XP2 RVA 0x2115090  index
// Linux XP2 RVA 0x2103b60
template void Handler<int>::Initialize(const char*, const char*, const int&&,
    const Definition::StrategyCollection&, LISTFUNC&&);

} // namespace GameCore::AI::Lists

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x20f4140
OStream& operator<<(OStream& stream, const GameCore::AI::MayhemTracker& value) {
    const int version = 1;
    stream << version;
    stream << value.m_currentMayhem;
    return stream;
}

// Linux XP2 RVA 0x20f4180
IStream& operator>>(IStream& stream, GameCore::AI::MayhemTracker& value) {
    int version;
    stream >> version;
    stream >> value.m_currentMayhem;
    return stream;
}

// Linux XP2 RVA 0x20f41b0
OStream& operator<<(OStream& stream, const GameCore::AI::GlobalAi& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x20f42b0
IStream& operator>>(IStream& stream, GameCore::AI::GlobalAi& value) {
    value.Read(stream);
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {

// Linux XP2 RVA 0x20f4660
AutoVariableString MayhemTracker::toString() const {
    AutoVariableString text;
    text.reserve(0x10);
    text.sprintf("Mayhem: %d", m_currentMayhem);
    return text;
}

// Linux XP2 RVA 0x20f46c0
MayhemTracker::MayhemTracker()
    : m_currentMayhem(0.0f) {}

// Linux XP2 RVA 0x20f46e0
void MayhemTracker::Reset(GameCore::AI::GlobalAi &) {
    m_currentMayhem = 0.0f;
    Context::Globals::GetLogging()->SetLogFileName(
        AI_MAYHEM_TRACKER, L"AI_MayhemTracker.csv", 0,
        "Game Turn, Event, Attacker, Unit, Defender, Unit, Mayhem, Current Total");
    auto* logging = Context::Globals::GetLogging();
    logging->SetTypeEnabled(AI_MAYHEM_TRACKER, Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
}

// Linux XP2 RVA 0x20f53c0
void MayhemTracker::LogPeace(const Player::Instance* team1, const Player::Instance* team2) {
    const float mayhem = Context::Globals::GetParameters()->MAYHEM_PEACE();
    if (team1->IsBarbarian() || team2->IsBarbarian()) return;
    m_currentMayhem += mayhem;

    if (Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x4be7ead8u))
        log->Message("%d, %s, %d, %s, %d, %s, %2.1f, %3.1f", Context::Globals::GetGame()->GetCurrentGameTurn(),
                     "Make peace", team1->GetID(), "", team2->GetID(), "", mayhem, m_currentMayhem);
}

// Linux XP2 RVA 0x20f8560
void GlobalAi::OnPlayerIntroduced(const GameCore::Player::Instance * pkPlayer, GameCore::PlayerIntroductionTypes) {
    if (!pkPlayer) return;
    m_espionageManager.OnPlayerIntroduced(pkPlayer->GetID());
    m_religiousManager.OnPlayerIntroduced(pkPlayer->GetID());
}

// Linux XP2 RVA 0x20f99d0
void GlobalAi::InitArchive() {
    m_syncArchive.SetID(Player::ComponentID{static_cast<PlayerTypes>(-1), 0, Player::ComponentID::AI_GLOBALAI}.GetBits());
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x20fafb0
void GameCore::AI::GlobalAi::InitializePostLoad() {
}

// Linux XP2 RVA 0x20fb0c0
bool GameCore::AI::GlobalAi::AreJobsRunning() const {
    return m_bJobsRunning;
}
