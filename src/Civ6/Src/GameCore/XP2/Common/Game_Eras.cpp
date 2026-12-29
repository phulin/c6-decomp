#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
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
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Definition_Properties.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EraParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/src/GameCore/Game/EraThreshold.inl"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_TurnManager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include <cmath>
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include <EASTL/algorithm.h>
#include <EASTL/sort.h>
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/MemberDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsFinalDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/AttackType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.parts/Building_GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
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
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_List.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_GreatWork.parts/Building_GreatWork.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChange.parts/Building_YieldChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.parts/Difficulty.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP1.parts/Era_XP1.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.parts/Era_XP2.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Moment.parts/Moment.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Map_Generator.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.parts/InitializationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Reconstruction/src/GameCore/Definition/AgendaAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Reconstruction/inc/GameCore/Configuration/Game/Resolver/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Reconstruction/inc/GameCore/Configuration/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTag.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Calendar.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IErrorResults1.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Reconstruction/src/GameCore/Lua/Utility/Events.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/UnitTests/UnitTest_Game.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Serializer.h"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Reconstruction/inc/MSVC2012.hpp"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/String/Common/String_Buffer.inl"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/Telemetry/src/Telemetry.inl"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/ResultNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_TurnManager.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/GameCore/Types/Functions.inl"

namespace Serialization {

static const int CurrentVersion = 30;

// Linux XP2 RVA 0x2993570
OStream& operator<<(OStream& stream, const GameCore::Game::Eras::PlayerScores& value) {
    stream << CurrentVersion;
    stream << value.vEraScores;
    stream << value.iEraScorePerCityReligionConversion;
    stream << value.iEraScorePerTechBoost;
    stream << value.iEraScorePerCivicBoost;
    stream << value.iEraScorePerCurrentTech;
    stream << value.iEraScorePerCurrentCivic;
    stream << value.iEraScorePerDistrictConstructed;
    stream << value.iEraScorePerNonBarbarianUnitKilled;
    stream << value.iEraScorePerCorpsKilled;
    stream << value.iEraScorePerArmyKilled;
    stream << value.iEraScorePerTradeRouteCompleted;
    stream << value.iEraScorePerContinentDiscovered;
    stream << value.iEraScorePerNaturalWonderDiscovered;
    stream << value.iEraScorePerNonBarbarianUnitSeaKilled;
    stream << value.iEraScorePerScienceBuildingConstructed;
    stream << value.iEraScorePerCultureBuildingConstructed;
    stream << value.iEraScorePerAerodromeBuildingConstructed;
    stream << value.iEraScorePerIndustrialBuildingConstructed;
    stream << value.iEraScorePerSpySuccessfulMission;
    stream << value.iEraScorePerArtifactExtracted;
    stream << value.iEraScorePerGreatPersonEarned;
    stream << value.iEraScorePerNonBarbarianUnitKilledByGDR;
    stream << value.iEraScorePerUnitPromotionEarned;
    return stream;
}

// Linux XP2 RVA 0x29936b0
IStream& operator>>(IStream& stream, GameCore::Game::Eras::PlayerScores& value) {
    int version;
    stream >> version;
    stream >> value.vEraScores;
    if (version <= 17) {
        eastl::vector<int> unused;
        stream >> unused;
    }
    ReadVersioned(stream, value.iEraScorePerCityReligionConversion, version, 9, 0);
    ReadVersioned(stream, value.iEraScorePerTechBoost, version, 12, 0);
    ReadVersioned(stream, value.iEraScorePerCivicBoost, version, 12, 0);
    ReadVersioned(stream, value.iEraScorePerCurrentTech, version, 29, 0);
    ReadVersioned(stream, value.iEraScorePerCurrentCivic, version, 29, 0);
    ReadVersioned(stream, value.iEraScorePerDistrictConstructed, version, 13, 0);
    ReadVersioned(stream, value.iEraScorePerNonBarbarianUnitKilled, version, 13, 0);
    ReadVersioned(stream, value.iEraScorePerCorpsKilled, version, 23, 0);
    ReadVersioned(stream, value.iEraScorePerArmyKilled, version, 23, 0);
    ReadVersioned(stream, value.iEraScorePerTradeRouteCompleted, version, 13, 0);
    ReadVersioned(stream, value.iEraScorePerContinentDiscovered, version, 14, 0);
    ReadVersioned(stream, value.iEraScorePerNaturalWonderDiscovered, version, 14, 0);
    ReadVersioned(stream, value.iEraScorePerNonBarbarianUnitSeaKilled, version, 20, 0);
    ReadVersioned(stream, value.iEraScorePerScienceBuildingConstructed, version, 20, 0);
    ReadVersioned(stream, value.iEraScorePerCultureBuildingConstructed, version, 20, 0);
    ReadVersioned(stream, value.iEraScorePerAerodromeBuildingConstructed, version, 20, 0);
    ReadVersioned(stream, value.iEraScorePerIndustrialBuildingConstructed, version, 20, 0);
    ReadVersioned(stream, value.iEraScorePerSpySuccessfulMission, version, 21, 0);
    ReadVersioned(stream, value.iEraScorePerArtifactExtracted, version, 21, 0);
    ReadVersioned(stream, value.iEraScorePerGreatPersonEarned, version, 21, 0);
    ReadVersioned(stream, value.iEraScorePerNonBarbarianUnitKilledByGDR, version, 28, 0);
    ReadVersioned(stream, value.iEraScorePerUnitPromotionEarned, version, 30, 0);
    value.vEraScores.resize(22, 0);
    return stream;
}

// Linux XP2 RVA 0x2993ae0
OStream& operator<<(OStream& stream, const GameCore::Game::Eras::PlayerChoices& value) {
    stream << CurrentVersion;
    stream << value.vCommemorateOptions;
    stream << value.vComplimentOptions;
    stream << value.vActiveCommemorations;
    stream << value.iNumAllowedCommemorations;
    return stream;
}

// Linux XP2 RVA 0x2993b40
IStream& operator>>(IStream& stream, GameCore::Game::Eras::PlayerChoices& value) {
    int version;
    stream >> version;
    if (version >= 3 && version < 6) {
        for (int i = 0; i < 3; ++i) {
            int unused;
            stream >> unused;
        }
    }
    ReadVersioned(stream, value.vCommemorateOptions, version, 6, value.vCommemorateOptions);
    ReadVersioned(stream, value.vComplimentOptions, version, 6, value.vComplimentOptions);
    ReadVersioned(stream, value.vActiveCommemorations, version, 10, value.vActiveCommemorations);
    ReadVersioned(stream, value.iNumAllowedCommemorations, version, 10,
                  value.vCommemorateOptions.empty() ? 0 : 1);
    if (version >= 6 && version < 17) value.vCommemorateOptions.clear();
    if (version >= 10 && version < 17) value.vActiveCommemorations.clear();
    return stream;
}

// Linux XP2 RVA 0x2993c70
OStream& operator<<(OStream& stream, const GameCore::Game::Eras::PlayerThresholds& value) {
    stream << CurrentVersion;
    stream << value.iGoldenAgeBaseThreshold;
    stream << value.iDarkAgeBaseThreshold;
    stream << value.iBaseline;
    stream << value.vThresholdShifts;
    return stream;
}

// Linux XP2 RVA 0x2993cd0
IStream& operator>>(IStream& stream, GameCore::Game::Eras::PlayerThresholds& value) {
    int version;
    stream >> version;
    stream >> value.iGoldenAgeBaseThreshold;
    stream >> value.iDarkAgeBaseThreshold;
    ReadVersioned(stream, value.iBaseline, version, 25, 0);
    ReadVersioned(stream, value.vThresholdShifts, version, 18, value.vThresholdShifts);
    value.vThresholdShifts.resize(11, 0);
    return stream;
}

// Linux XP2 RVA 0x2993d70
OStream& operator<<(OStream& stream, const GameCore::Game::Eras& value) {
    stream << CurrentVersion;
    stream << value.m_eCurrentGameEra;
    stream << value.m_iCurrentEraStartTurn;
    stream << value.m_iNextEraCountdown;
    stream << value.m_bPlayerErasChanged;
    stream << value.m_bStartingThresholdsCalculated;
    stream << value.m_vCurrentGoldenAges;
    stream << value.m_vCurrentDarkAges;
    stream << value.m_vCurrentChoices;
    stream << value.m_vCurrentScores;
    stream << value.m_vPreviousScores;
    stream << value.m_vPreviousPreviousScores;
    stream << value.m_vCurrentThresholds;
    stream << value.m_vSuperGoldenAgeCredits;
    stream << value.m_vAlwaysAllowCommemorationQuestCounts;
    stream << value.m_vExtraEraScorePerPrideMoment;
    stream << value.m_vMinScoreForExtraEraScore;
    stream << value.m_vPreviousThresholds;
    return stream;
}

// Linux XP2 RVA 0x2993ea0
IStream& operator>>(IStream& stream, GameCore::Game::Eras& value) {
    int version;
    stream >> version;
    stream >> value.m_eCurrentGameEra;
    ReadVersioned(stream, value.m_iCurrentEraStartTurn.edit(), version, 19, -1);
    stream >> value.m_iNextEraCountdown;
    stream >> value.m_bPlayerErasChanged;
    ReadVersioned(stream, value.m_bStartingThresholdsCalculated.edit(), version, 27, true);
    stream >> value.m_vCurrentGoldenAges;
    stream >> value.m_vCurrentDarkAges;
    if (version == 2 || version == 3) {
        eastl::vector<int> unused;
        stream >> unused;
    }
    ReadVersioned(stream, value.m_vCurrentChoices.edit(), version, 3,
                  value.m_vCurrentChoices.get());
    ReadVersioned(stream, value.m_vCurrentScores.edit(), version, 4,
                  value.m_vCurrentScores.get());
    ReadVersioned(stream, value.m_vPreviousScores.edit(), version, 5,
                  value.m_vPreviousScores.get());
    ReadVersioned(stream, value.m_vPreviousPreviousScores.edit(), version, 26,
                  value.m_vPreviousPreviousScores.get());
    if (version >= 7 && version <= 9) {
        eastl::vector<int> unused;
        stream >> unused;
    }
    ReadVersioned(stream, value.m_vCurrentThresholds.edit(), version, 8,
                  value.m_vCurrentThresholds.get());
    ReadVersioned(stream, value.m_vSuperGoldenAgeCredits.edit(), version, 11,
                  value.m_vSuperGoldenAgeCredits.get());
    ReadVersioned(stream, value.m_vAlwaysAllowCommemorationQuestCounts.edit(), version, 15,
                  value.m_vAlwaysAllowCommemorationQuestCounts.get());
    ReadVersioned(stream, value.m_vExtraEraScorePerPrideMoment.edit(), version, 16,
                  value.m_vExtraEraScorePerPrideMoment.get());
    ReadVersioned(stream, value.m_vMinScoreForExtraEraScore.edit(), version, 24,
                  value.m_vMinScoreForExtraEraScore.get());
    ReadVersioned(stream, value.m_vPreviousThresholds.edit(), version, 22,
                  value.m_vPreviousThresholds.get());
    return stream;
}

} // namespace Serialization

namespace GameCore { extern YieldTypes YIELD_SCIENCE; }

namespace GameCore::Game {

// Linux XP2 RVA 0x29946a0
Eras::PlayerThresholds::PlayerThresholds() {
    Reset();
}

// Linux XP2 RVA 0x29946e0
void Eras::PlayerThresholds::Reset() {
    SetBaseline(0);
    vThresholdShifts.clear();
    vThresholdShifts.resize(11, 0);
}

// Linux XP2 RVA 0x2994720
void Eras::PlayerThresholds::SetBaseline(int iValue) {
    iBaseline = iValue;
    iGoldenAgeBaseThreshold = iValue;
    iGoldenAgeBaseThreshold += Rules::Economic::Get().AdjustForGameSpeed(
        Context::Globals::GetParameters()->GOLDEN_AGE_SCORE_BASE_THRESHOLD(),
        GameCore::GameSpeed_ScalingTypes::SCALING_SLIGHT);
    iDarkAgeBaseThreshold = iBaseline;
    iDarkAgeBaseThreshold += Rules::Economic::Get().AdjustForGameSpeed(
        Context::Globals::GetParameters()->DARK_AGE_SCORE_BASE_THRESHOLD(),
        GameCore::GameSpeed_ScalingTypes::SCALING_SLIGHT);
}

// Linux XP2 RVA 0x2994970
GameCore::Game::Eras* Eras::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Game_Eras.cpp"),
        0x1c4, 0x33, 0) Eras();
}

// Linux XP2 RVA 0x29949e0
Eras::Eras()
    : GameCore::Game::Component::IInstance(),
      m_syncArchive(*this, AutoVariableString("GameEras"), AutoVariable::GetSyncManager()),
      m_eCurrentGameEra(AutoVariableString("m_eCurrentGameEra"), m_syncArchive, GameCore::EraTypes(-1), false),
      m_iCurrentEraStartTurn(AutoVariableString("m_iCurrentEraStartTurn"), m_syncArchive, -1, false),
      m_iNextEraCountdown(AutoVariableString("m_iNextEraCountdown"), m_syncArchive, -1, false),
      m_bPlayerErasChanged(AutoVariableString("m_bPlayerErasChanged"), m_syncArchive, false, false),
      m_bStartingThresholdsCalculated(AutoVariableString("m_bStartingThresholdsCalculated"), m_syncArchive, false, false),
      m_vCurrentGoldenAges(AutoVariableString("m_vCurrentGoldenAges"), m_syncArchive),
      m_vCurrentDarkAges(AutoVariableString("m_vCurrentDarkAges"), m_syncArchive),
      m_vSuperGoldenAgeCredits(AutoVariableString("m_vSuperGoldenAgeCredits"), m_syncArchive),
      m_vAlwaysAllowCommemorationQuestCounts(AutoVariableString("m_vAlwaysAllowCommemorationQuestCounts"), m_syncArchive),
      m_vExtraEraScorePerPrideMoment(AutoVariableString("m_vExtraEraScorePerPrideMoment"), m_syncArchive),
      m_vMinScoreForExtraEraScore(AutoVariableString("m_vMinScoreForExtraEraScore"), m_syncArchive),
      m_vCurrentScores(AutoVariableString("m_vCurrentScores"), m_syncArchive),
      m_vPreviousScores(AutoVariableString("m_vPreviousScores"), m_syncArchive),
      m_vPreviousPreviousScores(AutoVariableString("m_vPreviousPreviousScores"), m_syncArchive),
      m_vCurrentChoices(AutoVariableString("m_vCurrentChoices"), m_syncArchive),
      m_vCurrentThresholds(AutoVariableString("m_vCurrentThresholds"), m_syncArchive),
      m_vPreviousThresholds(AutoVariableString("m_vPreviousThresholds"), m_syncArchive) {}

// Linux XP2 RVA 0x29967e0
void Eras::GetPlayerCommemorateChoices(GameCore::PlayerTypes ePlayer, CommemorateOptions& vChoices) const {
    vChoices.clear();
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer == -1 || iPlayer >= static_cast<int>(m_vCurrentChoices.get().size())) return;
    vChoices = m_vCurrentChoices.get()[iPlayer].vCommemorateOptions;
}

// Linux XP2 RVA 0x2996880
int Eras::GetPlayerCurrentScore(GameCore::PlayerTypes ePlayer) const {
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer == -1 || iPlayer >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[iPlayer].GetTotalScore();
}

// Linux XP2 RVA 0x2996920
bool Eras::HasActiveCommemoration(GameCore::PlayerTypes ePlayer, GameCore::CommemorationTypes eCommemoration) const {
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer == -1) return false;
    if (eCommemoration == static_cast<GameCore::CommemorationTypes>(-1)) return false;
    if (iPlayer >= static_cast<int>(m_vCurrentChoices.get().size())) return false;
    const auto& vActive = m_vCurrentChoices.get()[iPlayer].vActiveCommemorations;
    for (GameCore::CommemorationTypes eActiveCommemoration : vActive) {
        if (eActiveCommemoration == eCommemoration) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2996bb0
void Eras::ChangeExtraScorePerPrideMoment(GameCore::PlayerTypes ePlayer, int iDelta) {
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer == -1 || iPlayer >= static_cast<int>(m_vExtraEraScorePerPrideMoment.get().size())) return;
    m_vExtraEraScorePerPrideMoment.edit()[iPlayer] += iDelta;
}

// Linux XP2 RVA 0x2996c00
int Eras::GetExtraScorePerPrideMoment(GameCore::PlayerTypes ePlayer) const {
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer == -1 || iPlayer >= static_cast<int>(m_vExtraEraScorePerPrideMoment.get().size())) return 0;
    return m_vExtraEraScorePerPrideMoment.get()[iPlayer];
}

// Linux XP2 RVA 0x2996c40
void Eras::SetMinScoreForExtraEraScore(GameCore::PlayerTypes ePlayer, int iNewValue) {
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer == -1 || iPlayer >= static_cast<int>(m_vMinScoreForExtraEraScore.get().size())) return;
    m_vMinScoreForExtraEraScore.edit()[iPlayer] = iNewValue;
}

// Linux XP2 RVA 0x2996c90
int Eras::GetMinScoreForExtraEraScore(GameCore::PlayerTypes ePlayer) const {
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer == -1 || iPlayer >= static_cast<int>(m_vMinScoreForExtraEraScore.get().size())) return 0;
    return m_vMinScoreForExtraEraScore.get()[iPlayer];
}

// Linux XP2 RVA 0x29961d0
void Eras::SetCurrentEra(GameCore::EraTypes eEra) {
    if (m_eCurrentGameEra != eEra) {
        const GameCore::EraTypes eOldEra = m_eCurrentGameEra.get();
        m_eCurrentGameEra = eEra;
        GameCore::Game::Instance* pkGame = Context::Globals::EditGame();
        if (!pkGame) return;
        const GameCore::Configuration::Game::Instance* const pkGameConfig = Context::Globals::GetConfiguration();
        if (!pkGameConfig) return;
        const GameCore::EraTypes eStartingGameEra = Types::GetIndex(pkGameConfig->GetStartEra());
        m_iCurrentEraStartTurn = eEra == eStartingGameEra
            ? pkGameConfig->GetStartTurn() : pkGame->GetCurrentGameTurn();
        pkGame->GetSignals().OnGameEraChanged.Dispatch(eOldEra, eEra);
        Reporting::Event::Send(0xf50673b7u,
            static_cast<int>(eOldEra), static_cast<int>(eEra));
    }
}

// Linux XP2 RVA 0x2996730
bool Eras::HasHeroicGoldenAge(GameCore::PlayerTypes ePlayer) const {
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer == -1 || iPlayer >= static_cast<int>(m_vCurrentChoices.get().size())) return false;
    if (HasGoldenAge(ePlayer)) {
        const int iActiveCommemorations = static_cast<int>(
            m_vCurrentChoices.get()[iPlayer].vActiveCommemorations.size());
        const int iTotalCommemorations = iActiveCommemorations +
            m_vCurrentChoices.get()[iPlayer].iNumAllowedCommemorations;
        if (iTotalCommemorations > 1) return true;
    }
    return false;
}

// Linux XP2 RVA 0x299a2a0
void Eras::SetGoldenAge(GameCore::PlayerTypes ePlayer, bool bIsGoldenAge) {
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer < 0 || iPlayer >= static_cast<int>(m_vCurrentGoldenAges.get().size())) return;
    if (bIsGoldenAge == HasGoldenAge(ePlayer)) return;
    m_vCurrentGoldenAges.edit()[iPlayer] = bIsGoldenAge;
    if (GameCore::Game::Instance* pkGame = Context::Globals::EditGame())
        pkGame->GetSignals().OnPlayerGoldenAgeChanged.Dispatch(ePlayer, bIsGoldenAge);
}

// Linux XP2 RVA 0x299a320
void Eras::SetDarkAge(GameCore::PlayerTypes ePlayer, bool bIsDarkAge) {
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer < 0 || iPlayer >= static_cast<int>(m_vCurrentGoldenAges.get().size())) return;
    if (bIsDarkAge == HasDarkAge(ePlayer)) return;
    m_vCurrentDarkAges.edit()[iPlayer] = bIsDarkAge;
    if (GameCore::Game::Instance* pkGame = Context::Globals::EditGame())
        pkGame->GetSignals().OnPlayerDarkAgeChanged.Dispatch(ePlayer, bIsDarkAge);
}

// Linux XP2 RVA 0x2999b40
void Eras::Commemorate(GameCore::PlayerTypes ePlayer, GameCore::CommemorationTypes eCommemoration) {
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer == -1 || iPlayer >= static_cast<int>(m_vCurrentChoices.get().size())) return;
    if (!Definitions::GetCommemorationTypeDefinitions().At(static_cast<uint>(eCommemoration))) return;
    if (m_vCurrentChoices.get()[iPlayer].iNumAllowedCommemorations <= 0) return;
    --m_vCurrentChoices.edit()[iPlayer].iNumAllowedCommemorations;
    m_vCurrentChoices.edit()[iPlayer].vActiveCommemorations.push_back(eCommemoration);

    GameCore::Game::Instance* pkGame = Context::Globals::EditGame();
    if (!pkGame) return;
    pkGame->GetSignals().OnCommemorationBegun.Dispatch(eCommemoration, ePlayer);
    Reporting::Event::Send(0x2c333ac8u, iPlayer);

    GameCore::Interfaces::ILogFile1* pLog = Context::Globals::GetLogging()->GetLogFile(0x40c815e3u);
    if (!pLog || !pLog->IsEnabled()) return;
    const auto eCurrentEra = GetCurrentEra();
    const GameCore::Definition::Era* const pkEraInfo =
        Definitions::GetEraDefinitions().At(static_cast<uint>(eCurrentEra));
    if (!pkEraInfo) return;
    const GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(ePlayer);
    ::String::Basic sLogString("");
    const GameCore::Definition::CommemorationType* const pkCommemorationInfo =
        Definitions::GetCommemorationTypeDefinitions().Find(static_cast<uint>(eCommemoration));
    if (!pkCommemorationInfo) return;
    sLogString.Format("%d, %s, %s, %s", GetParent()->GetCurrentGameTurn(), pkEraInfo->GetName(),
        kPlayer.GetCivilizationDescription(), pkCommemorationInfo->GetCommemorationType());
    pLog->Message(sLogString.c_str());
}

// Linux XP2 RVA 0x2997ad0
void Eras::UncommemorateAll(GameCore::PlayerTypes ePlayer) {
    GameCore::Game::Instance* pkGame = Context::Globals::EditGame();
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer < 0 || !pkGame || iPlayer >= static_cast<int>(m_vCurrentChoices.get().size())) return;
    for (uint i = 0; i < m_vCurrentChoices.get()[iPlayer].vActiveCommemorations.size(); ++i) {
        const GameCore::CommemorationTypes eOldCommemoration =
            m_vCurrentChoices.get()[iPlayer].vActiveCommemorations[i];
        if (eOldCommemoration == static_cast<GameCore::CommemorationTypes>(-1)) continue;
        m_vCurrentChoices.edit()[iPlayer].vActiveCommemorations[i] =
            static_cast<GameCore::CommemorationTypes>(-1);
        pkGame->GetSignals().OnCommemorationEnded.Dispatch(eOldCommemoration, ePlayer);
    }
    m_vCurrentChoices.edit()[iPlayer].vActiveCommemorations.clear();
}

// Linux XP2 RVA 0x2999d50
void Eras::ComplimentPrideMoment(GameCore::PlayerTypes ePlayer, int iMomentID) {
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer == -1 || iPlayer >= static_cast<int>(m_vCurrentChoices.get().size())) return;
    bool bValidMoment = false;
    for (int iValidID : m_vCurrentChoices.get()[iPlayer].vComplimentOptions) {
        if (iValidID == iMomentID) {
            bValidMoment = true;
            break;
        }
    }
    if (!bValidMoment) return;
    m_vCurrentChoices.edit()[iPlayer].vComplimentOptions.clear();
    GameCore::Game::Instance* pkGame = Context::Globals::EditGame();
    if (!pkGame) return;
    const GameCore::Game::History::Moment* const pkMoment =
        GameCore::Game::History::Manager::Get().GetMomentByID(iMomentID);
    if (!pkMoment) return;
    GameCore::PlayerTypes eRecipient = pkMoment->GetActingPlayerID();
    if (eRecipient == GameCore::PlayerTypes::NO_PLAYER) return;
    pkGame->GetSignals().OnPrideMomentComplimented.Dispatch(
        iMomentID, pkMoment->GetType(), ePlayer, eRecipient);
}

// Linux XP2 RVA 0x2999e70
void Eras::ChangePlayerAlwaysAllowedCommemorationQuestCount(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer == -1 || iPlayer >= static_cast<int>(m_vAlwaysAllowCommemorationQuestCounts.get().size())) return;
    m_vAlwaysAllowCommemorationQuestCounts.edit()[iPlayer] += iAmount;
}

// Linux XP2 RVA 0x2994250
int Eras::PlayerScores::GetTotalScore() const {
    unsigned total = 0;
    for (int score : vEraScores) total += score;
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2994790
int Eras::PlayerThresholds::GetGoldenAgeThreshold() const {
    unsigned total = iGoldenAgeBaseThreshold;
    for (int shift : vThresholdShifts) total += shift;
    const int result = static_cast<int>(total);
    return result < 0 ? 0 : result;
}

// Linux XP2 RVA 0x29947e0
int Eras::PlayerThresholds::GetDarkAgeThreshold() const {
    unsigned total = iDarkAgeBaseThreshold;
    for (int shift : vThresholdShifts) total += shift;
    const int result = static_cast<int>(total);
    return result < 0 ? 0 : result;
}

// Linux XP2 RVA 0x29962e0
void Eras::UnsubscribeFromSignals() {
    if (!GetParent()) return;
    m_kOnTechnologyBoostTriggeredHandle.Unsubscribe();
    m_kOnCivicBoostTriggeredHandle.Unsubscribe();
    m_kOnTechnologyResearchedHandle.Unsubscribe();
    m_kOnCivicCulturevatedHandle.Unsubscribe();
    m_kOnCityChangesReligionHandle.Unsubscribe();
    m_kOnDistrictConstructedHandle.Unsubscribe();
    m_kOnCombatOccurredHandle.Unsubscribe();
    m_kOnTradeRouteEndedHandle.Unsubscribe();
    m_kOnFindNewContinentHandle.Unsubscribe();
    m_kOnFindWonderHandle.Unsubscribe();
    m_kOnAchieveMomentHandle.Unsubscribe();
    m_kOnBuildingConstructedHandle.Unsubscribe();
    m_kOnSpyDisruptRocketry.Unsubscribe();
    m_kOnSpyGreatWorkHeist.Unsubscribe();
    m_kOnSpyRecruitPartisans.Unsubscribe();
    m_kOnSpySabotageProduction.Unsubscribe();
    m_kOnSpySiphonFunds.Unsubscribe();
    m_kOnSpyStealTechBoost.Unsubscribe();
    m_kOnSpyFabricateScandal.Unsubscribe();
    m_kOnSpyFomentUnrest.Unsubscribe();
    m_kOnSpyNeutralizeGovernor.Unsubscribe();
    m_kOnSpyBreachDam.Unsubscribe();
    m_kOnArtifactExtracted.Unsubscribe();
    m_kOnGreatPersonCreated.Unsubscribe();
    m_kOnTeamVictorious.Unsubscribe();
    m_kOnPromotionEarned.Unsubscribe();
}

// Linux XP2 RVA 0x2996610
int Eras::GetCurrentEraNumPlayersMoreAdvanced() const {
    if (GetCurrentEra() != EraTypes::NO_ERA) {
        int count = 0;
        for (const auto* player : Context::Globals::GetPlayerManager().GetAliveMajors()) {
            if (!player) continue;
            const auto era = player->GetEra();
            if (GetCurrentEra() != era && Rules::Era::Get().GetMaxEra(GetCurrentEra(), era) == era)
                ++count;
        }
        return count;
    }
    return 0;
}

// Linux XP2 RVA 0x29966c0
int Eras::GetCurrentEraNumPlayersAsOrLessAdvanced() const {
    const int alive = Context::Globals::GetPlayerManager().GetAliveMajorsCount();
    return alive - GetCurrentEraNumPlayersMoreAdvanced();
}

uint Eras::ms_uiComponentIndex = ~0u;
uint Eras::ms_uiComponentID = 0;

// Linux XP2 RVA 0x29941d0
Eras::PlayerScores::PlayerScores() {
    Reset();
}

// Linux XP2 RVA 0x2994200
void Eras::PlayerScores::Reset() {
    vEraScores.clear();
    vEraScores.resize(22, 0);
    iEraScorePerTechBoost = 0;
    iEraScorePerCivicBoost = 0;
    iEraScorePerCurrentTech = 0;
    iEraScorePerCurrentCivic = 0;
    iEraScorePerCityReligionConversion = 0;
    iEraScorePerDistrictConstructed = 0;
    iEraScorePerNonBarbarianUnitKilled = 0;
    iEraScorePerCorpsKilled = 0;
    iEraScorePerArmyKilled = 0;
    iEraScorePerTradeRouteCompleted = 0;
    iEraScorePerContinentDiscovered = 0;
    iEraScorePerNaturalWonderDiscovered = 0;
    iEraScorePerNonBarbarianUnitSeaKilled = 0;
    iEraScorePerScienceBuildingConstructed = 0;
    iEraScorePerCultureBuildingConstructed = 0;
    iEraScorePerAerodromeBuildingConstructed = 0;
    iEraScorePerIndustrialBuildingConstructed = 0;
    iEraScorePerSpySuccessfulMission = 0;
    iEraScorePerArtifactExtracted = 0;
    iEraScorePerGreatPersonEarned = 0;
    iEraScorePerNonBarbarianUnitKilledByGDR = 0;
    iEraScorePerUnitPromotionEarned = 0;
}

// Linux XP2 RVA 0x2994290
::String::Basic Eras::PlayerScores::GetLogString() const {
    if (vEraScores.size() != 22) return String::Basic("");
    String::Basic result("");
    String::Basic item("");
    for (int i = 0; i < 22; ++i) {
        item.Format("%d, ", vEraScores[i]);
        result += item;
    }
    item.Format("%d", GetTotalScore());
    result += item;
    return result;
}

// Linux XP2 RVA 0x2994540
Eras::PlayerChoices::PlayerChoices() {
    Reset();
}

// Linux XP2 RVA 0x2994590
void Eras::PlayerChoices::Reset() {
    vCommemorateOptions.clear();
    vComplimentOptions.clear();
    vActiveCommemorations.clear();
    iNumAllowedCommemorations = 0;
}

// Linux XP2 RVA 0x2994830
int Eras::PlayerThresholds::GetBaseline() const {
    return iBaseline;
}

// Linux XP2 RVA 0x29962c0
void Eras::Uninitialize() {
    Reset();
    UnsubscribeFromSignals();
}

// Linux XP2 RVA 0x29948b0
const GameCore::Game::Eras & Eras::Get() {
    return *static_cast<const Eras*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29948d0
GameCore::Game::Eras & Eras::Edit() {
    return *static_cast<Eras*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29948f0
void Eras::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x299a620
void Eras::LogGoldenAgesAndDarkAges(EraTypes eEra, const eastl::vector<bool>& vPreviousGoldenAges,
                                    const eastl::vector<bool>& vPreviousDarkAges) {
    Interfaces::ILogFile1* pLog = Context::Globals::GetLogging()->GetLogFile(0x40c815e3u);
    if (!pLog || !pLog->IsEnabled()) return;
    const int iTurn = GetParent()->GetCurrentGameTurn();
    const auto* const pkEraInfo = Definitions::GetEraDefinitions().At(static_cast<uint>(eEra));
    if (!pkEraInfo) return;

    ::String::Basic sLogString("");
    for (const PlayerTypes ePlayer : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
        const int iPlayer = static_cast<int>(ePlayer);
        if (iPlayer == -1 || static_cast<int>(vPreviousGoldenAges.size()) <= iPlayer
            || static_cast<int>(vPreviousDarkAges.size()) <= iPlayer
            || static_cast<int>(m_vCurrentScores.get().size()) <= iPlayer) continue;

        const Player::Instance& kPlayer = Context::Globals::GetPlayer(ePlayer);
        ::String::Basic sDarkAge(HasDarkAge(ePlayer)
            ? vPreviousDarkAges[iPlayer] ? "DarkAge Consecutive" : "DarkAge" : "-");
        ::String::Basic sGoldenAge(HasGoldenAge(ePlayer)
            ? vPreviousGoldenAges[iPlayer] ? "GoldenAge Consecutive" : "GoldenAge" : "-");
        ::String::Basic sCommemorations("");
        const auto& kCommemorations = Definitions::GetCommemorationTypeDefinitions();
        const auto& vActiveCommemorations = m_vCurrentChoices.get()[iPlayer].vActiveCommemorations;
        for (const auto& eCommemoration : vActiveCommemorations) {
            if (!sCommemorations.IsEmpty()) sCommemorations += " / ";
            sCommemorations += kCommemorations.At(static_cast<uint>(eCommemoration))->GetCommemorationType();
        }
        sLogString.Format("%d, %s, %s, %s, %s, %s, %d, %s", iTurn, pkEraInfo->GetName(),
                          kPlayer.GetCivilizationDescription(), sDarkAge.c_str(), sGoldenAge.c_str(),
                          sCommemorations.c_str(), m_vCurrentScores.get()[iPlayer].GetTotalScore(),
                          m_vCurrentScores.get()[iPlayer].GetLogString().c_str());
        pLog->Message(sLogString.c_str());
    }
}

// Linux XP2 RVA 0x29966f0
bool Eras::HasGoldenAge(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    const auto& values = m_vCurrentGoldenAges.get();
    if (index == -1 || index >= static_cast<int>(values.size())) return false;
    return values[index];
}

// Linux XP2 RVA 0x29967a0
bool Eras::HasDarkAge(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    const auto& values = m_vCurrentDarkAges.get();
    if (index == -1 || index >= static_cast<int>(values.size())) return false;
    return values[index];
}

// Linux XP2 RVA 0x29969f0
int Eras::GetPlayerNumAllowedCommemorations(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    return index == -1 || index >= static_cast<int>(m_vCurrentChoices.get().size()) ? 0 : m_vCurrentChoices.get()[index].iNumAllowedCommemorations;
}

// Linux XP2 RVA 0x2996b70
bool Eras::IsPlayerAlwaysAllowedCommemorationQuest(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vAlwaysAllowCommemorationQuestCounts.get().size())) return false;
    return m_vAlwaysAllowCommemorationQuestCounts.get()[index] > 0;
}

// Linux XP2 RVA 0x2998cd0
void Eras::ChangePlayerEraScorePerTechBoost(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerTechBoost += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}

// Linux XP2 RVA 0x2998d40
void Eras::ChangePlayerEraScorePerCivicBoost(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerCivicBoost += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}

// Linux XP2 RVA 0x2998e90
void Eras::ChangePlayerEraScorePerCityReligionConversion(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerCityReligionConversion += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}

// Linux XP2 RVA 0x2998f00
void Eras::ChangePlayerEraScorePerDistrictConstructed(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerDistrictConstructed += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}

// Linux XP2 RVA 0x2998f70
void Eras::ChangePlayerEraScorePerCorpsKilled(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerCorpsKilled += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}

// Linux XP2 RVA 0x2998fe0
void Eras::ChangePlayerEraScorePerArmyKilled(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerArmyKilled += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}

// Linux XP2 RVA 0x29990c0
void Eras::ChangePlayerEraScorePerTradeRouteCompleted(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerTradeRouteCompleted += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}

// Linux XP2 RVA 0x2999130
void Eras::ChangePlayerEraScorePerContinentDiscovered(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerContinentDiscovered += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}

// Linux XP2 RVA 0x29991a0
void Eras::ChangePlayerEraScorePerNaturalWonderDiscovered(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerNaturalWonderDiscovered += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}

// Linux XP2 RVA 0x2999050
void Eras::ChangePlayerEraScorePerNonBarbarianUnitSeaKilled(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerNonBarbarianUnitSeaKilled += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}

// Linux XP2 RVA 0x2999210
void Eras::ChangePlayerEraScorePerScienceBuildingConstructed(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerScienceBuildingConstructed += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}

// Linux XP2 RVA 0x2999280
void Eras::ChangePlayerEraScorePerCultureBuildingConstructed(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerCultureBuildingConstructed += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}

// Linux XP2 RVA 0x29992f0
void Eras::ChangePlayerEraScorePerAerodromeBuildingConstructed(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerAerodromeBuildingConstructed += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}

// Linux XP2 RVA 0x2999360
void Eras::ChangePlayerEraScorePerIndustrialBuildingConstructed(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerIndustrialBuildingConstructed += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}

// Linux XP2 RVA 0x29993d0
void Eras::ChangePlayerEraScorePerSpySuccessfulMission(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerSpySuccessfulMission += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}

// Linux XP2 RVA 0x2999440
void Eras::ChangePlayerEraScorePerArtifactExtracted(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerArtifactExtracted += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}

// Linux XP2 RVA 0x29994b0
void Eras::ChangePlayerEraScorePerGreatPersonEarned(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerGreatPersonEarned += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}

// Linux XP2 RVA 0x2999520
void Eras::ChangePlayerEraScorePerNonBarbarianUnitKilledByGDR(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerNonBarbarianUnitKilledByGDR += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}

// Linux XP2 RVA 0x2999600
int Eras::GetPlayerEraScorePerTechBoost(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerTechBoost;
}

// Linux XP2 RVA 0x2999640
int Eras::GetPlayerEraScorePerCivicBoost(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerCivicBoost;
}

// Linux XP2 RVA 0x2999700
int Eras::GetPlayerEraScorePerCityReligionConversion(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerCityReligionConversion;
}

// Linux XP2 RVA 0x2999740
int Eras::GetPlayerEraScorePerDistrictConstructed(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerDistrictConstructed;
}

// Linux XP2 RVA 0x2999840
int Eras::GetPlayerEraScorePerTradeRouteCompleted(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerTradeRouteCompleted;
}

// Linux XP2 RVA 0x2999880
int Eras::GetPlayerEraScorePerContinentDiscovered(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerContinentDiscovered;
}

// Linux XP2 RVA 0x29998c0
int Eras::GetPlayerEraScorePerNaturalWonderDiscovered(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerNaturalWonderDiscovered;
}

// Linux XP2 RVA 0x2999940
int Eras::GetPlayerEraScorePerCultureBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerScienceBuildingConstructed;
}

// Linux XP2 RVA 0x2999900
int Eras::GetPlayerEraScorePerScienceBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerCultureBuildingConstructed;
}

// Linux XP2 RVA 0x2999980
int Eras::GetPlayerEraScorePerAerodromeBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerAerodromeBuildingConstructed;
}

// Linux XP2 RVA 0x29999c0
int Eras::GetPlayerEraScorePerIndustrialBuildingConstructed(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerIndustrialBuildingConstructed;
}

// Linux XP2 RVA 0x2999a00
int Eras::GetPlayerEraScorePerSpySuccessfulMission(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerSpySuccessfulMission;
}

// Linux XP2 RVA 0x2999a40
int Eras::GetPlayerEraScorePerArtifactExtracted(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerArtifactExtracted;
}

// Linux XP2 RVA 0x2999a80
int Eras::GetPlayerEraScorePerGreatPersonEarned(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerGreatPersonEarned;
}

// Linux XP2 RVA 0x299ab90
void Eras::LogPrideMoment(int momentId, MomentTypes momentType, PlayerTypes player) {
    Interfaces::ILogFile1* pLog = Context::Globals::GetLogging()->GetLogFile(0x40c815e3u);
    if (!pLog || !pLog->IsEnabled() || Context::Globals::GetLogging()->GetTypeLevel(0xb10225beu) == 0)
        return;
    const EraTypes eEra = GetCurrentEra();
    const auto* const pkEraInfo = Definitions::GetEraDefinitions().At(static_cast<uint>(eEra));
    if (!pkEraInfo) return;

    const Player::Instance& kPlayer = Context::Globals::GetPlayer(player);
    ::String::Basic sLogString("");
    const auto* const pkMomentInfo = Definitions::GetMomentDefinitions().Find(static_cast<uint>(momentType));
    if (!pkMomentInfo) return;
    sLogString.Format("%d, %s, %s, %s, %d", GetParent()->GetCurrentGameTurn(), pkEraInfo->GetName(),
                      kPlayer.GetCivilizationDescription(), pkMomentInfo->GetName(),
                      History::Manager::Get().GetEraScore(
                          static_cast<MomentTypes>(pkMomentInfo->GetCollectionIndex()), kPlayer.GetID()));
    pLog->Message(sLogString.c_str());
}

// Linux XP2 RVA 0x2996140
void Eras::InitializeLogging() {
    ::String::Basic header("Turn,Era,Player,DarkAge,GoldenAge, Commemoration(s),TotalScore,Pride Moments,Tech Boosts,Civic Boosts,Conversions,Districts,Corps Kills,Army Kills,Unit Kills,Trade Routes,Discoveries,Sea Kills,Science Bldgs,Culture Bldgs,Air Bldgs,Industry Bldgs,Spy MIssions,Artifacts,Grt People");
    Context::Globals::GetLogging()->SetLogFileName(0x40c815e3u, L"DynamicEmpires.csv", 0, header.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(0x40c815e3u, true);
}

// Linux XP2 RVA 0x2995540
void Eras::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    Reset();
    SubscribeToSignals();
    InitializeLogging();
    if (const auto* config = Context::Globals::GetConfiguration())
        SetCurrentEra(Types::GetIndex(config->GetStartEra()));
}

// Linux XP2 RVA 0x2999ec0
void Eras::Reset() {
    m_eCurrentGameEra = EraTypes::NO_ERA;
    m_iCurrentEraStartTurn = -1;
    m_iNextEraCountdown = -1;
    m_bPlayerErasChanged = false;
    m_bStartingThresholdsCalculated = false;
    m_vCurrentGoldenAges.edit().clear();
    m_vCurrentGoldenAges.edit().resize(64, false);
    m_vCurrentDarkAges.edit().clear();
    m_vCurrentDarkAges.edit().resize(64, false);
    m_vSuperGoldenAgeCredits.edit().clear();
    m_vSuperGoldenAgeCredits.edit().resize(64, 0);
    m_vAlwaysAllowCommemorationQuestCounts.edit().clear();
    m_vAlwaysAllowCommemorationQuestCounts.edit().resize(64, 0);
    m_vExtraEraScorePerPrideMoment.edit().clear();
    m_vExtraEraScorePerPrideMoment.edit().resize(64, 0);
    m_vMinScoreForExtraEraScore.edit().clear();
    m_vMinScoreForExtraEraScore.edit().resize(64, 1);
    m_vCurrentScores.edit().clear();
    m_vCurrentScores.edit().resize(64, PlayerScores{});
    m_vPreviousScores.edit().clear();
    m_vPreviousScores.edit().resize(64, PlayerScores{});
    m_vPreviousPreviousScores.edit().clear();
    m_vPreviousPreviousScores.edit().resize(64, PlayerScores{});
    m_vCurrentChoices.edit().clear();
    m_vCurrentChoices.edit().resize(64, PlayerChoices{});
    m_vCurrentThresholds.edit().clear();
    m_vCurrentThresholds.edit().resize(64, PlayerThresholds{});
    m_vPreviousThresholds.edit().clear();
    m_vPreviousThresholds.edit().resize(64, PlayerThresholds{});
}

// Linux XP2 RVA 0x2996430
int Eras::GetCurrentEraMinimumEndTurn() const {
    if (GetCurrentEraStartTurn() >= 0) {
        const auto* era = Definitions::GetEraDefinitions().At(static_cast<unsigned>(GetCurrentEra()));
        if (era) {
            const auto* xp1 = Definitions::GetEra_XP1Definitions().Find(era->GetEraTypeHash());
            if (xp1 && xp1->GetGameEraMinimumTurns().IsValid()) {
                return GetCurrentEraStartTurn() + Rules::Economic::Get().AdjustForGameSpeed(xp1->GetGameEraMinimumTurns().Get());
            }
        }
    }
    return 0;
}

// Linux XP2 RVA 0x29964f0
int Eras::GetCurrentEraMaximumEndTurn() const {
    if (GetParent()) {
        if (GetCurrentEraStartTurn() >= 0) {
            GetParent()->GetCurrentGameTurn();
            GetCurrentEraStartTurn();
            const auto* era = Definitions::GetEraDefinitions().At(static_cast<unsigned>(GetCurrentEra()));
            if (era) {
                const auto* xp1 = Definitions::GetEra_XP1Definitions().Find(era->GetEraTypeHash());
                if (xp1 && xp1->GetGameEraMaximumTurns().IsValid()) {
                    const int duration = Rules::Economic::Get().AdjustForGameSpeed(xp1->GetGameEraMaximumTurns().Get());
                    return GetCurrentEraStartTurn() + duration;
                }
            }
        }
        return GetParent()->GetGameEndTurn();
    }
    return 0x7fffffff;
}

// Linux XP2 RVA 0x2998b70
void Eras::SendQuestRecordedNotification(PlayerTypes player, Localization::String era, EraScoreTypes score) {
    auto message = Localization::Lookup("LOC_NOTIFICATION_QUEST_RECORDED_MESSAGE");
    auto summary = Localization::Lookup("LOC_NOTIFICATION_QUEST_RECORDED_SUMMARY");
    summary << era;
    Reporting::Notification::Send(player, 0xb620cc6au, message, summary,
        Reporting::Value(0xf06a2af2u, static_cast<int>(player)), Reporting::Value(0x876d1a64u, static_cast<int>(score)));
}

// Linux XP2 RVA 0x2996cd0
void Eras::DoTurn() {
    if (!Context::Globals::GetContext()->GetCapabilities()->HasCapability(0xf10572beu)) return;
    if (GetCurrentEra() == EraTypes::NO_ERA || !m_bStartingThresholdsCalculated.get()) {
        auto first = GetCurrentEra();
        if (first == EraTypes::NO_ERA) {
            const auto* config = Context::Globals::GetConfiguration();
            first = config ? Types::GetIndex(config->GetStartEra()) : Rules::Era::Get().GetFirstEra();
        }
        if (!m_bStartingThresholdsCalculated.get()) {
            for (auto player : Context::Globals::GetPlayerManager().GetAliveMajorIDs())
                RecalculateThresholdShifts(player, first);
        }
        m_bStartingThresholdsCalculated = true;
        if (GetCurrentEra() == EraTypes::NO_ERA) SetCurrentEra(first);
    }
    if (GetCurrentEra() == Rules::Era::Get().GetLastEra()) return;
    if (m_iNextEraCountdown == -1 && IsReadyForTransition()) {
        m_iNextEraCountdown = Context::Globals::GetParameters()->NEXT_ERA_TURN_COUNTDOWN();
        for (auto player : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
            if (player != PlayerTypes::NO_PLAYER)
                Reporting::Event::Send(0xa47d34e3u, static_cast<int>(player), m_iNextEraCountdown.get());
        }
    }
    if (m_iNextEraCountdown.get() < 0) return;
    --m_iNextEraCountdown;
    if (m_iNextEraCountdown.get() >= 0) return;
    m_iNextEraCountdown = -1;
    const auto previous = GetCurrentEra();
    const auto next = Rules::Era::Get().GetNextEra(GetCurrentEra());
    if (previous == next) return;
    auto& previousScores = m_vPreviousScores;
    CopyAssignment(m_vPreviousPreviousScores, previousScores.get());
    CopyAssignment(previousScores, m_vCurrentScores.get());
    CopyAssignment(m_vPreviousThresholds, m_vCurrentThresholds.get());
    History::MomentList moments;
    History::Manager::Get().FindGlobalTopMoments(GetCurrentEra(), 6, moments);
    LogTopGlobalMoments(GetCurrentEra(), moments);
    for (auto player : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
        const int index = static_cast<int>(player);
        if (index < 0 || index >= static_cast<int>(m_vCurrentChoices.get().size())) continue;
        UncommemorateAll(player);
        PlayerChoices choices;
        for (const auto* entry : Definitions::GetCommemorationTypeDefinitions()) {
            const auto type = static_cast<CommemorationTypes>(entry->GetCollectionIndex());
            if (entry->GetMinimumGameEraReference()) {
                const auto minEra = static_cast<EraTypes>(entry->GetMinimumGameEraReference()->GetCollectionIndex());
                if (minEra != next && Rules::Era::Get().GetMaxEra(minEra, next) == minEra) continue;
            }
            if (entry->GetMaximumGameEraReference()) {
                const auto maxEra = static_cast<EraTypes>(entry->GetMaximumGameEraReference()->GetCollectionIndex());
                if (maxEra != next && Rules::Era::Get().GetMaxEra(maxEra, next) == next) continue;
            }
            choices.vCommemorateOptions.push_back(type);
        }
        const auto& options = choices.vCommemorateOptions;
        choices.iNumAllowedCommemorations =
            static_cast<int>(options.size()) < Context::Globals::GetParameters()->COMMEMORATE_BASE_CHOICES_ALLOWED()
                ? static_cast<int>(options.size()) : Context::Globals::GetParameters()->COMMEMORATE_BASE_CHOICES_ALLOWED();
        m_vCurrentChoices.edit()[index] = choices;
        const Player::Instance& kPlayer = Context::Globals::GetPlayer(player);
        if (kPlayer.IsHuman()) {
            Reporting::Notification::Send(player, 0x403ba153u);
            Reporting::Notification::Send(player, 0x23ec7effu);
        }
    }
    if (Context::Globals::GetContext()->GetCapabilities()->HasCapability(0xfbe05539u)) {
        DoGoldenAgesAndDarkAges(previous, next);
        Initializer::InitializePlayerRandomAgendasForEra(next);
    }
    SetCurrentEra(next);
}

// Linux XP2 RVA 0x2997910
void Eras::LogTopGlobalMoments(EraTypes eEra, const History::MomentList& vMoments) {
    Interfaces::ILogFile1* pLog = Context::Globals::GetLogging()->GetLogFile(0x40c815e3u);
    if (!pLog || !pLog->IsEnabled() || Context::Globals::GetLogging()->GetTypeLevel(0xb10225beu) != 0)
        return;
    const auto* const pkEraInfo = Definitions::GetEraDefinitions().At(static_cast<uint>(eEra));
    if (!pkEraInfo) return;

    ::String::Basic sLogString("");
    for (const History::Moment& kMoment : vMoments) {
        const Player::Instance& kPlayer = Context::Globals::GetPlayer(kMoment.GetActingPlayerID());
        const auto* const pkMomentInfo = Definitions::GetMomentDefinitions().Find(static_cast<uint>(kMoment.GetType()));
        if (!pkMomentInfo) continue;
        sLogString.Format("%d, %s, %s, %s, %d", kMoment.GetTurn(), pkEraInfo->GetName(),
                          kPlayer.GetCivilizationDescription(), pkMomentInfo->GetName(),
                          History::Manager::Get().GetEraScore(
                              static_cast<MomentTypes>(pkMomentInfo->GetCollectionIndex()), kPlayer.GetID()));
        pLog->Message(sLogString.c_str());
    }
}

 // Linux XP2 RVA 0x29972b0
 void Eras::RecalculateThresholdShifts(GameCore::PlayerTypes ePlayer, GameCore::EraTypes eCurrentEra) {
     const GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(ePlayer);
     const int iPlayer = static_cast<int>(ePlayer);
     if (iPlayer < 0 || iPlayer >= static_cast<int>(m_vCurrentThresholds.get().size())) return;
     if (m_vCurrentThresholds.get()[iPlayer].vThresholdShifts.size() != 11) return;

     int iNonCapitalCitiesCount;
     if (static_cast<int>(kPlayer.GetCities().GetCount()) <= 0)
         iNonCapitalCitiesCount = 0;
     else
         iNonCapitalCitiesCount = kPlayer.GetCities().GetCount() - 1;
     m_vCurrentThresholds.edit()[iPlayer].vThresholdShifts[0] = iNonCapitalCitiesCount *
         Context::Globals::GetParameters()->THRESHOLD_SHIFT_PER_CITY();

     m_vCurrentThresholds.edit()[iPlayer].vThresholdShifts[1] = 0;
     for (const auto& kCity : kPlayer.GetCities()) {
         int iNetAmenities = kCity.GetGrowth().GetAmenities() -
             Rules::Economic::Get().GetAmenitiesNeeded(kCity.GetPopulation());
         if (iNetAmenities < 0)
             m_vCurrentThresholds.edit()[iPlayer].vThresholdShifts[1] -=
                 Context::Globals::GetParameters()->THRESHOLD_SHIFT_PER_MISSING_AMENITY() * iNetAmenities;
     }

     m_vCurrentThresholds.edit()[iPlayer].vThresholdShifts[2] =
         GetThresholdShiftFromGovernment(kPlayer.GetCulture().GetCurrentGovernment());

     m_vCurrentThresholds.edit()[iPlayer].vThresholdShifts[3] = 0;
     m_vCurrentThresholds.edit()[iPlayer].vThresholdShifts[5] = 0;
     for (const auto* pkTechInfo : Definitions::GetTechnologyDefinitions()) {
         if (!pkTechInfo) continue;
         const GameCore::Definition::Era* const pkTechEraInfo = pkTechInfo->GetEraReference();
         if (!pkTechEraInfo) continue;
         const GameCore::EraTypes eTechEra =
             static_cast<GameCore::EraTypes>(pkTechEraInfo->GetCollectionIndex());
         const GameCore::TechTypes eTech =
             static_cast<GameCore::TechTypes>(pkTechInfo->GetCollectionIndex());
         if (kPlayer.GetTechs().HasTech(eTech)) continue;
         if (eTechEra == eCurrentEra) {
             m_vCurrentThresholds.edit()[iPlayer].vThresholdShifts[3] +=
                 Context::Globals::GetParameters()->THRESHOLD_SHIFT_PER_INCOMPLETE_ERA_TECH();
         } else if (Rules::Era::Get().GetMaxEra(eCurrentEra, eTechEra) == eCurrentEra) {
             m_vCurrentThresholds.edit()[iPlayer].vThresholdShifts[5] +=
                 Context::Globals::GetParameters()->THRESHOLD_SHIFT_PER_INCOMPLETE_OLD_TECH();
         }
     }

     m_vCurrentThresholds.edit()[iPlayer].vThresholdShifts[4] = 0;
     m_vCurrentThresholds.edit()[iPlayer].vThresholdShifts[6] = 0;
     for (const auto* pkCivicInfo : Definitions::GetCivicDefinitions()) {
         if (!pkCivicInfo) continue;
         const GameCore::Definition::Era* const pkCivicEraInfo = pkCivicInfo->GetEraReference();
         if (!pkCivicEraInfo) continue;
         const GameCore::EraTypes eCivicEra =
             static_cast<GameCore::EraTypes>(pkCivicEraInfo->GetCollectionIndex());
         const GameCore::CivicTypes eCivic =
             static_cast<GameCore::CivicTypes>(pkCivicInfo->GetCollectionIndex());
         if (kPlayer.GetCulture().HasCivic(eCivic)) continue;
         if (eCivicEra == eCurrentEra) {
             m_vCurrentThresholds.edit()[iPlayer].vThresholdShifts[4] +=
                 Context::Globals::GetParameters()->THRESHOLD_SHIFT_PER_INCOMPLETE_ERA_CIVIC();
         } else if (Rules::Era::Get().GetMaxEra(eCurrentEra, eCivicEra) == eCurrentEra) {
             m_vCurrentThresholds.edit()[iPlayer].vThresholdShifts[6] +=
                 Context::Globals::GetParameters()->THRESHOLD_SHIFT_PER_INCOMPLETE_OLD_CIVIC();
         }
     }

     m_vCurrentThresholds.edit()[iPlayer].vThresholdShifts[10] = 0;
     const GameCore::Definition::Era* const pkCurrentEraInfo =
         Definitions::GetEraDefinitions().Find(static_cast<uint>(eCurrentEra));
     if (pkCurrentEraInfo) {
         const GameCore::Definition::Era_XP2* const pkCurrentEraXP2Info =
             Definitions::GetEra_XP2Definitions().Find(pkCurrentEraInfo->GetEraTypeHash());
         if (pkCurrentEraXP2Info) {
             if (pkCurrentEraXP2Info->GetEraScoreThresholdShift().IsValid())
                 m_vCurrentThresholds.edit()[iPlayer].vThresholdShifts[10] +=
                     pkCurrentEraXP2Info->GetEraScoreThresholdShift().Get();
         }
     }
     Reporting::Event::Send(0x788b7534u, iPlayer);
 }

 // Linux XP2 RVA 0x2997890
 bool Eras::IsReadyForTransition() {
     const GameCore::Game::Instance* const pkGame = GetParent();
     if (!pkGame) return false;
     const int iGameTurn = pkGame->GetCurrentGameTurn();
     const int iMinimumEndTurn = GetCurrentEraMinimumEndTurn() -
         Context::Globals::GetParameters()->NEXT_ERA_TURN_COUNTDOWN();
     if (iGameTurn < iMinimumEndTurn) return false;
     const int iMaximumEndTurn = GetCurrentEraMaximumEndTurn() -
         Context::Globals::GetParameters()->NEXT_ERA_TURN_COUNTDOWN();
     if (iGameTurn >= iMaximumEndTurn) return true;
     return GetCurrentEraNumPlayersMoreAdvanced() >= GetCurrentEraNumPlayersAsOrLessAdvanced();
 }

 // Linux XP2 RVA 0x299a3a0
 void Eras::HandleDarkAgeCityLoss(GameCore::PlayerTypes ePlayer) {
     if (!Context::Globals::IsPlayerAlive(ePlayer)) return;
     GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(ePlayer);
     if (!kPlayer.IsMajor()) return;
     const GameCore::Definition::Difficulty* pDifficultyDef =
         Definitions::GetDifficultyDefinitions().At(static_cast<uint>(kPlayer.GetHandicap()));
     if (!pDifficultyDef) return;
     const uint uiProperty = static_cast<uint>(kPlayer.IsHuman()
         ? GameCore::Definition::Properties::Types::DARK_AGE_CITIES_LOST_PLAYER
         : GameCore::Definition::Properties::Types::DARK_AGE_CITIES_LOST_AI);
     const int numCities = pDifficultyDef->GetProperty(uiProperty);
     const GameCore::Player::Manager& kPlayerManager = GameCore::Player::Manager::GetInstance();
     GameCore::PlayerTypes eFreeCitiesPlayer = GameCore::PlayerTypes::NO_PLAYER;
     for (auto freeCityPlayer : kPlayerManager.GetAliveFreeCityIDs()) {
         eFreeCitiesPlayer = freeCityPlayer;
         break;
     }
     if (!numCities || eFreeCitiesPlayer == GameCore::PlayerTypes::NO_PLAYER) return;

     ::Types::Vector<GameCore::Player::CityID, ::Types::LinearAlloc::Default<1, 0>> kCities;
     for (GameCore::City::Instance& kCity : kPlayer.EditCities()) {
         if (!kCity.IsCapital()) kCities.push_back(kCity.GetComponentID());
     }
     // Linux XP2 RVA 0x299b4e0
    eastl::sort(kCities.begin(), kCities.end(), [](
         GameCore::Player::CityID kFirstID, GameCore::Player::CityID kSecondID) {
         const GameCore::City::Instance* const pkFirstCity = GameCore::City::CManager::GetCity(kFirstID);
         const GameCore::City::Instance* const pkSecondCity = GameCore::City::CManager::GetCity(kSecondID);
         if (!pkFirstCity || !pkSecondCity) return false;
         (void)pkFirstCity->GetCulturalIdentity();
         const GameCore::FixedPoint xFirstLoyalty =
             GameCore::City::CulturalIdentity::GetLoyaltyPerTurnFromIdentityPressureRatio(
                 pkFirstCity->GetOwner(), pkFirstCity->GetLocation(), pkFirstCity->GetLiberator(), nullptr, false, true);
         (void)pkSecondCity->GetCulturalIdentity();
         const GameCore::FixedPoint xSecondLoyalty =
             GameCore::City::CulturalIdentity::GetLoyaltyPerTurnFromIdentityPressureRatio(
                 pkSecondCity->GetOwner(), pkSecondCity->GetLocation(), pkSecondCity->GetLiberator(), nullptr, false, true);
         return xFirstLoyalty < xSecondLoyalty;
     });

     uint iCityToFlip = static_cast<int>(std::round(
         static_cast<float>(kCities.size() * numCities) / 100.0f));
     if (iCityToFlip == 0 && kCities.size() != 0) iCityToFlip = 1;
     for (std::uint64_t iCity = 0; iCity < static_cast<std::uint64_t>(iCityToFlip) && iCity < kCities.size(); ++iCity) {
         GameCore::City::Instance* pFlippingCity = GameCore::City::CManager::EditCity(kCities[iCity]);
         if (!pFlippingCity) continue;
         GameCore::Game::Instance* pkGame = Context::Globals::EditGame();
         if (!pkGame) break;
         pkGame->GetSignals().OnCityLostToDarkAge.Dispatch(pFlippingCity);
         kPlayer.EditTurnManager().TransferCityByCulturalIdentity(pFlippingCity, eFreeCitiesPlayer);
     }
 }

 // Linux XP2 RVA 0x2997bf0
 void Eras::DoGoldenAgesAndDarkAges(GameCore::EraTypes eOldEra, GameCore::EraTypes eNewEra) {
     const GameCore::Definition::Era* const pkOldEra = Definitions::GetEraDefinitions().At(static_cast<uint>(eOldEra));
     const GameCore::Definition::Era* const pkNewEra = Definitions::GetEraDefinitions().At(static_cast<uint>(eNewEra));
     if (!pkOldEra || !pkNewEra) return;

     eastl::vector<bool, eastl::allocator> vPreviousGoldenAges;
     eastl::vector<bool, eastl::allocator> vPreviousDarkAges;
     vPreviousGoldenAges.resize(64, false);
     vPreviousDarkAges.resize(64, false);
     for (GameCore::PlayerTypes ePlayer : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
         const int iPlayer = static_cast<int>(ePlayer);
         vPreviousGoldenAges[iPlayer] = HasGoldenAge(ePlayer);
         vPreviousDarkAges[iPlayer] = HasDarkAge(ePlayer);
         SetDarkAge(ePlayer, false);
         SetGoldenAge(ePlayer, false);
         const int iScore = GetPlayerCurrentScore(ePlayer);
         if (iScore >= GetPlayerGoldenAgeThreshold(ePlayer)) {
             SetGoldenAge(ePlayer, true);
             Reporting::Event::Send(0x2c333ac8u, iPlayer);
             if (vPreviousDarkAges[iPlayer]) {
                 if (iPlayer < 0 || iPlayer >= static_cast<int>(m_vCurrentChoices.get().size())) continue;
                 m_vCurrentChoices.edit()[iPlayer].iNumAllowedCommemorations =
                     static_cast<int>(m_vCurrentChoices.get()[iPlayer].vCommemorateOptions.size()) <
                             Context::Globals::GetParameters()->COMMEMORATE_OPTIONS_MAX()
                         ? static_cast<int>(m_vCurrentChoices.get()[iPlayer].vCommemorateOptions.size())
                         : Context::Globals::GetParameters()->COMMEMORATE_OPTIONS_MAX();
             }
             GameCore::Player::Instance& kPlayer = Context::Globals::EditPlayer(ePlayer);
             kPlayer.EditDynamicProperties().SetVariant(0xdee04aeeu,
                 iScore - GetPlayerGoldenAgeThreshold(ePlayer));
         } else if (iScore < GetPlayerDarkAgeThreshold(ePlayer)) {
             SetDarkAge(ePlayer, true);
             Reporting::Event::Send(0xa7e78c7au, iPlayer);
             Reporting::Event::Send(0x2c333ac8u, iPlayer);
             HandleDarkAgeCityLoss(ePlayer);
         }
         if (iPlayer < 0 || iPlayer >= static_cast<int>(m_vCurrentThresholds.get().size())) continue;
         if (m_vCurrentThresholds.get()[iPlayer].vThresholdShifts.size() != 11) continue;
         m_vCurrentThresholds.edit()[iPlayer].vThresholdShifts[9] = 0;
         m_vCurrentThresholds.edit()[iPlayer].SetBaseline(iScore);
         RecalculateThresholdShifts(ePlayer, eNewEra);
         if (HasGoldenAge(ePlayer)) {
             int iThresholdShift =
                Context::Globals::GetParameters()->THRESHOLD_SHIFT_PER_PAST_GOLDEN_AGE();
            m_vCurrentThresholds.edit()[iPlayer].vThresholdShifts[7] += iThresholdShift;
         } else if (HasDarkAge(ePlayer)) {
             int iThresholdShift =
                Context::Globals::GetParameters()->THRESHOLD_SHIFT_PER_PAST_DARK_AGE();
            m_vCurrentThresholds.edit()[iPlayer].vThresholdShifts[8] += iThresholdShift;
         }
         Reporting::Event::Send(0x2c333ac8u, iPlayer);
     }
     LogGoldenAgesAndDarkAges(eNewEra, vPreviousGoldenAges, vPreviousDarkAges);
 }

 // Linux XP2 RVA 0x2995590
 void Eras::SubscribeToSignals() {
     if (!GetParent()) return;
     GameCore::Game::Signals& kSignals = EditParent()->GetSignals();

     m_kOnTechnologyBoostTriggeredHandle = kSignals.OnTechnologyBoostTriggered.Subscribe(
         // Linux XP2 RVA 0x299b970
         [this](const GameCore::Player::Instance* pkPlayer, GameCore::TechTypes) {
             if (!pkPlayer || pkPlayer->GetID() == GameCore::PlayerTypes::NO_PLAYER ||
                 static_cast<int>(pkPlayer->GetID()) >= static_cast<int>(m_vCurrentScores.get().size())) return;
             const int iAmount = m_vCurrentScores.get()[static_cast<uint>(pkPlayer->GetID())].iEraScorePerTechBoost;
             if (iAmount) ChangeEraScore(pkPlayer->GetID(), iAmount, EraScoreTypes::TECH_BOOST);
         });
     m_kOnCivicBoostTriggeredHandle = kSignals.OnCivicBoostTriggered.Subscribe(
         // Linux XP2 RVA 0x299bad0
         [this](const GameCore::Player::Instance* pkPlayer, GameCore::CivicTypes) {
             if (!pkPlayer || pkPlayer->GetID() == GameCore::PlayerTypes::NO_PLAYER ||
                 static_cast<int>(pkPlayer->GetID()) >= static_cast<int>(m_vCurrentScores.get().size())) return;
             const int iAmount = m_vCurrentScores.get()[static_cast<uint>(pkPlayer->GetID())].iEraScorePerCivicBoost;
             if (iAmount) ChangeEraScore(pkPlayer->GetID(), iAmount, EraScoreTypes::CIVIC_BOOST);
         });
     m_kOnTechnologyResearchedHandle = kSignals.OnTechnologyResearched.Subscribe(
         // Linux XP2 RVA 0x299bc30
         [this](const GameCore::Player::Instance* pkPlayer, GameCore::TechTypes) {
             if (!pkPlayer || pkPlayer->GetID() == GameCore::PlayerTypes::NO_PLAYER ||
                 static_cast<int>(pkPlayer->GetID()) >= static_cast<int>(m_vCurrentScores.get().size())) return;
             const int iAmount = m_vCurrentScores.get()[static_cast<uint>(pkPlayer->GetID())].iEraScorePerCurrentTech;
             if (iAmount) ChangeEraScore(pkPlayer->GetID(), iAmount, EraScoreTypes::CURRENT_TECH);
         });
     m_kOnCivicCulturevatedHandle = kSignals.OnCivicCulturevated.Subscribe(
         // Linux XP2 RVA 0x299bd90
         [this](const GameCore::Player::Instance* pkPlayer, GameCore::CivicTypes) {
             if (!pkPlayer || pkPlayer->GetID() == GameCore::PlayerTypes::NO_PLAYER ||
                 static_cast<int>(pkPlayer->GetID()) >= static_cast<int>(m_vCurrentScores.get().size())) return;
             const int iAmount = m_vCurrentScores.get()[static_cast<uint>(pkPlayer->GetID())].iEraScorePerCurrentCivic;
             if (iAmount) ChangeEraScore(pkPlayer->GetID(), iAmount, EraScoreTypes::CURRENT_CIVIC);
         });
     m_kOnCityChangesReligionHandle = kSignals.OnCityChangesReligion.Subscribe(
         // Linux XP2 RVA 0x299bef0
         [this](const GameCore::City::Instance* pkCity, GameCore::ReligionTypes, GameCore::ReligionTypes eReligion) {
             const GameCore::Game::ReligionData* const pkReligion = GameCore::Game::Religion::Get().GetReligion(eReligion);
             if (!pkReligion) return;
             const GameCore::PlayerTypes eFounder = pkReligion->m_eFounder;
             if (pkCity->GetReligion().HasBeenInitiated(eReligion)) return;
             if (eFounder == GameCore::PlayerTypes::NO_PLAYER) return;
             const int iPlayer = static_cast<int>(eFounder);
             if (iPlayer >= static_cast<int>(m_vCurrentScores.get().size())) return;
             const int iAmount = m_vCurrentScores.get()[iPlayer].iEraScorePerCityReligionConversion;
             if (iAmount) ChangeEraScore(eFounder, iAmount, EraScoreTypes::CITY_RELIGION_CONVERSIONS);
         });
     m_kOnDistrictConstructedHandle = kSignals.OnDistrictConstructed.Subscribe(
         // Linux XP2 RVA 0x299c050
         [this](const GameCore::District::Instance* pkDistrict, bool bBuilt) {
             if (!pkDistrict || !bBuilt || pkDistrict->IsPillaged()) return;
             const GameCore::PlayerTypes ePlayer = pkDistrict->GetOwner();
             const int iPlayer = static_cast<int>(ePlayer);
             if (iPlayer == -1 || iPlayer >= static_cast<int>(m_vCurrentScores.get().size())) return;
             const GameCore::Definition::District* const pkDefinition = pkDistrict->GetDefinition();
             if (pkDefinition->IsCityCenter() || pkDefinition->IsInternalOnly() ||
                 !pkDistrict->IsSpecialty()) return;
             const int iAmount = m_vCurrentScores.get()[iPlayer].iEraScorePerDistrictConstructed;
             if (iAmount) ChangeEraScore(ePlayer, iAmount, EraScoreTypes::DISTRICT_CONSTRUCTIONS);
         });
     m_kOnCombatOccurredHandle = kSignals.OnCombatOccurred.Subscribe(
         // Linux XP2 RVA 0x299c1d0
         [this](const GameCore::Combat::Results& kResults) {
             GameCore::Unit::Instance* const pkAttacker = kResults.GetUnit(GameCore::Combat::MEMBER_ATTACKER);
             GameCore::Unit::Instance* const pkDefender = kResults.GetUnit(GameCore::Combat::MEMBER_DEFENDER);
             if (pkAttacker && pkAttacker->IsDead() && !pkAttacker->IsBarbarian()) {
                 GameCore::PlayerTypes ePlayer = GameCore::PlayerTypes::NO_PLAYER;
                 if (pkDefender) ePlayer = pkDefender->GetOwner();
                 else if (GameCore::District::Instance* pkDistrict = kResults.GetDistrict(GameCore::Combat::MEMBER_DEFENDER))
                     ePlayer = pkDistrict->GetOwner();
                 const int iPlayer = static_cast<int>(ePlayer);
                 if (iPlayer != -1 && iPlayer < static_cast<int>(m_vCurrentScores.get().size())) {
                     const int iScore1 = m_vCurrentScores.get()[iPlayer].iEraScorePerCorpsKilled;
                     if (iScore1 &&
                         pkAttacker->GetMilitaryFormation() == GameCore::MilitaryFormationTypes::CORPS_MILITARY_FORMATION)
                         ChangeEraScore(ePlayer, iScore1, EraScoreTypes::CORPS_KILLED);
                     const int iScore2 = m_vCurrentScores.get()[iPlayer].iEraScorePerArmyKilled;
                     if (iScore2 &&
                         pkAttacker->GetMilitaryFormation() == GameCore::MilitaryFormationTypes::ARMY_MILITARY_FORMATION)
                         ChangeEraScore(ePlayer, iScore2, EraScoreTypes::ARMY_KILLED);
                     const int iScore3 = m_vCurrentScores.get()[iPlayer].iEraScorePerNonBarbarianUnitSeaKilled;
                     if (iScore3 &&
                         pkAttacker->GetDomain() == GameCore::DomainTypes::DOMAIN_SEA)
                         ChangeEraScore(ePlayer, iScore3,
                             EraScoreTypes::NON_BARBARIAN_UNIT_SEA_KILLS);
                     const int iScore4 = m_vCurrentScores.get()[iPlayer].iEraScorePerNonBarbarianUnitKilledByGDR;
                     if (iScore4) {
                         const uint gdrHash = Utilities::MakeHash("UNIT_GIANT_DEATH_ROBOT");
                         const GameCore::Definition::Unit* const pGDRInfo =
                             Definitions::GetUnitDefinitions().Find(gdrHash);
                         if (pGDRInfo) {
                             const auto& unitDefinitions = Definitions::GetUnitDefinitions();
                             const GameCore::Definition::Unit* const definition =
                                 unitDefinitions.Find(static_cast<uint>(pkAttacker->GetType()));
                             if (definition) {
                                 const uint typeHash = definition->GetTypeHash();
                                 if (typeHash == pGDRInfo->GetTypeHash())
                                     ChangeEraScore(ePlayer, iScore4,
                                         EraScoreTypes::NON_BARBARIAN_UNITS_KILLED_BY_GDR);
                             }
                         }
                     }
                 }
             }
             if (pkDefender && pkDefender->IsDead() && !pkDefender->IsBarbarian()) {
                 GameCore::PlayerTypes ePlayer = GameCore::PlayerTypes::NO_PLAYER;
                 if (pkAttacker) ePlayer = pkAttacker->GetOwner();
                 else if (GameCore::District::Instance* pkDistrict = kResults.GetDistrict(GameCore::Combat::MEMBER_ATTACKER))
                     ePlayer = pkDistrict->GetOwner();
                 const int iPlayer = static_cast<int>(ePlayer);
                 if (iPlayer != -1 && iPlayer < static_cast<int>(m_vCurrentScores.get().size())) {
                     const int iScore1 = m_vCurrentScores.get()[iPlayer].iEraScorePerCorpsKilled;
                     if (iScore1 &&
                         pkDefender->GetMilitaryFormation() == GameCore::MilitaryFormationTypes::CORPS_MILITARY_FORMATION)
                         ChangeEraScore(ePlayer, iScore1, EraScoreTypes::CORPS_KILLED);
                     const int iScore2 = m_vCurrentScores.get()[iPlayer].iEraScorePerArmyKilled;
                     if (iScore2 &&
                         pkDefender->GetMilitaryFormation() == GameCore::MilitaryFormationTypes::ARMY_MILITARY_FORMATION)
                         ChangeEraScore(ePlayer, iScore2, EraScoreTypes::ARMY_KILLED);
                     const int iScore3 = m_vCurrentScores.get()[iPlayer].iEraScorePerNonBarbarianUnitSeaKilled;
                     if (iScore3 &&
                         pkDefender->GetDomain() == GameCore::DomainTypes::DOMAIN_SEA)
                         ChangeEraScore(ePlayer, iScore3,
                             EraScoreTypes::NON_BARBARIAN_UNIT_SEA_KILLS);
                     const int iScore4 = m_vCurrentScores.get()[iPlayer].iEraScorePerNonBarbarianUnitKilledByGDR;
                     if (iScore4) {
                         const uint gdrHash = Utilities::MakeHash("UNIT_GIANT_DEATH_ROBOT");
                         const GameCore::Definition::Unit* const pGDRInfo =
                             Definitions::GetUnitDefinitions().Find(gdrHash);
                         if (pkAttacker && pGDRInfo) {
                             const auto& unitDefinitions = Definitions::GetUnitDefinitions();
                             const GameCore::Definition::Unit* const definition =
                                 unitDefinitions.Find(static_cast<uint>(pkAttacker->GetType()));
                             if (definition) {
                                 const uint typeHash = definition->GetTypeHash();
                                 if (typeHash == pGDRInfo->GetTypeHash())
                                     ChangeEraScore(ePlayer, iScore4,
                                         EraScoreTypes::NON_BARBARIAN_UNITS_KILLED_BY_GDR);
                             }
                         }
                     }
                 }
             }
         });
     m_kOnTradeRouteEndedHandle = kSignals.OnTradeRouteEnded.Subscribe(
         // Linux XP2 RVA 0x299c670
         [this](const GameCore::Player::Instance* pkPlayer, const GameCore::Player::Instance*,
             GameCore::Player::CityID, GameCore::Player::CityID, bool completed) {
             if (!pkPlayer || !completed) return;
             const GameCore::PlayerTypes ePlayer = pkPlayer->GetID();
             const int iPlayer = static_cast<int>(ePlayer);
             if (iPlayer == -1 || iPlayer >= static_cast<int>(m_vCurrentScores.get().size())) return;
             const int iAmount = m_vCurrentScores.get()[iPlayer].iEraScorePerTradeRouteCompleted;
             if (iAmount) ChangeEraScore(ePlayer, iAmount, EraScoreTypes::TRADE_ROUTE_COMPLETIONS);
         });
     m_kOnFindNewContinentHandle = kSignals.OnFindNewContinent.Subscribe(
         // Linux XP2 RVA 0x299c7a0
         [this](GameCore::PlayerTypes ePlayer, GameCore::ContinentTypes) {
             const int iPlayer = static_cast<int>(ePlayer);
             if (iPlayer == -1 || iPlayer >= static_cast<int>(m_vCurrentScores.get().size())) return;
             const int iAmount = m_vCurrentScores.get()[iPlayer].iEraScorePerContinentDiscovered;
             if (iAmount) ChangeEraScore(ePlayer, iAmount, EraScoreTypes::MAP_DISCOVERIES);
         });
     m_kOnFindWonderHandle = kSignals.OnFindWonder.Subscribe(
         // Linux XP2 RVA 0x299c8e0
         [this](GameCore::PlayerTypes ePlayer, GameCore::FeatureTypes, GameCore::PlotCoord) {
             const int iPlayer = static_cast<int>(ePlayer);
             if (iPlayer == -1 || iPlayer >= static_cast<int>(m_vCurrentScores.get().size())) return;
             const int iAmount = m_vCurrentScores.get()[iPlayer].iEraScorePerNaturalWonderDiscovered;
             if (iAmount) ChangeEraScore(ePlayer, iAmount, EraScoreTypes::MAP_DISCOVERIES);
         });
     m_kOnAchieveMomentHandle = kSignals.OnMomentRecorded.Subscribe(
         GameCore::Message::Slot(this, &Eras::LogPrideMoment));
     m_kOnBuildingConstructedHandle = kSignals.OnBuildingConstructed.Subscribe(
         // Linux XP2 RVA 0x299ca00
         [this](GameCore::City::Instance* pkCity, GameCore::BuildingTypes eBuilding, int, bool) {
             const GameCore::PlayerTypes ePlayer = pkCity->GetOwner();
             if (!pkCity || static_cast<int>(ePlayer) >= static_cast<int>(m_vCurrentScores.get().size())) return;
             const GameCore::Definition::Building* const pkBuildingInfo =
                 Definitions::GetBuildingDefinitions().Find(static_cast<uint>(eBuilding));
             if (pkBuildingInfo->IsIsWonder()) return;
             for (const auto* pkYieldChange : pkBuildingInfo->GetYieldChanges()) {
                 if (!pkYieldChange) continue;
                 const GameCore::Definition::Yield* const pkYieldInfo = pkYieldChange->GetYieldReference();
                 if (pkYieldInfo->GetCollectionIndex() !=
                     static_cast<uint>(GameCore::YIELD_SCIENCE)) continue;
                 const int iAmount = m_vCurrentScores.get()[static_cast<uint>(pkCity->GetOwner())]
                     .iEraScorePerScienceBuildingConstructed;
                 if (iAmount) ChangeEraScore(ePlayer, iAmount, EraScoreTypes::SCIENCE_BUILDING_CONSTRUCTIONS);
             }
             if (pkBuildingInfo->GetGreatWorkCollection().GetCount() > 0) {
                 const int iAmount = m_vCurrentScores.get()[static_cast<uint>(pkCity->GetOwner())]
                     .iEraScorePerCultureBuildingConstructed;
                 if (iAmount && !pkBuildingInfo->IsIsWonder())
                     ChangeEraScore(ePlayer, iAmount, EraScoreTypes::CULTURE_BUILDING_CONSTRUCTIONS);
             }
             const GameCore::Definition::District* const pkPrereqDistrict = pkBuildingInfo->GetPrereqDistrictReference();
             if (pkPrereqDistrict) {
                 const GameCore::DistrictTypes eDistrict =
                     static_cast<GameCore::DistrictTypes>(pkPrereqDistrict->GetCollectionIndex());
                 if (eDistrict != GameCore::DistrictTypes(-1)) {
                     const GameCore::Definition::District* const pkDistrictInfo =
                         Definitions::GetDistrictDefinitions().Find(static_cast<uint>(eDistrict));
                     if (GameCore::Definition::Utility::NameToDomainType(
                         static_cast<int>(pkDistrictInfo->GetMilitaryDomainHash())) == GameCore::DomainTypes::DOMAIN_AIR) {
                         const int iAmount = m_vCurrentScores.get()[static_cast<uint>(pkCity->GetOwner())]
                             .iEraScorePerAerodromeBuildingConstructed;
                         if (iAmount) ChangeEraScore(ePlayer, iAmount, EraScoreTypes::AERODROME_BUILDING_CONSTRUCTIONS);
                     }
                 }
             }
             int iEraMax = 0;
             if (pkBuildingInfo->GetPrereqCivicReference()) {
                 iEraMax = pkBuildingInfo->GetPrereqCivicReference()
                     ->GetEraReference()->GetChronologyIndex();
                 if (iEraMax < 0) iEraMax = 0;
             }
             if (pkBuildingInfo->GetPrereqTechReference()) {
                 const int iTechEraChronology = pkBuildingInfo->GetPrereqTechReference()
                     ->GetEraReference()->GetChronologyIndex();
                 if (iEraMax < iTechEraChronology) iEraMax = iTechEraChronology;
             }
             if (iEraMax >= 5) {
                 const int iAmount = m_vCurrentScores.get()[static_cast<uint>(pkCity->GetOwner())]
                     .iEraScorePerIndustrialBuildingConstructed;
                 if (iAmount) ChangeEraScore(ePlayer, iAmount, EraScoreTypes::INDUSTRIAL_BUILDING_CONSTRUCTIONS);
             }
         });

     // Linux XP2 RVA 0x299cd40
     const auto kSpyCallback = [this](GameCore::PlayerTypes ePlayer, GameCore::City::Instance* pkCity, bool) {
         if (!pkCity) return;
         const int iPlayer = static_cast<int>(ePlayer);
         if (iPlayer >= static_cast<int>(m_vCurrentScores.get().size())) return;
         const int iAmount = m_vCurrentScores.get()[iPlayer].iEraScorePerSpySuccessfulMission;
         if (iAmount) ChangeEraScore(ePlayer, iAmount, EraScoreTypes::SPY_SUCCESSFUL_MISSIONS);
     };
     m_kOnSpyDisruptRocketry = kSignals.OnSpyDisruptRocketry.Subscribe(kSpyCallback);
     m_kOnSpyGreatWorkHeist = kSignals.OnSpyGreatWorkHeist.Subscribe(kSpyCallback);
     m_kOnSpyRecruitPartisans = kSignals.OnSpyRecruitPartisans.Subscribe(kSpyCallback);
     m_kOnSpySabotageProduction = kSignals.OnSpySabotageProduction.Subscribe(kSpyCallback);
     m_kOnSpySiphonFunds = kSignals.OnSpySiphonFunds.Subscribe(kSpyCallback);
     m_kOnSpyStealTechBoost = kSignals.OnSpyStealTechBoost.Subscribe(kSpyCallback);
     m_kOnSpyFabricateScandal = kSignals.OnSpyFabricateScandal.Subscribe(kSpyCallback);
     m_kOnSpyNeutralizeGovernor = kSignals.OnSpyNeutralizeGovernor.Subscribe(kSpyCallback);
     m_kOnSpyFomentUnrest = kSignals.OnSpyFomentUnrest.Subscribe(kSpyCallback);
     m_kOnSpyBreachDam = kSignals.OnSpyBreachDam.Subscribe(kSpyCallback);
     m_kOnArtifactExtracted = kSignals.OnArtifactExtracted.Subscribe(
         // Linux XP2 RVA 0x299ce60
         [this](GameCore::Unit::Instance* pkUnit, GameCore::Map::Plot::Instance*, GameCore::GreatWorkTypes) {
             const GameCore::PlayerTypes ePlayer = pkUnit->GetOwner();
             const int iPlayer = static_cast<int>(ePlayer);
             if (iPlayer == -1 || iPlayer >= static_cast<int>(m_vCurrentScores.get().size())) return;
             const int iAmount = m_vCurrentScores.get()[iPlayer].iEraScorePerArtifactExtracted;
             if (iAmount) ChangeEraScore(ePlayer, iAmount, EraScoreTypes::ARTIFACT_EXTRACTIONS);
         });
     m_kOnGreatPersonCreated = kSignals.OnGreatPersonCreated.Subscribe(
         // Linux XP2 RVA 0x299cf90
         [this](GameCore::Unit::Instance* pkUnit, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes, int) {
             const GameCore::PlayerTypes ePlayer = pkUnit->GetOwner();
             const int iPlayer = static_cast<int>(ePlayer);
             if (iPlayer == -1 || iPlayer >= static_cast<int>(m_vCurrentScores.get().size())) return;
             const int iAmount = m_vCurrentScores.get()[iPlayer].iEraScorePerGreatPersonEarned;
             if (iAmount) ChangeEraScore(ePlayer, iAmount, EraScoreTypes::GREAT_PEOPLE_EARNED);
         });
     m_kOnTeamVictorious = kSignals.TeamVictorious.Subscribe(
         // Linux XP2 RVA 0x299d0c0
         [this](GameCore::TeamTypes, GameCore::VictoryTypes) {
             if (GetCurrentEra() != Rules::Era::Get().GetLastEra()) return;
             for (GameCore::PlayerTypes ePlayer : Context::Globals::GetPlayerManager().GetAliveMajorIDs()) {
                 const int iPlayer = static_cast<int>(ePlayer);
                 if (iPlayer < 0 || iPlayer >= static_cast<int>(m_vCurrentChoices.get().size())) continue;
                 UncommemorateAll(ePlayer);
                 SetGoldenAge(ePlayer, false);
                 SetDarkAge(ePlayer, false);
                 Reporting::Event::Send(0x2c333ac8u, iPlayer);
             }
         });
     m_kOnPromotionEarned = kSignals.OnUnitPromoted.Subscribe(
         // Linux XP2 RVA 0x299d270
         [this](const auto* pkUnit, int iLevel) {
             if (!pkUnit) return;
             const GameCore::PlayerTypes ePlayer = pkUnit->GetOwner();
             const int iPlayer = static_cast<int>(ePlayer);
             if (iLevel < 3 || iPlayer == -1 ||
                 iPlayer >= static_cast<int>(m_vCurrentScores.get().size())) return;
             if (!pkUnit->IsCombat()) return;
             const int iAmount = m_vCurrentScores.get()[iPlayer].iEraScorePerUnitPromotionEarned;
             if (iAmount) ChangeEraScore(ePlayer, iAmount, EraScoreTypes::UNIT_PROMOTIONS_EARNED);
         });
 }

 // Linux XP2 RVA 0x2998080
 void Eras::ChangeEraScore(GameCore::PlayerTypes ePlayer, int iAmount, EraScoreTypes eScoreType) {
     const int iPlayer = static_cast<int>(ePlayer);
     if (iPlayer == -1 || iPlayer >= static_cast<int>(m_vCurrentScores.get().size())) return;
     const int iScoreType = static_cast<int>(eScoreType);
     if (iScoreType >= static_cast<int>(m_vCurrentScores.get()[iPlayer].vEraScores.size())) return;
     m_vCurrentScores.edit()[iPlayer].vEraScores[iScoreType] += iAmount;
     Reporting::Event::Send(0x788b7534u, iPlayer, iAmount);

     if (Context::Globals::GetLogging()->GetTypeLevel(0xb10225beu) != 0 && iScoreType != 0) {
         GameCore::Interfaces::ILogFile1* pLog =
             Context::Globals::GetLogging()->GetLogFile(0x40c815e3u);
         if (pLog && pLog->IsEnabled()) {
             const GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(ePlayer);
             const GameCore::Definition::Era* const pkEraInfo =
                 Definitions::GetEraDefinitions().At(static_cast<uint>(GetCurrentEra()));
             if (pkEraInfo) {
                 static const char* const ScoreNames[] = {
                     "PRIDE_MOMENT", "TECH_BOOST", "CIVIC_BOOST", "CITY_RELIGION_CONVERSIONS",
                     "DISTRICT_CONSTRUCTIONS", "CORPS_KILLED", "ARMY_KILLED", "NON_BARBARIAN_UNIT_KILLS",
                     "TRADE_ROUTE_COMPLETIONS", "MAP_DISCOVERIES", "NON_BARBARIAN_UNIT_SEA_KILLS",
                     "SCIENCE_BUILDING_CONSTRUCTIONS", "CULTURE_BUILDING_CONSTRUCTIONS",
                     "AERODROME_BUILDING_CONSTRUCTIONS", "INDUSTRIAL_BUILDING_CONSTRUCTIONS",
                     "SPY_SUCCESSFUL_MISSIONS", "ARTIFACT_EXTRACTIONS", "GREAT_PEOPLE_EARNED",
                     "CURRENT_TECH", "CURRENT_CIVIC", "NON_BARBARIAN_UNITS_KILLED_BY_GDR",
                     "UNIT_PROMOTIONS_EARNED"
                 };
                 ::String::Basic sLogString("");
                 sLogString.Format("%d, %s, %s, %s, %d", GetParent()->GetCurrentGameTurn(),
                     pkEraInfo->GetName(), kPlayer.GetCivilizationDescription(), ScoreNames[iScoreType], iAmount);
                 pLog->Message(sLogString.c_str());
             }
         }
     }

     if (iAmount <= 0 || !Context::Globals::GetPlayer(ePlayer).IsHuman()) return;
     Localization::String szString("");
     switch (iScoreType) {
     case 1:
         szString = static_cast<const Localization::String&>(Localization::Lookup("LOC_TECH_BOOST_DEDICATION_NOTIFICATION"));
         SendQuestRecordedNotification(ePlayer, szString, eScoreType);
         break;
     case 2:
         szString = static_cast<const Localization::String&>(Localization::Lookup("LOC_CIVIC_BOOST_DEDICATION_NOTIFICATION"));
         SendQuestRecordedNotification(ePlayer, szString, eScoreType);
         break;
     case 3:
         szString = static_cast<const Localization::String&>(Localization::Lookup("LOC_RELIGIOUS_CONVERSION_DEDICATION_NOTIFICATION"));
         SendQuestRecordedNotification(ePlayer, szString, eScoreType);
         break;
     case 4:
         szString = static_cast<const Localization::String&>(Localization::Lookup("LOC_DISTRICT_COMPLETION_DEDICATION_NOTIFICATION"));
         SendQuestRecordedNotification(ePlayer, szString, eScoreType);
         break;
     case 8:
         szString = static_cast<const Localization::String&>(Localization::Lookup("LOC_TRADE_ROUTE_DEDICATION_NOTIFICATION"));
         SendQuestRecordedNotification(ePlayer, szString, eScoreType);
         break;
     case 9:
         szString = static_cast<const Localization::String&>(Localization::Lookup("LOC_MAP_DISCOVERY_DEDICATION_NOTIFICATION"));
         SendQuestRecordedNotification(ePlayer, szString, eScoreType);
         break;
     case 5:
         szString = static_cast<const Localization::String&>(Localization::Lookup("LOC_CORPS_KILL_DEDICATION_NOTIFICATION"));
         SendQuestRecordedNotification(ePlayer, szString, eScoreType);
         break;
     case 6:
         szString = static_cast<const Localization::String&>(Localization::Lookup("LOC_ARMY_KILL_DEDICATION_NOTIFICATION"));
         SendQuestRecordedNotification(ePlayer, szString, eScoreType);
         break;
     case 10:
         szString = static_cast<const Localization::String&>(Localization::Lookup("LOC_NAVAL_UNIT_KILL_DEDICATION_NOTIFICATION"));
         SendQuestRecordedNotification(ePlayer, szString, eScoreType);
         break;
     case 11:
         szString = static_cast<const Localization::String&>(Localization::Lookup("LOC_SCIENCE_BUILDING_DEDICATION_NOTIFICATION"));
         SendQuestRecordedNotification(ePlayer, szString, eScoreType);
         break;
     case 12:
         szString = static_cast<const Localization::String&>(Localization::Lookup("LOC_CULTURE_BUILDING_DEDICATION_NOTIFICATION"));
         SendQuestRecordedNotification(ePlayer, szString, eScoreType);
         break;
     case 13:
         szString = static_cast<const Localization::String&>(Localization::Lookup("LOC_AERODROME_BUILDING_DEDICATION_NOTIFICATION"));
         SendQuestRecordedNotification(ePlayer, szString, eScoreType);
         break;
     case 14:
         szString = static_cast<const Localization::String&>(Localization::Lookup("LOC_INDUSTRIAL_BUILDING_DEDICATION_NOTIFICATION"));
         SendQuestRecordedNotification(ePlayer, szString, eScoreType);
         break;
     case 15:
         szString = static_cast<const Localization::String&>(Localization::Lookup("LOC_SPY_MISSION_DEDICATION_NOTIFICATION"));
         SendQuestRecordedNotification(ePlayer, szString, eScoreType);
         break;
     case 16:
         szString = static_cast<const Localization::String&>(Localization::Lookup("LOC_ARTIFACT_EXTRACTION_DEDICATION_NOTIFICATION"));
         SendQuestRecordedNotification(ePlayer, szString, eScoreType);
         break;
     case 17:
         szString = static_cast<const Localization::String&>(Localization::Lookup("LOC_GREATPERSON_EARNED_NOTIFICATION"));
         SendQuestRecordedNotification(ePlayer, szString, eScoreType);
         break;
     case 20:
         szString = static_cast<const Localization::String&>(Localization::Lookup("LOC_GDR_KILL_OPPONENT_NOTIFICATION"));
         SendQuestRecordedNotification(ePlayer, szString, eScoreType);
         break;
     default:
         break;
     }
 }

} // namespace GameCore::Game

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Game {

int Eras::GetPlayerEraScorePerCurrentTech(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerCurrentTech;
}

int Eras::GetPlayerEraScorePerCurrentCivic(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerCurrentCivic;
}

} // namespace GameCore::Game

#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"

namespace GameCore::Game {

// Linux XP2 RVA 0x2994840
AutoVariableString Eras::PlayerThresholds::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("iGoldenAgeBaseThreshold = %i, iDarkAgeBaseThreshold = %i",
        iGoldenAgeBaseThreshold, iDarkAgeBaseThreshold);
    text += ", vThresholdShifts = ";
    AutoVariable::toStringVec(text, vThresholdShifts);
    return text;
}

// Linux XP2 RVA 0x29945c0
AutoVariableString Eras::PlayerChoices::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text = AutoVariableString("");
    text += "vCommemorateOptions = ";
    AutoVariable::toStringVec(text, vCommemorateOptions);
    text += ", vComplimentOptions = ";
    AutoVariable::toStringVec(text, vComplimentOptions);
    text += ", vActiveCommemorations = ";
    AutoVariable::toStringVec(text, vActiveCommemorations);
    text.append_sprintf(", iNumAllowedCommemorations = %d", iNumAllowedCommemorations);
    return text;
}

// Linux XP2 RVA 0x29943c0
AutoVariableString Eras::PlayerScores::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text = AutoVariableString("");
    text += "vEraScores = ";
    AutoVariable::toStringVec(text, vEraScores);
    text.append_sprintf(", iEraScorePerCityReligionConversion = %d, iEraScorePerTechBoost = %d, iEraScorePerCivicBoost = %d, iEraScorePerCurrentTech = %d, iEraScorePerCurrentCivic = %d, iEraScorePerDistrictConstructed = %d,  iEraScorePerNonBarbarianUnitKilled = %d, iEraScorePerCorpsKilled = %d, iEraScorePerArmyKilled = %d, iEraScorePerTradeRouteCompleted = %d, iEraScorePerContinentDiscovered = %d, iEraScorePerNaturalWonderDiscovered = %d, iEraScorePerNonBarbarianUnitSeaKilled = %d, iEraScorePerScienceBuildingConstructed = %d, iEraScorePerCultureBuildingConstructed = %d, iEraScorePerAerodromeBuildingConstructed = %d, iEraScorePerIndustrialBuildingConstructed = %d, iEraScorePerSpySuccessfulMission = %d iEraScorePerArtifactExtracted = %d iEraScorePerGreatPersonEarned = %d iEraScorePerNonBarbarianUnitKilledByGDR = %d",
        iEraScorePerCityReligionConversion, iEraScorePerTechBoost, iEraScorePerCivicBoost,
        iEraScorePerCurrentTech, iEraScorePerCurrentCivic, iEraScorePerDistrictConstructed,
        iEraScorePerNonBarbarianUnitKilled, iEraScorePerCorpsKilled, iEraScorePerArmyKilled,
        iEraScorePerTradeRouteCompleted, iEraScorePerContinentDiscovered,
        iEraScorePerNaturalWonderDiscovered, iEraScorePerNonBarbarianUnitSeaKilled,
        iEraScorePerScienceBuildingConstructed, iEraScorePerCultureBuildingConstructed,
        iEraScorePerAerodromeBuildingConstructed, iEraScorePerIndustrialBuildingConstructed,
        iEraScorePerSpySuccessfulMission, iEraScorePerArtifactExtracted,
        iEraScorePerGreatPersonEarned, iEraScorePerNonBarbarianUnitKilledByGDR);
    return text;
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x299adf0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Eras::PlayerScores & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x299ae40
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Eras::PlayerChoices & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x299ae90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Eras::PlayerThresholds & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Game {

// Linux XP2 RVA 0x2996830
void Eras::GetPlayerComplimentChoices(PlayerTypes player, eastl::vector<int>& choices) const {
    choices.clear();
    const int index = static_cast<int>(player);
    if (index == -1 || index >= static_cast<int>(m_vCurrentChoices.get().size())) return;
    choices = m_vCurrentChoices.get()[index].vComplimentOptions;
}

// Linux XP2 RVA 0x29968d0
int Eras::GetPlayerPreviousScore(GameCore::PlayerTypes ePlayer) const {
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer == -1 || iPlayer >= static_cast<int>(m_vPreviousScores.get().size())) return 0;
    return m_vPreviousScores.get()[iPlayer].GetTotalScore();
}

// Linux XP2 RVA 0x29969a0
void Eras::GetPlayerActiveCommemorations(GameCore::PlayerTypes ePlayer, ActiveCommemorations& vCommemorations) const {
    vCommemorations.clear();
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer == -1 || iPlayer >= static_cast<int>(m_vCurrentChoices.get().size())) return;
    vCommemorations = m_vCurrentChoices.get()[iPlayer].vActiveCommemorations;
}

// Linux XP2 RVA 0x2996ad0
int Eras::GetPlayerPreviousGoldenAgeThreshold(GameCore::PlayerTypes ePlayer) const {
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer != -1 && iPlayer < static_cast<int>(m_vPreviousThresholds.get().size()))
        return m_vPreviousThresholds.get()[iPlayer].GetGoldenAgeThreshold();
    return Context::Globals::GetParameters()->GOLDEN_AGE_SCORE_BASE_THRESHOLD();
}

// Linux XP2 RVA 0x2996b20
int Eras::GetPlayerPreviousDarkAgeThreshold(GameCore::PlayerTypes ePlayer) const {
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer != -1 && iPlayer < static_cast<int>(m_vPreviousThresholds.get().size()))
        return m_vPreviousThresholds.get()[iPlayer].GetDarkAgeThreshold();
    return Context::Globals::GetParameters()->DARK_AGE_SCORE_BASE_THRESHOLD();
}

// Linux XP2 RVA 0x2999780
int Eras::GetPlayerEraScorePerCorpsKilled(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerCorpsKilled;
}

// Linux XP2 RVA 0x29997c0
int Eras::GetPlayerEraScorePerArmyKilled(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerArmyKilled;
}

// Linux XP2 RVA 0x2999800
int Eras::GetPlayerEraScorePerNonBarbarianUnitSeaKilled(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerNonBarbarianUnitSeaKilled;
}

// Linux XP2 RVA 0x2999ac0
int Eras::GetPlayerEraScorePerNonBarbarianUnitKilledByGDR(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerNonBarbarianUnitKilledByGDR;
}

// Linux XP2 RVA 0x2999b00
int Eras::GetPlayerEraScorePerUnitPromotionEarned(GameCore::PlayerTypes ePlayer) const {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return 0;
    return m_vCurrentScores.get()[index].iEraScorePerUnitPromotionEarned;
}

// Linux XP2 RVA 0x2996600
const GameCore::Game::Instance * Eras::GetParent() const {
    return static_cast<Game::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x2996a30
int Eras::GetPlayerGoldenAgeThreshold(GameCore::PlayerTypes ePlayer) const {
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer != -1 && iPlayer < static_cast<int>(m_vCurrentThresholds.get().size()))
        return m_vCurrentThresholds.get()[iPlayer].GetGoldenAgeThreshold();
    return Context::Globals::GetParameters()->GOLDEN_AGE_SCORE_BASE_THRESHOLD();
}

// Linux XP2 RVA 0x2996a80
int Eras::GetPlayerDarkAgeThreshold(GameCore::PlayerTypes ePlayer) const {
    const int iPlayer = static_cast<int>(ePlayer);
    if (iPlayer != -1 && iPlayer < static_cast<int>(m_vCurrentThresholds.get().size()))
        return m_vCurrentThresholds.get()[iPlayer].GetDarkAgeThreshold();
    return Context::Globals::GetParameters()->DARK_AGE_SCORE_BASE_THRESHOLD();
}

// Linux XP2 RVA 0x2998db0
void Eras::ChangePlayerEraScorePerCurrentTech(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerCurrentTech += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}

// Linux XP2 RVA 0x2998e20
void Eras::ChangePlayerEraScorePerCurrentCivic(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerCurrentCivic += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}

// Linux XP2 RVA 0x2999590
void Eras::ChangePlayerEraScorePerUnitPromotionEarned(GameCore::PlayerTypes ePlayer, int iAmount) {
    const int index = static_cast<int>(ePlayer);
    if (index == -1 || index >= static_cast<int>(m_vCurrentScores.get().size())) return;
    m_vCurrentScores.edit()[index].iEraScorePerUnitPromotionEarned += iAmount;
    Reporting::Event::Send(0x788b7534u, index, iAmount);
}

// Linux XP2 RVA 0x299aa40
GameCore::Game::Instance * Eras::EditParent() {
    return static_cast<Game::Instance*>(m_pkParent);
}

} // namespace GameCore::Game
