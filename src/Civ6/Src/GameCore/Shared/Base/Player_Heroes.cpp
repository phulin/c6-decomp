#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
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
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/HeroClaimData.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/Heroes.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include <climits>
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include <EASTL/sort.h>
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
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
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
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
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.parts/Value.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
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
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/HeroDiscoverySourceData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Reconstruction/auto/GameCore/Types/Functions.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

namespace Serialization {

static const int CurrentVersion = 6;

// Linux XP2 RVA 0x269b4c0
OStream& operator<<(OStream& stream, const GameCore::Player::HeroDiscoveryWeightData& value) {
    stream << CurrentVersion;
    stream << value.m_eHeroClass;
    stream << value.m_iWeight;
    return stream;
}

// Linux XP2 RVA 0x269b500
IStream& operator>>(IStream& stream, GameCore::Player::HeroDiscoveryWeightData& value) {
    int version;
    stream >> version;
    stream >> value.m_eHeroClass;
    stream >> value.m_iWeight;
    return stream;
}

// Linux XP2 RVA 0x269b540
OStream& operator<<(OStream& stream, const GameCore::Player::HeroClaimData& value) {
    stream << CurrentVersion;
    stream << value.m_eHeroClass;
    stream << value.m_eClaimEra;
    stream << value.m_iClaimTurn;
    stream << value.m_eLastAppearanceEra;
    return stream;
}

// Linux XP2 RVA 0x269b310
OStream& operator<<(OStream& stream, const GameCore::Player::Heroes& value) {
    stream << CurrentVersion;
    WriteIndexHashArray(stream, value.m_abHeroesDiscovered.get().data(),
                        GameCore::Definitions::GetHeroClassDefinitions());
    stream << value.m_iGoodyHutDiscoveryChance;
    stream << value.m_aiPlayerInfluenceChances;
    stream << value.m_aiPlayerSuzerainCount;
    stream << value.m_aeHeroDiscoveryOrder;
    stream << value.m_aeHeroClaims;
    return stream;
}

// Linux XP2 RVA 0x269b3a0
IStream& operator>>(IStream& stream, GameCore::Player::Heroes& value) {
    int version;
    stream >> version;
    ReadIndexHashArray(stream, value.m_abHeroesDiscovered.edit().data(),
                       GameCore::Definitions::GetHeroClassDefinitions());
    stream >> value.m_iGoodyHutDiscoveryChance;
    ReadVersioned(stream, value.m_aiPlayerInfluenceChances.edit(), version, 2, value.m_aiPlayerInfluenceChances.get());
    ReadVersioned(stream, value.m_aiPlayerSuzerainCount.edit(), version, 4, value.m_aiPlayerSuzerainCount.get());
    ReadVersioned(stream, value.m_aeHeroDiscoveryOrder.edit(), version, 3, value.m_aeHeroDiscoveryOrder.get());
    ReadVersioned(stream, value.m_aeHeroClaims.edit(), version, 5, value.m_aeHeroClaims.get());
    return stream;
}

} // namespace Serialization

namespace GameCore::Player {

// Linux XP2 RVA 0x269b610
Heroes::Heroes(GameCore::Player::Instance* pkParent)
    : m_syncArchive(*this, "Heroes", AutoVariable::GetSyncManager()),
      m_pkParent(pkParent),
      m_iGoodyHutDiscoveryChance("m_iGoodyHutDiscoveryChance", m_syncArchive, 0, false),
      m_abHeroesDiscovered("m_abHeroesDiscovered", m_syncArchive),
      m_aiPlayerInfluenceChances("m_aiPlayerInfluenceChances", m_syncArchive),
      m_aiPlayerSuzerainCount("m_aiPlayerSuzerainCount", m_syncArchive),
      m_aeHeroDiscoveryOrder("m_aeHeroDiscoveryOrder", m_syncArchive),
      m_aeHeroClaims("m_aeHeroClaims", m_syncArchive),
      m_eDiscoverHeroProject(ProjectTypes::NO_PROJECT) {}

// Linux XP2 RVA 0x269bb90
void Heroes::SubscribeToSignals() {
    if (!m_pkParent || !IsAllowedToUse()) return;

    auto& signals = Context::Globals::EditGame()->GetSignals();
    m_kOnPlayerInitialized = signals.OnPlayerInitialized.Subscribe(
        Message::Slot(this, &Heroes::OnPlayerInitialized));
    m_kOnPlayerPropertyChanged = signals.OnPlayerPropertyChanged.Subscribe(
        Message::Slot(this, &Heroes::OnPlayerPropertyChanged));
    m_kOnCityPropertyChanged = signals.OnCityPropertyChanged.Subscribe(
        Message::Slot(this, &Heroes::OnCityPropertyChanged));
    m_kOnBuildingConstructed = signals.OnBuildingConstructed.Subscribe(
        Message::Slot(this, &Heroes::OnBuildingConstructed));
}

// Linux XP2 RVA 0x269beb0
void Heroes::SetHeroDiscovered(GameCore::HeroClassTypes eHeroClass, bool bDiscovered,
                               GameCore::Player::HeroDiscoverySourceData eSourceData) {
    const GameCore::HeroClassTypes eHeroClassType = Types::GetIndex(eHeroClass);
    if (eHeroClassType == static_cast<GameCore::HeroClassTypes>(-1)) return;

    GameCore::Player::Instance& player = Context::Globals::EditPlayer(m_pkParent->GetID());
    if (!player.IsMajor()) return;

    const auto* hero = Definitions::GetHeroClassDefinitions().At(
        static_cast<unsigned int>(eHeroClassType));
    if (!hero) return;

    auto itr = m_aeHeroDiscoveryOrder.edit().begin();
    for (; itr != m_aeHeroDiscoveryOrder.edit().end(); ++itr) {
        if (itr->m_eHeroClass == eHeroClassType) {
            m_aeHeroDiscoveryOrder.edit().erase(itr);
            break;
        }
    }

    if (m_abHeroesDiscovered.get()[static_cast<unsigned int>(eHeroClassType)] == bDiscovered) return;
    const auto* project = Definitions::GetProjectDefinitions().Find(hero->GetCreationProjectTypeHash());
    if (!project) return;

    m_abHeroesDiscovered.edit()[static_cast<unsigned int>(eHeroClassType)] = bDiscovered;
    const auto projectType = static_cast<ProjectTypes>(project->GetCollectionIndex());
    if (!bDiscovered) {
        player.RemoveSpecialAllowedProject(projectType);
        return;
    }

    player.AddSpecialAllowedProject(projectType);
    RefreshHeroDiscoveryProject();
    Context::Globals::GetGame()->GetSignals().OnPlayerDiscoveredHero.Dispatch(m_pkParent, eHeroClassType);

    {
        const Reporting::Event::Type eventType(0xf133f3c8u);
        const Reporting::Value heroValue(0x0b7da8dau, static_cast<int>(eHeroClassType));
        const Reporting::Value playerValue(0xf06a2af2u, static_cast<int>(m_pkParent->GetID()));
        const Reporting::Value sourceValue(0xa1e5a149u, static_cast<int>(eSourceData.eSource));
        const Reporting::Value sourceIdValue(0x79677747u, eSourceData.iSourceID);
        Reporting::Event::Send(eventType, heroValue, playerValue, sourceValue, sourceIdValue);
    }

    const auto* heroInfo = Definitions::GetHeroClassDefinitions().At(
        static_cast<unsigned int>(eHeroClassType));
    Localization::String message = Localization::Lookup("LOC_NOTIFICATION_HERO_DISCOVERED_MESSAGE");
    Localization::String summary = Localization::Lookup("LOC_NOTIFICATION_HERO_DISCOVERED_SUMMARY");
    summary << heroInfo->GetName();

    Data::TypedVariantVectorMap variables;
    variables.SetVariant(0x81b8f1aeu, static_cast<int>(eHeroClassType));
    variables.SetVariant(0xa1e5a149u, static_cast<int>(eSourceData.eSource));
    variables.SetVariant(0x79677747u, eSourceData.iSourceID);
    Reporting::Notification::Send(m_pkParent->GetID(), 0x6dc4c5fau,
                                  message, summary, variables);
}

// Linux XP2 RVA 0x269c6f0
void Heroes::RebuildHeroDiscoveryOrder() {
    auto& order = m_aeHeroDiscoveryOrder.edit();
    order.clear();

    if (m_pkParent->IsMajor() && IsAllowedToUse()) {
        const GameCore::EraTypes eCurrentEra = GetCurrentEra();
        const auto* const pkCurrentEraInfo = Definitions::GetEraDefinitions().At(
            static_cast<unsigned int>(eCurrentEra));
        if (pkCurrentEraInfo) {
            const int iCurrentEraChronologyIdx = static_cast<int>(pkCurrentEraInfo->GetChronologyIndex());
            const auto& heroDefinitions = Definitions::GetHeroClassDefinitions();
            for (const auto* const pkHeroInfo : heroDefinitions) {
                const GameCore::HeroClassTypes eHeroClassType =
                    static_cast<GameCore::HeroClassTypes>(pkHeroInfo->GetCollectionIndex());
                if (IsHeroDiscovered(eHeroClassType)) continue;

                GameCore::Player::HeroDiscoveryWeightData weightData;
                weightData.m_eHeroClass = eHeroClassType;
                weightData.m_iWeight = 0;
                if (CouldClaimHeroNow(eHeroClassType)) {
                    const auto* const pkMinEraInfo = pkHeroInfo->GetDiscoveryMinEraReference();
                    const bool bMinEraMet = !pkMinEraInfo ||
                        static_cast<int>(pkMinEraInfo->GetChronologyIndex()) <=
                            iCurrentEraChronologyIdx;
                    if (bMinEraMet) weightData.m_iWeight += 100;
                    if (weightData.m_iWeight > 0) {
                        const int iRandomVariance = Context::Globals::GetGame()->GetRandNum(
                            20, "[Player_Heroes::RebuildHeroDiscoveryOrder] Random Weight Variance");
                        weightData.m_iWeight += iRandomVariance - 10;
                    }
                }
                order.push_back(weightData);
            }

            eastl::sort(order.begin(), order.end(),
                [](const GameCore::Player::HeroDiscoveryWeightData& lhs,
                   const GameCore::Player::HeroDiscoveryWeightData& rhs) {
                    return lhs.m_iWeight > rhs.m_iWeight;
                });

            GameCore::Game::HeroesManager::Get().LogEvent(
                static_cast<GameCore::HeroClassTypes>(-1), m_pkParent->GetID(),
                String::Basic("Rebuilt Discovery Order"));
        }
    }
}

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {

void Heroes::Initialize(GameCore::Player::Instance* pkPlayer) {
    m_pkParent = pkPlayer;
    if (pkPlayer->IsParticipant()) {
        const ComponentID id(pkPlayer->GetID(), 0, ComponentID::PLAYER_HEROES);
        m_syncArchive.SetID(id.GetBits());
    } else {
        m_syncArchive.SetID(UINT32_MAX);
    }

    Reset();
    if (!IsAllowedToUse()) return;
    SubscribeToSignals();
    const auto* project = Definitions::GetProjectDefinitions().Find(
        Utilities::MakeHash("PROJECT_DISCOVER_NEXT_HERO"));
    if (project) m_eDiscoverHeroProject = static_cast<ProjectTypes>(project->GetCollectionIndex());
}

int Heroes::GetHeroTotalLifespanMod(GameCore::HeroClassTypes eHeroClass) const {
    int result = static_cast<int>(m_pkParent->GetDynamicProperties().GetVariant(0x625f6199u));
    const auto origin = Game::HeroesManager::Get().GetHeroOriginCityID(eHeroClass);
    if (origin.IsValid() && origin.GetOwner() == m_pkParent->GetID()) {
        const auto* city = m_pkParent->GetCities().Find(origin.GetID());
        if (city)
            result += static_cast<int>(city->GetDynamicProperties().GetVariant(0xabe36d13u));
    }
    return result;
}

GameCore::EraTypes Heroes::GetCurrentEra() const {
    GameCore::EraTypes era = Game::Eras::Get().GetCurrentEra();
    if (era == GameCore::EraTypes::NO_ERA || era == GameCore::EraTypes::ERA_UNDEFINED)
        era = Rules::Era::Get().GetFirstEra();
    return era;
}

void Heroes::DiscoverHeroOnEncounter(GameCore::HeroClassTypes eHeroClass) {
    if (m_pkParent->IsMajor() && !IsHeroDiscovered(eHeroClass)) {
        GameCore::Player::HeroDiscoverySourceData source;
        source.eSource = GameCore::HeroDiscoverySources::DISCOVERY_SOURCE_ENCOUNTER;
        SetHeroDiscovered(eHeroClass, true, source);
        Game::HeroesManager::Get().LogEvent(eHeroClass, m_pkParent->GetID(),
            String::Basic("Discovered by: Encounter"));
    }
}

void Heroes::RegisterClaimData(GameCore::HeroClassTypes eHeroClassType) {
    HeroClaimData data;
    data.m_eHeroClass = eHeroClassType;
    data.m_iClaimTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    data.m_eClaimEra = GetCurrentEra();
    data.m_eLastAppearanceEra = data.m_eClaimEra;
    m_aeHeroClaims.edit().push_back(data);
}

bool Heroes::CanAIClaimHeroNow(GameCore::HeroClassTypes eHeroClassType) const {
    if (!m_pkParent->IsAI()) return true;

    const auto& claims = m_aeHeroClaims.get();
    if (claims.size() == 0) return true;

    const GameCore::Player::HeroClaimData& kLastClaimData = claims.back();
    const GameCore::EraTypes eCurrentEra = GetCurrentEra();
    if (kLastClaimData.m_eClaimEra != eCurrentEra) {
        FixedPoint xMinTurns(
            Context::Globals::GetParameters()->HERO_AI_CLAIM_MIN_TURN_INTERVAL_STANDARD() < 0
                ? 0
                : Context::Globals::GetParameters()->HERO_AI_CLAIM_MIN_TURN_INTERVAL_STANDARD());
        xMinTurns = Rules::Economic::Get().AdjustForGameSpeed(xMinTurns);

        const int iCurrentGameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
        if (iCurrentGameTurn - kLastClaimData.m_iClaimTurn >= xMinTurns.AsInt()) return true;
    }
    return false;
}

void Heroes::SetHeroLastAppearanceEra(GameCore::HeroClassTypes eHeroClassType,
                                     GameCore::EraTypes eEraType) {
    auto& claims = m_aeHeroClaims.edit();
    for (auto& claim : claims) {
        if (claim.m_eHeroClass == eHeroClassType) {
            claim.m_eLastAppearanceEra = eEraType;
            break;
        }
    }
}

GameCore::EraTypes Heroes::GetHeroLastAppearanceEra(GameCore::HeroClassTypes eHeroClassType) const {
    const auto& claims = m_aeHeroClaims.get();
    for (const auto& claim : claims) {
        if (claim.m_eHeroClass == eHeroClassType) return claim.m_eLastAppearanceEra;
    }
    return static_cast<GameCore::EraTypes>(-1);
}

bool Heroes::IsHeroUnitAlive(GameCore::HeroClassTypes eHeroClassType) const {
    if (eHeroClassType == static_cast<GameCore::HeroClassTypes>(-1)) return false;
    for (const auto& unit : m_pkParent->GetUnits()) {
        if (unit.GetHero().GetClass() == eHeroClassType) return true;
    }
    return false;
}

void Heroes::OnBuildingConstructed(GameCore::City::Instance* pkCity,
                                   GameCore::BuildingTypes eBuilding, int, bool) {
    if (pkCity->GetOwner() != m_pkParent->GetID() ||
        eBuilding == static_cast<GameCore::BuildingTypes>(-1) ||
        m_eDiscoverHeroProject == ProjectTypes::NO_PROJECT)
        return;

    const auto* project = Definitions::GetProjectDefinitions().At(
        static_cast<unsigned int>(m_eDiscoverHeroProject));
    if (!project) return;
    const auto* building = project->GetRequiredBuildingReference();
    if (!building || building->GetCollectionIndex() != static_cast<unsigned int>(eBuilding)) return;
    RefreshHeroDiscoveryProject();
}

void Heroes::RefreshHeroDiscoveryProject() {
    if (m_eDiscoverHeroProject == ProjectTypes::NO_PROJECT) return;
    if (!CanDiscoverHeroes()) {
        Context::Globals::EditPlayer(m_pkParent->GetID()).RemoveSpecialAllowedProject(m_eDiscoverHeroProject);
    } else if (!Context::Globals::GetPlayer(m_pkParent->GetID()).GetSpecialAllowedProject(m_eDiscoverHeroProject)) {
        Context::Globals::EditPlayer(m_pkParent->GetID()).AddSpecialAllowedProject(m_eDiscoverHeroProject);
    }
}

void Heroes::Reset() {
    m_iGoodyHutDiscoveryChance = 0;

    const int heroCount = Definitions::GetHeroClassDefinitions().GetCount();
    m_abHeroesDiscovered.edit().clear();
    m_abHeroesDiscovered.edit().resize(heroCount, false);
    m_aiPlayerInfluenceChances.edit().clear();
    m_aiPlayerInfluenceChances.edit().resize(64, 0);
    m_aiPlayerSuzerainCount.edit().clear();
    m_aiPlayerSuzerainCount.edit().resize(64, 0);
    m_aeHeroDiscoveryOrder.edit().clear();
    m_aeHeroClaims.edit().clear();
}

bool Heroes::AIAttemptDiscoverHero() {
    if (!m_pkParent->IsMajor()) return false;

    GameCore::Game::Instance* const pkGame = Context::Globals::GetGame();
    if (!pkGame) return false;

    FixedPoint xMinTurns(
        Context::Globals::GetParameters()->HERO_AI_DISCOVERY_MIN_TURN_STANDARD() < 0
            ? 0
            : Context::Globals::GetParameters()->HERO_AI_DISCOVERY_MIN_TURN_STANDARD());
    if (xMinTurns > FixedPoint(0)) {
        xMinTurns = Rules::Economic::Get().AdjustForGameSpeed(xMinTurns);

        const int iTurn = pkGame->GetCurrentGameTurn();
        if (iTurn < xMinTurns.AsInt()) return false;
    }

    FixedPoint xOverallChance(
        Context::Globals::GetParameters()->HERO_AI_DISCOVERY_OVERALL_CHANCE_STANDARD() < 0
            ? 0
            : Context::Globals::GetParameters()->HERO_AI_DISCOVERY_OVERALL_CHANCE_STANDARD());
    if (xOverallChance > FixedPoint(0)) {
        const int iRoll = pkGame->GetRandNum(
            100, "Rolling for AI overall chance to discover Heroes");
        if (xOverallChance.AsInt() < iRoll) return false;
    }
    return true;
}

bool Heroes::CouldClaimHeroNow(GameCore::HeroClassTypes eHeroClassType) const {
    const auto& manager = Game::HeroesManager::Get();
    if (!manager.IsHeroClassValid(eHeroClassType) ||
        manager.GetHeroClaimPlayer(eHeroClassType) != GameCore::PlayerTypes::NO_PLAYER)
        return false;

    const auto* const pkHeroInfo = Definitions::GetHeroClassDefinitions().At(
        static_cast<unsigned int>(eHeroClassType));
    if (!pkHeroInfo) return false;

    const GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(m_pkParent->GetID());
    const auto* const pkCreationProjectInfo = Definitions::GetProjectDefinitions().Find(
        pkHeroInfo->GetCreationProjectTypeHash());
    if (!pkCreationProjectInfo) return false;
    const auto* const pkUnitInfo = pkHeroInfo->GetUnitReference();
    if (!pkUnitInfo) return false;

    const GameCore::DomainTypes eDomain =
        Definition::Utility::NameToDomainType(pkUnitInfo->GetDomainHash());
    bool bDomainMet = eDomain == GameCore::DomainTypes::DOMAIN_LAND;
    const auto* const pkDistrictInfo = pkCreationProjectInfo->GetPrereqDistrictReference();
    bool bDistrictMet = pkDistrictInfo == nullptr;
    for (const auto& kCity : kPlayer.GetCities()) {
        if (bDomainMet && bDistrictMet) break;
        if (pkDistrictInfo && kCity.GetDistricts().HasPrereqDistrict(
                static_cast<GameCore::DistrictTypes>(pkDistrictInfo->GetCollectionIndex())))
            bDistrictMet = true;
        if (eDomain != GameCore::DomainTypes::DOMAIN_LAND && kCity.CanBuildUnitsOfDomain(eDomain))
            bDomainMet = true;
    }
    if (bDomainMet && bDistrictMet) return true;
    return false;
}

GameCore::HeroClassTypes Heroes::GoodyHutAttemptDiscoverHero(bool bForce) {
    if (!CanDiscoverHeroes()) return static_cast<GameCore::HeroClassTypes>(-1);

    if (m_pkParent->IsAI() && !AIAttemptDiscoverHero())
        return static_cast<GameCore::HeroClassTypes>(-1);

    GameCore::Game::Instance* const pkGame = Context::Globals::GetGame();
    bool bSuccess = false;
    if (bForce) {
        bSuccess = true;
    } else {
        FixedPoint iTotalChance(m_iGoodyHutDiscoveryChance.get());
        FixedPoint iChanceIncrement(
            Context::Globals::GetParameters()->HERO_DISCOVER_CHANCE_GOODY_HUT() < 0
                ? 0
                : Context::Globals::GetParameters()->HERO_DISCOVER_CHANCE_GOODY_HUT());
        iChanceIncrement = Rules::Economic::Get().AdjustForGameSpeedInverted(iChanceIncrement);
        iTotalChance += iChanceIncrement;
        m_iGoodyHutDiscoveryChance = iTotalChance.AsInt();

        if (m_iGoodyHutDiscoveryChance.get() >= 100) {
            bSuccess = true;
        } else {
            const int iRoll = pkGame->GetRandNum(
                100, "Rolling for chance to discover a Hero via Goody Hut");
            if (iRoll <= m_iGoodyHutDiscoveryChance.get()) bSuccess = true;
        }
    }

    if (!bSuccess) return static_cast<GameCore::HeroClassTypes>(-1);
    const GameCore::HeroClassTypes eDiscoveredHero = GetNextHeroClassDiscovery();
    if (eDiscoveredHero == static_cast<GameCore::HeroClassTypes>(-1))
        return static_cast<GameCore::HeroClassTypes>(-1);

    GameCore::Player::HeroDiscoverySourceData kSourceData;
    kSourceData.eSource = GameCore::HeroDiscoverySources::DISCOVERY_SOURCE_GOODY_HUT;
    SetHeroDiscovered(eDiscoveredHero, true, kSourceData);
    if (!bForce) m_iGoodyHutDiscoveryChance = 0;

    Game::HeroesManager::Get().LogEvent(eDiscoveredHero, m_pkParent->GetID(),
        String::Basic("Discovered by: Goody Hut"));
    return eDiscoveredHero;
}

GameCore::HeroClassTypes Heroes::InfluenceCityStateAttemptDiscoverHero(
    GameCore::Player::Instance* pkToPlayer, bool bForce) {
    GameCore::HeroClassTypes eDiscoveredHero = static_cast<GameCore::HeroClassTypes>(-1);
    if (!pkToPlayer) return eDiscoveredHero;

    const GameCore::PlayerTypes eToPlayer = pkToPlayer->GetID();
    const int iPlayerIDX = static_cast<int>(eToPlayer);
    if (iPlayerIDX < 0 || iPlayerIDX > 63 || !CanDiscoverHeroes()) return eDiscoveredHero;
    if (m_pkParent->IsAI() && !AIAttemptDiscoverHero()) return eDiscoveredHero;

    GameCore::Game::Instance* const pkGame = Context::Globals::GetGame();
    bool bSuzerain = pkToPlayer->GetInfluence().GetSuzerain() == m_pkParent->GetID();
    if (bSuzerain) {
        const int iSuzerainPlayerIDX = static_cast<int>(pkToPlayer->GetID());
        if (iSuzerainPlayerIDX >= 0 &&
            iSuzerainPlayerIDX < static_cast<int>(m_aiPlayerSuzerainCount.get().size())) {
            int& iSuzerainCount = m_aiPlayerSuzerainCount.edit()[iSuzerainPlayerIDX];
            ++iSuzerainCount;
            bSuzerain = m_aiPlayerSuzerainCount.get()[iSuzerainPlayerIDX] == 1;
        } else {
            bSuzerain = false;
        }
    }

    bool bSuccess = bForce;
    if (!bForce) {
        FixedPoint xChance(0);
        if (bSuzerain) {
            xChance = Context::Globals::GetParameters()->HERO_DISCOVER_CHANCE_CITY_STATE_SUZERAIN() < 0
                ? 0 : Context::Globals::GetParameters()->HERO_DISCOVER_CHANCE_CITY_STATE_SUZERAIN();
            xChance = Rules::Economic::Get().AdjustForGameSpeedInverted(xChance);
        } else {
            FixedPoint xChanceIncrement(
                Context::Globals::GetParameters()->HERO_DISCOVER_CHANCE_CITY_STATE_INFLUENCE() < 0
                    ? 0 : Context::Globals::GetParameters()->HERO_DISCOVER_CHANCE_CITY_STATE_INFLUENCE());
            xChanceIncrement = Rules::Economic::Get().AdjustForGameSpeedInverted(xChanceIncrement);
            FixedPoint xTotalChance(m_aiPlayerInfluenceChances.get()[iPlayerIDX]);
            xTotalChance += xChanceIncrement;
            m_aiPlayerInfluenceChances.edit()[iPlayerIDX] = xTotalChance.AsInt();
            xChance = xTotalChance;
        }

        if (xChance >= FixedPoint(100)) {
            bSuccess = true;
        } else {
            const int iRoll = pkGame->GetRandNum(
                100, "Rolling for chance to discover a Hero when adding influence to a City State");
            bSuccess = xChance.AsInt() >= iRoll;
        }
    }

    if (!bSuccess) return eDiscoveredHero;
    eDiscoveredHero = GetNextHeroClassDiscovery();
    if (eDiscoveredHero == static_cast<GameCore::HeroClassTypes>(-1)) return eDiscoveredHero;

    GameCore::Player::HeroDiscoverySourceData kSourceData;
    kSourceData.eSource = bSuzerain
        ? GameCore::HeroDiscoverySources::DISCOVERY_SOURCE_CITY_STATE_SUZERAIN
        : GameCore::HeroDiscoverySources::DISCOVERY_SOURCE_CITY_STATE_INFLUENCE;
    kSourceData.iSourceID = static_cast<int>(pkToPlayer->GetID());
    SetHeroDiscovered(eDiscoveredHero, true, kSourceData);
    if (!bSuzerain && !bForce) m_aiPlayerInfluenceChances.edit()[iPlayerIDX] = 0;

    Game::HeroesManager::Get().LogEvent(eDiscoveredHero, m_pkParent->GetID(),
        String::Basic("Discovered by: Influence City State"));
    return eDiscoveredHero;
}

GameCore::HeroClassTypes Heroes::NewContinentAttemptDiscoverHero(
    GameCore::ContinentTypes eContinent, bool bForce) {
    if (!CanDiscoverHeroes())
        return static_cast<GameCore::HeroClassTypes>(-1);
    if (m_pkParent->IsAI() && !AIAttemptDiscoverHero())
        return static_cast<GameCore::HeroClassTypes>(-1);

    GameCore::Game::Instance* const pkGame = Context::Globals::GetGame();
    if (pkGame->GetCurrentGameTurn() < 2) return static_cast<GameCore::HeroClassTypes>(-1);

    bool bSuccess = bForce;
    if (!bForce) {
        FixedPoint iChance(Context::Globals::GetParameters()->HERO_DISCOVER_CHANCE_NEW_CONTINENT() < 0
            ? 0 : Context::Globals::GetParameters()->HERO_DISCOVER_CHANCE_NEW_CONTINENT());
        iChance = Rules::Economic::Get().AdjustForGameSpeedInverted(iChance);
        if (iChance >= FixedPoint(100)) {
            bSuccess = true;
        } else {
            const int iRoll = pkGame->GetRandNum(
                100, "Rolling for chance to discover a Hero via New Continent");
            bSuccess = iChance.AsInt() >= iRoll;
        }
    }

    if (!bSuccess) return static_cast<GameCore::HeroClassTypes>(-1);
    const GameCore::HeroClassTypes eDiscoveredHero = GetNextHeroClassDiscovery();
    if (eDiscoveredHero == static_cast<GameCore::HeroClassTypes>(-1))
        return static_cast<GameCore::HeroClassTypes>(-1);

    GameCore::Player::HeroDiscoverySourceData kSourceData;
    kSourceData.eSource = GameCore::HeroDiscoverySources::DISCOVERY_SOURCE_NEW_CONTINENT;
    kSourceData.iSourceID = static_cast<int>(eContinent);
    SetHeroDiscovered(eDiscoveredHero, true, kSourceData);
    Game::HeroesManager::Get().LogEvent(eDiscoveredHero, m_pkParent->GetID(),
        String::Basic("Discovered by: New Continent"));
    return eDiscoveredHero;
}

GameCore::HeroClassTypes Heroes::NaturalWonderAttemptDiscoverHero(
    GameCore::FeatureTypes eNaturalWonderFeature, bool bForce) {
    if (!CanDiscoverHeroes()) return static_cast<GameCore::HeroClassTypes>(-1);
    if (m_pkParent->IsAI() && !AIAttemptDiscoverHero())
        return static_cast<GameCore::HeroClassTypes>(-1);

    GameCore::Game::Instance* const pkGame = Context::Globals::GetGame();
    bool bSuccess = bForce;
    if (!bForce) {
        FixedPoint iChance(Context::Globals::GetParameters()->HERO_DISCOVER_CHANCE_NATURAL_WONDER() < 0
            ? 0 : Context::Globals::GetParameters()->HERO_DISCOVER_CHANCE_NATURAL_WONDER());
        iChance = Rules::Economic::Get().AdjustForGameSpeedInverted(iChance);
        if (iChance >= FixedPoint(100)) {
            bSuccess = true;
        } else {
            const int iRoll = pkGame->GetRandNum(
                100, "Rolling for chance to discover a Hero via Natural Wonder");
            bSuccess = iChance.AsInt() >= iRoll;
        }
    }

    if (!bSuccess) return static_cast<GameCore::HeroClassTypes>(-1);
    const GameCore::HeroClassTypes eDiscoveredHero = GetNextHeroClassDiscovery();
    if (eDiscoveredHero == static_cast<GameCore::HeroClassTypes>(-1))
        return static_cast<GameCore::HeroClassTypes>(-1);

    GameCore::Player::HeroDiscoverySourceData kSourceData;
    kSourceData.eSource = GameCore::HeroDiscoverySources::DISCOVERY_SOURCE_NATURAL_WONDER;
    kSourceData.iSourceID = static_cast<int>(eNaturalWonderFeature);
    SetHeroDiscovered(eDiscoveredHero, true, kSourceData);
    Game::HeroesManager::Get().LogEvent(eDiscoveredHero, m_pkParent->GetID(),
        String::Basic("Discovered by: Natural Wonder"));
    return eDiscoveredHero;
}

void Heroes::OnPlayerPropertyChanged(const GameCore::Player::Instance* pkPlayer,
                                     uint uiKey, int iDelta) {
    if (pkPlayer->GetID() != m_pkParent->GetID() || uiKey != 0x625f6199u)
        return;

    for (const auto& kUnit : m_pkParent->GetUnits()) {
        if (!kUnit.IsHero()) continue;

        const int iBaseLifespan = Rules::Units::Shared::Instance::GetUnitBaseLifespan(kUnit.GetType());
        const FixedPoint xLifespanDelta = FixedPoint(iBaseLifespan).ScaleByPercentage(
            FixedPoint(iDelta), nullptr);
        GameCore::Unit::Instance* pkEditUnit = GameCore::Unit::CManager::EditUnit(kUnit.GetComponentID());
        const int iCurLifespan = static_cast<int>(pkEditUnit->GetDynamicProperties().GetVariant(0xb16c65f9u));
        if (iCurLifespan == 0) continue;

        const int iNewLifespan = iCurLifespan + xLifespanDelta.AsInt();
        pkEditUnit->EditDynamicProperties().SetVariant(0xb16c65f9u, iNewLifespan);
        Context::Globals::GetGame()->GetSignals().OnUnitPropertyChanged.Dispatch(pkEditUnit, 0xb16c65f9u);
        Reporting::Event::Send(0xbba42db5u, pkEditUnit->GetComponentID(),
                              static_cast<int>(uiKey));
    }
}

void Heroes::OnCityPropertyChanged(const GameCore::City::Instance* pkCity,
                                   uint uiKey, int iDelta) {
    if (pkCity->GetOwner() != m_pkParent->GetID() || uiKey != 0xabe36d13u)
        return;

    const GameCore::Game::HeroesManager& kHeroesManager = Game::HeroesManager::Get();
    for (const auto& kUnit : m_pkParent->GetUnits()) {
        if (!kUnit.IsHero()) continue;

        const GameCore::HeroClassTypes eHeroClass =
            Game::HeroesManager::GetUnitHeroClassType(kUnit.GetType());
        if (eHeroClass == static_cast<GameCore::HeroClassTypes>(-1)) continue;
        if (kHeroesManager.GetHeroOriginCityID(eHeroClass) != pkCity->GetComponentID()) continue;

        const int iBaseLifespan = Rules::Units::Shared::Instance::GetUnitBaseLifespan(kUnit.GetType());
        const FixedPoint xLifespanDelta = FixedPoint(iBaseLifespan).ScaleByPercentage(
            FixedPoint(iDelta), nullptr);
        GameCore::Unit::Instance* pkEditUnit = GameCore::Unit::CManager::EditUnit(kUnit.GetComponentID());
        const int iCurLifespan = static_cast<int>(pkEditUnit->GetDynamicProperties().GetVariant(0xb16c65f9u));
        if (iCurLifespan == 0) continue;

        const int iNewLifespan = iCurLifespan + xLifespanDelta.AsInt();
        pkEditUnit->EditDynamicProperties().SetVariant(0xb16c65f9u, iNewLifespan);
        Context::Globals::GetGame()->GetSignals().OnUnitPropertyChanged.Dispatch(pkEditUnit, 0xb16c65f9u);
        Reporting::Event::Send(0xbba42db5u, pkEditUnit->GetComponentID(),
                              static_cast<int>(uiKey));
    }
}

bool Heroes::IsAllowedToUse() const {
    return Game::HeroesManager::Get().IsAllowedToUse(m_pkParent->GetID());
}

void Heroes::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    m_abHeroesDiscovered.edit().clear();
    m_aiPlayerInfluenceChances.edit().clear();
    m_aiPlayerSuzerainCount.edit().clear();
    m_aeHeroDiscoveryOrder.edit().clear();
    m_aeHeroClaims.edit().clear();
    UnsubscribeFromSignals();
}

Heroes::~Heroes() = default;

// Linux XP2 RVA 0x269c3c0
String::Basic Heroes::DiscoveryOrderToString() const {
    String::Basic strLogString("Rebuilding Discovery Order");
    const auto& kHeroInfos = Definitions::GetHeroClassDefinitions();
    for (const auto& entry : m_aeHeroDiscoveryOrder.get()) {
        const auto* const pkHeroInfo = kHeroInfos.At(static_cast<uint>(entry.m_eHeroClass));
        const char* strName = pkHeroInfo ? pkHeroInfo->GetName() : "Unknown";
        String::Basic strTemp("");
        strTemp.Format(",%s,%i", Localization::Lookup(strName).toUTF8(), entry.m_iWeight);
        strLogString += strTemp;
    }

    for (auto* const pkHeroInfo : kHeroInfos) {
        if (!pkHeroInfo) continue;
        const auto eHeroClass = static_cast<HeroClassTypes>(pkHeroInfo->GetCollectionIndex());
        bool bFound = false;
        for (const auto& entry : m_aeHeroDiscoveryOrder.get()) {
            if (entry.m_eHeroClass == eHeroClass) {
                bFound = true;
                break;
            }
        }
        if (!bFound) {
            const int iWeight = IsHeroDiscovered(eHeroClass) ? -1 : 0;
            String::Basic strTemp("");
            strTemp.Format(",%s,%i", Localization::Lookup(pkHeroInfo->GetName()).toUTF8(), iWeight);
            strLogString += strTemp;
        }
    }
    return strLogString;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x269e010
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::HeroClaimData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace Serialization {

// Linux XP2 RVA 0x269b5a0
IStream& operator>>(IStream& stream, GameCore::Player::HeroClaimData& value) {
    int version;
    stream >> version;
    stream >> value.m_eHeroClass;
    stream >> value.m_eClaimEra;
    stream >> value.m_iClaimTurn;
    ReadVersioned(stream, value.m_eLastAppearanceEra, version, 6, value.m_eLastAppearanceEra);
    return stream;
}

} // namespace Serialization

// Linux XP2 RVA 0x269dfc0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::HeroDiscoveryWeightData & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x269be30
void Heroes::UnsubscribeFromSignals() {
    m_kOnPlayerInitialized.Unsubscribe();
    m_kOnPlayerPropertyChanged.Unsubscribe();
    m_kOnCityPropertyChanged.Unsubscribe();
    m_kOnBuildingConstructed.Unsubscribe();
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x269be70
void GameCore::Player::Heroes::DoTurn() {}

namespace GameCore::Player {

// Linux XP2 RVA 0x269be80
bool Heroes::IsHeroDiscovered(GameCore::HeroClassTypes eHeroClass) const {
    const GameCore::HeroClassTypes index = Types::GetIndex(eHeroClass);
    return index != static_cast<GameCore::HeroClassTypes>(-1) &&
        m_abHeroesDiscovered.get()[static_cast<unsigned int>(index)];
}

// Linux XP2 RVA 0x269c320
bool Heroes::CanDiscoverHeroes() const {
    return IsAllowedToUse() && m_aeHeroDiscoveryOrder.get().size() != 0;
}

// Linux XP2 RVA 0x269c350
GameCore::HeroClassTypes Heroes::GetNextHeroClassDiscovery() const {
    if (!IsAllowedToUse()) return static_cast<GameCore::HeroClassTypes>(-1);
    const auto& order = m_aeHeroDiscoveryOrder.get();
    if (order.size() == 0) return static_cast<GameCore::HeroClassTypes>(-1);
    GameCore::HeroClassTypes eNextHero = static_cast<GameCore::HeroClassTypes>(-1);
    for (const auto& entry : order) {
        eNextHero = entry.m_eHeroClass != static_cast<GameCore::HeroClassTypes>(-1)
            ? entry.m_eHeroClass : eNextHero;
        if (entry.m_eHeroClass != static_cast<GameCore::HeroClassTypes>(-1)) break;
    }
    return eNextHero;
}

// Linux XP2 RVA 0x269da30
void Heroes::OnPlayerInitialized(GameCore::Player::Instance * pkPlayer) {
    if (pkPlayer && pkPlayer == m_pkParent && IsAllowedToUse() &&
        m_aeHeroDiscoveryOrder.get().size() == 0)
        RebuildHeroDiscoveryOrder();
}

// Linux XP2 RVA 0x269df00
AutoVariableString HeroDiscoveryWeightData::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eHeroClass = %i, m_uiWeight = %i", m_eHeroClass, m_iWeight);
    return text;
}

// Linux XP2 RVA 0x269df60
AutoVariableString HeroClaimData::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eHeroClass = %i, m_eClaimEra = %i, m_iClaimTurn = %i",
        m_eHeroClass, m_eClaimEra, m_iClaimTurn);
    return text;
}

} // namespace GameCore::Player
