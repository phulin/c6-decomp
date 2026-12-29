#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_TurnManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Reconstruction/inc/GameCore/AI/Control/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_GameTurnComplete.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Shared/Stopwatch.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Platform/Common/Platform_Time.h"
#include "Reconstruction/src/Serialization/ContainerStreams.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/src/Platform/Logging.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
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
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/GameCore/Interfaces/IEngineUtility1.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/LayeredPlotCoord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_TurnManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "CivTech/Libs/Platform/Common/Platform_Time.inl"

namespace GameCore::Player {

static ::Types::StaticArray<bool, 64> ms_abNeedsTurnActivateEvent;
static ::Types::StaticArray<bool, 64> ms_abNeedsFirstTurnActivate;
static ::Types::StaticArray<bool, 64> ms_abNeedsTurnActivate;
static ::Types::StaticArray<bool, 64> ms_abProcessedTurnAutomation;
static ::Types::StaticArray<bool, 64> ms_abIsTurnComplete;
static ::Types::StaticArray<bool, 64> ms_abIsGameTurnComplete;
static ::Types::StaticArray<uint, 64> ms_UpdatesThisPhase;
static ::Types::StaticArray<uint, 64> ms_UpdatesThisTurn;
static ::Types::StaticArray<uint, 64> ms_AIUpdatesThisTurn;
static uint ms_uiActiveCount;
static bool ms_humanFirstActivated;
static PlayerTypes ms_ePlayerProcessingAutomation;
static const int CurrentVersion = 2;

// Linux XP2 RVA 0x2b5a7b0
void Processor::Initialize(Game::Instance * pkGame) {
    ms_uiActiveCount = 0;
    ms_humanFirstActivated = false;
    ms_ePlayerProcessingAutomation = PlayerTypes::NO_PLAYER;
    for (uint i = 0; i < 64; ++i) {
        ms_abNeedsTurnActivateEvent[i] = true;
        ms_abNeedsFirstTurnActivate[i] = true;
        ms_abNeedsTurnActivate[i] = true;
        ms_abProcessedTurnAutomation[i] = false;
        ms_abIsTurnComplete[i] = false;
        ms_abIsGameTurnComplete[i] = false;
        ms_UpdatesThisPhase[i] = 0;
        ms_UpdatesThisTurn[i] = 0;
        ms_AIUpdatesThisTurn[i] = 0;
    }
}

// Linux XP2 RVA 0x2b5b7d0
void Processor::SetNeedsTurnActivate(Instance & kPlayer, bool bState) {
    ms_abNeedsTurnActivate[static_cast<std::int64_t>(kPlayer.GetID())] = bState;
}

// Linux XP2 RVA 0x2b5adc0
void Processor::SetTurnActive(Instance & kPlayer, bool bState) {
    if (kPlayer.IsTurnActive() == bState) return;

    ms_uiActiveCount += bState ? 1u : static_cast<uint>(-1);
    CopyAssignment(kPlayer.m_bIsTurnActive, bState);

    ms_abProcessedTurnAutomation[static_cast<std::int64_t>(kPlayer.GetID())] = false;

    std::uint64_t loggingEnabled = 1;
    std::uint64_t loggingOptions = 1;
    Platform::DateTime time;
    char message[0x117];
    Platform::GetLoggingOptions(loggingEnabled, loggingOptions);
    if (loggingEnabled) {
        Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());

        const uint eventLength = Platform::vscprintf_dargs(
            "Player %i set TurnActive %i, TurnActiveCount: %i\r\n",
            static_cast<int>(kPlayer.GetID()),
            static_cast<int>(kPlayer.m_bIsTurnActive.get()),
            static_cast<int>(ms_uiActiveCount));
        const uint timeLength = Platform::snprintf(
            message, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t", time.Year,
            time.Month, time.Day, time.Hour, time.Minute, time.Second);
        const uint combinedLength = eventLength + timeLength;
        if (combinedLength >= 0x118) {
            const uint allocationSize = combinedLength + 1;
            const std::uint64_t bufferSize = allocationSize;
            char* event = static_cast<char*>(Platform::Malloc(
                bufferSize, C6_SRC_CORE_COMMON("Player_Processor.cpp"),
                0x144, 3, 0));
            char* fullMessage = static_cast<char*>(Platform::Malloc(
                bufferSize, C6_SRC_CORE_COMMON("Player_Processor.cpp"),
                0x144, 3, 0));
            Platform::memset(event, 0, bufferSize);
            Platform::memset(fullMessage, 0, bufferSize);
            Platform::snprintf(event, combinedLength,
                               "Player %i set TurnActive %i, TurnActiveCount: %i\r\n",
                               static_cast<int>(kPlayer.GetID()),
                               static_cast<int>(kPlayer.m_bIsTurnActive.get()),
                               static_cast<int>(ms_uiActiveCount));
            Platform::strncat(fullMessage, message, combinedLength);
            Platform::strncat(fullMessage, event, combinedLength);
            Platform::LogEvent(L"net_message_debug.log", fullMessage, combinedLength);
            Platform::Free(event);
            Platform::Free(fullMessage);
        } else {
            char event[0x100];
            Platform::snprintf(event, sizeof(event),
                               "Player %i set TurnActive %i, TurnActiveCount: %i\r\n",
                               static_cast<int>(kPlayer.GetID()),
                               static_cast<int>(kPlayer.m_bIsTurnActive.get()),
                               static_cast<int>(ms_uiActiveCount));
            Platform::strncat(message, event, 0x117 - timeLength);
            Platform::LogEvent(L"net_message_debug.log", message, combinedLength);
        }
    } else {
        const int eventLength = Platform::snprintf(
            message, sizeof(message),
            "Player %i set TurnActive %i, TurnActiveCount: %i\r\n",
            static_cast<int>(kPlayer.GetID()),
            static_cast<int>(kPlayer.m_bIsTurnActive.get()),
            static_cast<int>(ms_uiActiveCount));
        Platform::LogEvent(L"net_message_debug.log", message,
                           static_cast<unsigned int>(eventLength));
    }

    if (bState) {
        ms_abIsTurnComplete[static_cast<std::int64_t>(kPlayer.GetID())] = false;
        ms_abNeedsTurnActivate[static_cast<std::int64_t>(kPlayer.GetID())] = false;
        ms_abNeedsTurnActivateEvent[static_cast<std::int64_t>(kPlayer.GetID())] = true;

        if (!ms_humanFirstActivated && kPlayer.IsHuman()) {
            ms_humanFirstActivated = true;
        }
        if (GameCore::Context::Globals::GetConfiguration()->IsHotseat() && kPlayer.IsHuman()) {
            GameCore::Context::Globals::GetGame()->GetPlayerManager().SetLocalPlayerTo(kPlayer.GetID());
        }
    }

    if (kPlayer.GetID() == GameCore::Context::Globals::GetLocalPlayer()) {
        GameCore::Reporting::Event::Send(bState ? 0x11c07b90u : 0x6e63a083u,
                                         static_cast<int>(kPlayer.GetID()));
    } else {
        GameCore::Reporting::Event::Send(bState ? 0xd7b3572bu : 0xf16721cfu,
                                         static_cast<int>(kPlayer.GetID()));
    }
}

// Linux XP2 RVA 0x2b5b7f0
void Processor::SetPlayerRevived(Instance & kPlayer) {
    SetTurnComplete(kPlayer, true, Events::TurnRequest::RequestSubTypes::NONE);
    ms_abProcessedTurnAutomation[static_cast<std::int64_t>(kPlayer.GetID())] = true;
    ms_abNeedsTurnActivate[static_cast<std::int64_t>(kPlayer.GetID())] = false;
}

// Linux XP2 RVA 0x2b5bb60
bool Processor::IsTurnComplete(const Instance & kPlayer) {
    return ms_abIsTurnComplete[static_cast<std::int64_t>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5bb80
bool Processor::IsGameTurnComplete(Instance & kPlayer) {
    return ms_abIsGameTurnComplete[static_cast<std::int64_t>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5bba0
bool Processor::SetGameTurnComplete(Instance & kPlayer, bool bState) {
    ms_abIsGameTurnComplete[static_cast<std::int64_t>(kPlayer.GetID())] = bState;
    return true;
}

// Linux XP2 RVA 0x2b5bbc0
bool Processor::PreviouslyActiveThisTurn(Instance & kPlayer) {
    return !ms_abNeedsTurnActivateEvent[static_cast<std::int64_t>(kPlayer.GetID())] && !kPlayer.IsTurnActive();
}

// Linux XP2 RVA 0x2b5bbf0
bool Processor::NeedsTurnActivate(const Instance & kPlayer) {
    if (kPlayer.IsAlive()) {
        if (!kPlayer.IsTurnActive()) {
            if (ms_abNeedsTurnActivate[static_cast<std::int64_t>(kPlayer.GetID())]) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b5bc30
bool Processor::NeedsTurnActivateUpdate(const Instance & kPlayer) {
    if (kPlayer.IsAlive()) {
        if (kPlayer.IsTurnActive()) {
            if (ms_abNeedsTurnActivateEvent[static_cast<std::int64_t>(kPlayer.GetID())]) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b5bc70
bool Processor::IsTurnActiveAndUpdated(const Instance & kPlayer) {
    if (kPlayer.IsAlive()) {
        if (kPlayer.IsTurnActive()) {
            if (!ms_abNeedsTurnActivateEvent[static_cast<std::int64_t>(kPlayer.GetID())]) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b5bcb0
bool Processor::NeedsSimultaneousActivate(const Instance & kPlayer) {
    if (NeedsTurnActivate(kPlayer)) {
        if (kPlayer.IsSimultaneousTurns()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b5bce0
bool Processor::NeedsSequentialActivate(const Instance & kPlayer) {
    if (NeedsTurnActivate(kPlayer)) {
        if (!kPlayer.IsSimultaneousTurns()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b5bd10
uint Processor::GetPhaseUpdateCount(const Instance & kPlayer) {
    return ms_UpdatesThisPhase[static_cast<std::int64_t>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5bd30
uint Processor::GetTurnUpdateCount(const Instance & kPlayer) {
    return ms_UpdatesThisTurn[static_cast<std::int64_t>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5bd50
uint Processor::GetAITurnUpdateCount(const Instance & kPlayer) {
    return ms_AIUpdatesThisTurn[static_cast<std::int64_t>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5be70
bool Processor::IsHumanFirstActivated() {
    return ms_humanFirstActivated;
}

// Linux XP2 RVA 0x2b5c230
bool Processor::HasProcessedAutomation(Instance & kPlayer) {
    return ms_abProcessedTurnAutomation[static_cast<std::int64_t>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5c3c0
PlayerTypes Processor::GetPlayerProcessingAutomation() {
    return ms_ePlayerProcessingAutomation;
}

// Linux XP2 RVA 0x2b5c610
uint Processor::GetActivePlayerCount() {
    return ms_uiActiveCount;
}

// Linux XP2 RVA 0x2b5c6a0
uint Processor::GetActiveHumanPlayerCount() {
    uint count = 0;
    for (const auto* player : Manager::GetInstance().GetAlive()) {
        if (player->IsHuman() && player->IsTurnActive()) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b5c890
bool Processor::AnyNeedTurnActivate() {
    for (const auto* player : Manager::GetInstance().GetAlive()) {
        if (NeedsTurnActivate(*player)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b5b840
bool Processor::SetTurnComplete(Instance & kPlayer, bool bState, Events::TurnRequest::RequestSubTypes eRequestType) {
    ms_abIsTurnComplete[static_cast<std::int64_t>(kPlayer.GetID())] = bState;
    if (bState) {
        auto& players = Manager::GetInstance();
        // XP2 calls the completing player's turn manager once per valid slot.
        for (int i = 0; i < 64; ++i) {
            if (players.IsValid(PlayerTypes(i)) && kPlayer.IsAlive()) {
                kPlayer.EditTurnManager().DoSetTurnComplete(eRequestType);
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x2b5c250
uint Processor::GetUnprocessedAutomationCount(bool ignoreGameTurnComplete) {
    uint count = 0;
    for (const auto* player : Manager::GetInstance().GetAlive()) {
        if (ms_abProcessedTurnAutomation[static_cast<std::int64_t>(player->GetID())]) continue;
        if (ignoreGameTurnComplete && ms_abIsGameTurnComplete[static_cast<std::int64_t>(player->GetID())]) continue;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b5c300
IDList Processor::GetUnprocessedAutomationIDList() {
    IDList players;
    IDList::base_type& basePlayers = players;
    for (const auto* player : Manager::GetInstance().GetAlive()) {
        if (!ms_abProcessedTurnAutomation[static_cast<std::int64_t>(player->GetID())]) basePlayers.push_back(player->GetID());
    }
    return players;
}

// Linux XP2 RVA 0x2b5acb0
void Processor::DoTurn(Instance & kPlayer) {
    kPlayer.EditTurnManager().DoTurn();
    ++ms_UpdatesThisPhase[static_cast<std::int64_t>(kPlayer.GetID())];
    ++ms_UpdatesThisTurn[static_cast<std::int64_t>(kPlayer.GetID())];
    if (!kPlayer.IsHuman()) ++ms_AIUpdatesThisTurn[static_cast<std::int64_t>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5b1a0
void Processor::DoAutomation(Instance & kPlayer) {
    if (ms_abProcessedTurnAutomation[static_cast<std::int64_t>(kPlayer.GetID())]) return;

    if (!GameCore::Phase::Processor::IsAllowTacticalCommands(kPlayer.GetID()) || !kPlayer.IsAlive()) {
        ms_abProcessedTurnAutomation[static_cast<std::int64_t>(kPlayer.GetID())] = true;
        return;
    }

    const bool isHuman = kPlayer.IsHuman();
    ms_ePlayerProcessingAutomation = kPlayer.GetID();
    Units & units = kPlayer.EditUnits();
    bool hasUnitNeedingAttention = false;
    for (auto unit = units.Begin(); unit != units.End(); ++unit) {
        GameCore::Unit::Instance & kUnit = *unit;
        GameCore::Unit::Operations::Manager::Edit().UpdateAutomation(&kUnit);

        if (isHuman && !GameCore::Unit::Operations::Manager::Get().IsDoingPartialMove(&kUnit) &&
            kUnit.HasPendingOperations() && ms_abIsTurnComplete[static_cast<std::int64_t>(kPlayer.GetID())] &&
            kUnit.IsReadyToMove() && !kUnit.IsDelayedDeath() && !kUnit.IsAutomated() &&
            !kUnit.CanCyclePast()) {
            kUnit.SetNeedsAttention(true);

            char message[0x117];
            std::uint64_t loggingEnabled = 1;
            std::uint64_t loggingOptions = 1;
            Platform::GetLoggingOptions(loggingEnabled, loggingOptions);
            if (loggingEnabled) {
                char eventBuffer[0x100];
                Platform::DateTime time;
                Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());

                const int playerID = static_cast<int>(kPlayer.GetID());
                const int unitID = static_cast<int>(kUnit.GetID());
                const uint eventLength = Platform::vscprintf_dargs(
                    "Player %i Unit %i has movement remaining after completing automation.  Attempting to turn active player.\r\n",
                    playerID, unitID);
                const uint timeLength = Platform::snprintf(
                    message, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t",
                    time.Year, time.Month, time.Day, time.Hour, time.Minute, time.Second);
                const uint combinedLength = eventLength + timeLength;
                if (combinedLength >= 0x118) {
                    const uint allocationSize = combinedLength + 1;
                    const std::uint64_t bufferSize = allocationSize;
                    char* event = static_cast<char*>(Platform::Malloc(
                        bufferSize,
                        C6_SRC_CORE_COMMON("Player_Processor.cpp"),
                        0x300, 3, 0));
                    char* fullMessage = static_cast<char*>(Platform::Malloc(
                        bufferSize,
                        C6_SRC_CORE_COMMON("Player_Processor.cpp"),
                        0x300, 3, 0));
                    Platform::memset(event, 0, bufferSize);
                    Platform::memset(fullMessage, 0, bufferSize);
                    Platform::snprintf(
                        event, combinedLength,
                        "Player %i Unit %i has movement remaining after completing automation.  Attempting to turn active player.\r\n",
                        static_cast<int>(kPlayer.GetID()), static_cast<int>(kUnit.GetID()));
                    Platform::strncat(fullMessage, message, combinedLength);
                    Platform::strncat(fullMessage, event, combinedLength);
                    Platform::LogEvent(L"net_message_debug.log", fullMessage, combinedLength);
                    Platform::Free(event);
                    Platform::Free(fullMessage);
                } else {
                    Platform::snprintf(
                        eventBuffer, sizeof(eventBuffer),
                        "Player %i Unit %i has movement remaining after completing automation.  Attempting to turn active player.\r\n",
                        static_cast<int>(kPlayer.GetID()), static_cast<int>(kUnit.GetID()));
                    Platform::strncat(message, eventBuffer, 0x117 - timeLength);
                    Platform::LogEvent(L"net_message_debug.log", message, combinedLength);
                }
            } else {
                const uint eventLength = Platform::snprintf(
                    message, sizeof(message),
                    "Player %i Unit %i has movement remaining after completing automation.  Attempting to turn active player.\r\n",
                    static_cast<int>(kPlayer.GetID()), static_cast<int>(kUnit.GetID()));
                Platform::LogEvent(L"net_message_debug.log", message, eventLength);
            }
            hasUnitNeedingAttention = true;
        }
    }

    ms_ePlayerProcessingAutomation = PlayerTypes::NO_PLAYER;

    using Request = GameCore::Events::TurnRequest::RequestSubTypes;
    bool shouldRequestUnready = false;
    Request requestType = Request::NONE;
    const auto direction = GameCore::Diplomacy::ANY_DIRECTION;
    const bool hasDiplomacyWork =
        GameCore::Diplomacy::Manager::HasPendingSessionStatements(kPlayer.GetID(), direction) ||
        GameCore::Diplomacy::Manager::HasOpenSession(kPlayer.GetID(), PlayerTypes::NO_PLAYER) ||
        GameCore::Diplomacy::Manager::HasPendingSessionStatements(kPlayer.GetID(), direction) ||
        GameCore::Diplomacy::Manager::HasPendingAction(kPlayer.GetID(), direction) ||
        GameCore::Diplomacy::Manager::HasPendingDeal(kPlayer.GetID(), direction) ||
        GameCore::Diplomacy::Manager::HasPendingSessionStatements(
            PlayerControlTypes::AI_CONTROL, direction);

    if (hasDiplomacyWork) {
        shouldRequestUnready = !GameCore::Context::Globals::GetConfiguration()->IsAnyMultiplayer();
        if (shouldRequestUnready) requestType = Request::DIPLOMACY;
    }
    if (!GameCore::Context::Globals::GetConfiguration()->IsNetworkMultiplayer()) {
        if (GameCore::Context::Globals::GetEngineUtility()->IsRequestingPlayerReactivation(kPlayer.GetID())) {
            if (requestType == Request::NONE) requestType = Request::APP_UI;
            shouldRequestUnready = true;
        }
    }
    if (isHuman && hasUnitNeedingAttention) {
        if (requestType == Request::NONE) requestType = Request::UNIT_NEEDS_ORDERS;
        shouldRequestUnready = true;
    }
    if (shouldRequestUnready) {
        if (RequestTurnUnready(kPlayer, requestType)) {
            ms_abIsTurnComplete[static_cast<std::int64_t>(kPlayer.GetID())] = false;
            SetTurnActive(kPlayer, true);
        }
    }

    if (ms_abIsTurnComplete[static_cast<std::int64_t>(kPlayer.GetID())] || !isHuman) {
        ms_abProcessedTurnAutomation[static_cast<std::int64_t>(kPlayer.GetID())] = true;
    }
}

// Linux XP2 RVA 0x2b5caa0
void Processor::PlayerTypeChanged(PlayerTypes ePlayer) {
    if (!Manager::GetInstance().IsValid(ePlayer)) return;
    const auto& player = Manager::GetInstance().GetPlayer(ePlayer);
    if (!player.IsHuman() && player.IsTurnActive()) Game::Processor::SetNeedsUpdate(true);
}

// Linux XP2 RVA 0x2b5a620
void Processor::Read(::Serialization::IStream & stream) {
    int version;
    stream >> version;
    Serialization::operator>><bool, 64>(stream, ms_abNeedsTurnActivateEvent);
    Serialization::operator>><bool, 64>(stream, ms_abNeedsFirstTurnActivate);
    Serialization::operator>><bool, 64>(stream, ms_abNeedsTurnActivate);
    Serialization::operator>><bool, 64>(stream, ms_abProcessedTurnAutomation);
    Serialization::operator>><bool, 64>(stream, ms_abIsTurnComplete);
    if (version >= 2) Serialization::operator>><bool, 64>(stream, ms_abIsGameTurnComplete);
    Serialization::operator>><uint, 64>(stream, ms_UpdatesThisPhase);
    Serialization::operator>><uint, 64>(stream, ms_UpdatesThisTurn);
    Serialization::operator>><uint, 64>(stream, ms_AIUpdatesThisTurn);
    stream >> ms_uiActiveCount;
    stream >> ms_humanFirstActivated;
}

// Linux XP2 RVA 0x2b5a6f0
void Processor::Write(::Serialization::OStream & stream) {
    stream << CurrentVersion;
    Serialization::operator<<<bool, 64>(stream, ms_abNeedsTurnActivateEvent);
    Serialization::operator<<<bool, 64>(stream, ms_abNeedsFirstTurnActivate);
    Serialization::operator<<<bool, 64>(stream, ms_abNeedsTurnActivate);
    Serialization::operator<<<bool, 64>(stream, ms_abProcessedTurnAutomation);
    Serialization::operator<<<bool, 64>(stream, ms_abIsTurnComplete);
    Serialization::operator<<<bool, 64>(stream, ms_abIsGameTurnComplete);
    Serialization::operator<<<uint, 64>(stream, ms_UpdatesThisPhase);
    Serialization::operator<<<uint, 64>(stream, ms_UpdatesThisTurn);
    Serialization::operator<<<uint, 64>(stream, ms_AIUpdatesThisTurn);
    stream << ms_uiActiveCount;
    stream << ms_humanFirstActivated;
}

// Linux XP2 RVA 0x2b5a8c0
void Processor::BeginTurn() {
    Manager & players = Manager::GetInstance();
    ms_uiActiveCount = 0;
    ms_humanFirstActivated = false;
    ms_ePlayerProcessingAutomation = PlayerTypes::NO_PLAYER;
    for (uint i = 0; i < 64; ++i) {
        ms_abNeedsTurnActivateEvent[i] = true;
        ms_abNeedsFirstTurnActivate[i] = true;
        ms_abNeedsTurnActivate[i] = true;
        ms_abProcessedTurnAutomation[i] = false;
        ms_abIsTurnComplete[i] = false;
        ms_abIsGameTurnComplete[i] = false;
        ms_UpdatesThisTurn[i] = 0;
        ms_AIUpdatesThisTurn[i] = 0;
        const PlayerTypes id = static_cast<PlayerTypes>(i);
        if (!players.IsValid(id)) continue;
    auto&& r_ = players.GetPlayer(id);
        r_.m_eEndTurnBlockingType = GameCore::EndTurnBlockingTypes::NO_ENDTURN_BLOCKING;
        if (r_.IsAlive()) r_.EditTurnManager().DoBeginTurn();
    }
}

// Linux XP2 RVA 0x2b5aa00
void Processor::EndTurn() {
    Platform::SimpleTimer timer;
    Manager & players = Manager::GetInstance();
    for (int i = 0; i < 64; ++i) {
        const PlayerTypes id = static_cast<PlayerTypes>(i);
        if (!players.IsValid(id)) continue;
        Instance & player = players.GetPlayer(id);
        if (player.IsAlive()) player.EditTurnManager().DoEndTurn();
    }
    const uint64 elapsed = static_cast<uint64>(timer.Peek() * 1000.0);
    const uint64 aiTime = GameCore::AI::Control::GetAccumulatedTurnTime();
    GameCore::AI::Control::ResetAccumulatedTurnTime();
    GameCore::Reporting::Event::Send(0x1be52206u,
                                     static_cast<int>(elapsed), static_cast<int>(aiTime));
    GameCore::Messages::GameTurnComplete message(GameCore::Context::Globals::GetLocalPlayer());
    GameCore::Messages::Manager::BroadcastMessage(message);
}

// Linux XP2 RVA 0x2b5ab10
void Processor::BeginPhase() {
    for (const auto * player : Manager::GetInstance().GetAlive()) {
        if (player->IsHuman()) {
            ms_abNeedsTurnActivate[static_cast<std::int64_t>(player->GetID())] = true;
        }
    }
    for (int i = 0; i < 64; ++i) ms_UpdatesThisPhase[i] = 0;
    GameCore::Reporting::Event::Send(
        0xd3f37746u, GameCore::Phase::Processor::GetCurrentPhase());
}

// Linux XP2 RVA 0x2b5abe0
void Processor::EndPhase() {
    GameCore::Reporting::Event::Send(
        0x93dd170fu, GameCore::Phase::Processor::GetCurrentPhase());
}

// Linux XP2 RVA 0x2b5ac00
void Processor::DoTurnActivate(Instance & kPlayer) {
    const std::int64_t id = static_cast<std::int64_t>(kPlayer.GetID());
    if (!ms_abNeedsTurnActivateEvent[id]) return;
    const bool first = ms_abNeedsFirstTurnActivate[id];
    ms_abNeedsFirstTurnActivate[id] = false;
    ms_abNeedsTurnActivateEvent[id] = false;
    kPlayer.EditTurnManager().DoTurnActivate(first);
    GameCore::Reporting::Event::Send(0x8953f126u,
                                     static_cast<int>(kPlayer.GetID()), static_cast<int>(first));
}

// Linux XP2 RVA 0x2b5ad20
void Processor::DoTurnDeactivate(Instance & kPlayer) {
    SetTurnActive(kPlayer, false);
    DoAutomation(kPlayer);
    if (!kPlayer.IsTurnActive()) {
        kPlayer.EditTurnManager().DoTurnDeactivate();
        GameCore::Reporting::Event::Send(0x6c4dc5c4u,
                                         static_cast<int>(kPlayer.GetID()));
    } else {
        ms_abNeedsTurnActivateEvent[static_cast<std::int64_t>(kPlayer.GetID())] = false;
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x8953f126u, 0x07085d90u),
            static_cast<int>(kPlayer.GetID()), 0);
    }
}

// Linux XP2 RVA 0x2b5b8d0
bool Processor::RequestTurnUnready(PlayerTypes ePlayer, Events::TurnRequest::RequestSubTypes eRequestType) {
    if (static_cast<unsigned int>(ePlayer) <= 64u) {
        return RequestTurnUnready(GameCore::Context::Globals::GetPlayer(ePlayer), eRequestType);
    }
    constexpr const char* errorFormat =
        "RequestTurnUnready Error, Invalid ePlayer=%i "
        "@summary RequestTurnUnready Error, Invalid ePlayer @assign bolson\r\n";
    std::uint64_t loggingEnabled = 1;
    std::uint64_t loggingOptions = 1;
    Platform::GetLoggingOptions(loggingEnabled, loggingOptions);
    if (loggingEnabled) {
        Platform::DateTime time;
        Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());
        const int playerID = static_cast<int>(ePlayer);
        const uint eventLength = Platform::vscprintf_dargs(
            errorFormat, playerID);
        char message[0x117];
        const uint timeLength = Platform::snprintf(
            message, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t", time.Year, time.Month,
            time.Day, time.Hour, time.Minute, time.Second);
        const uint combinedLength = eventLength + timeLength;
        if (combinedLength >= 0x118) {
            const uint allocationSize = combinedLength + 1;
            const std::uint64_t bufferSize = allocationSize;
            char * event = static_cast<char *>(Platform::Malloc(
                bufferSize, C6_SRC_CORE_COMMON("Player_Processor.cpp"),
                0x186, 3, 0));
            char * fullMessage = static_cast<char *>(Platform::Malloc(
                bufferSize, C6_SRC_CORE_COMMON("Player_Processor.cpp"),
                0x186, 3, 0));
            Platform::memset(event, 0, bufferSize);
            Platform::memset(fullMessage, 0, bufferSize);
            Platform::snprintf(event, combinedLength,
                               errorFormat, playerID);
            Platform::strncat(fullMessage, message, combinedLength);
            Platform::strncat(fullMessage, event, combinedLength);
            Platform::LogEvent(L"net_message_debug.log", fullMessage, combinedLength);
            Platform::Free(event);
            Platform::Free(fullMessage);
        } else {
            char event[0x100];
            Platform::snprintf(event, sizeof(event),
                               errorFormat, playerID);
            Platform::strncat(message, event, 0x117 - timeLength);
            Platform::LogEvent(L"net_message_debug.log", message, combinedLength);
        }
    } else {
        char message[0x117];
        const int eventLength = Platform::snprintf(
            message, sizeof(message), errorFormat,
            static_cast<int>(ePlayer));
        Platform::LogEvent(L"net_message_debug.log", message, static_cast<unsigned int>(eventLength));
    }
    return false;
}

// Linux XP2 RVA 0x2b5bb00
bool Processor::RequestTurnUnready(Instance & kPlayer, Events::TurnRequest::RequestSubTypes eRequestType) {
    if (!GameCore::Phase::Processor::IsAllowTurnUnready(kPlayer.GetID())) return false;
    return GameCore::Context::Globals::GetEngineUtility()->RequestTurnUnready(kPlayer.GetID(), eRequestType);
}

// Linux XP2 RVA 0x2b5bd70
void Processor::UpdateEndTurnBlockingState(Instance & kPlayer) {
    auto blocking = GameCore::Reporting::Notification::Manager::Get().GetEndTurnBlocking(kPlayer.GetID());
    if (!ms_abIsTurnComplete[static_cast<std::int64_t>(kPlayer.GetID())]) {
        GameCore::Reporting::Notification::Manager::Edit().Update(kPlayer.GetID());
        blocking = GameCore::Reporting::Notification::Manager::Get().GetEndTurnBlocking(kPlayer.GetID());
    }
    SetEndTurnBlockingState(kPlayer, blocking);
}

// Linux XP2 RVA 0x2b5be80
void Processor::SetSimultaneousTurns(PlayerTypes ePlayer, bool bState) {
    Instance & player = GameCore::Context::Globals::GetPlayer(ePlayer);
    if (bState == player.m_bDynamicTurnsSimultaneousMode.get()) return;
    CopyAssignment(player.m_bDynamicTurnsSimultaneousMode, bState);
    if (!GameCore::Phase::Processor::HasDynamicTurnPhases()) return;
    if (bState) {
        Localization::String szMessage;
        szMessage = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_SIMULTANEOUS_TURNS"));
        Localization::String szSummary;
        szSummary = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_SIMULTANEOUS_TURNS_TT"));
        GameCore::Reporting::Notification::Send(ePlayer, 0x2f25b411u,
            GameCore::Player::ComponentID(ePlayer, 0, GameCore::Player::ComponentID::PLAYER),
            szMessage, szSummary);
    } else {
        Localization::String szMessage;
        szMessage = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_SEQUENTIAL_TURNS"));
        Localization::String szSummary;
        szSummary = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_SEQUENTIAL_TURNS_TT"));
        GameCore::Reporting::Notification::Send(ePlayer, 0x798f27ffu,
            GameCore::Player::ComponentID(ePlayer, 0, GameCore::Player::ComponentID::PLAYER),
            szMessage, szSummary);
    }
}

// Linux XP2 RVA 0x2b5c0d0
void Processor::GetUnitCounts(const Instance & kPlayer, Processor::UnitCounts & kCounts) {
    const Units & units = kPlayer.GetUnits();
    const bool human = kPlayer.IsHuman();
    auto unit = units.Begin();
    while (unit != units.End()) {
        const GameCore::Unit::Instance & kUnit = *unit;
        ++kCounts.m_uiTotalUnits;
        if (human || !kUnit.HasProcessedTurn()) {
            if (!kUnit.IsDelayedDeath()) {
                if (kUnit.NeedsAttention()) ++kCounts.m_uiNeedsAttentionCount;
                if (kUnit.CanMove() && !kUnit.CanCyclePast()) {
                    ++kCounts.m_uiCanMoveCount;
                    if (!kUnit.IsReadyToMove() ||
                        (kUnit.IsAutomated() && kUnit.GetAIType() != GameCore::UnitAITypes::NO_UNIT_AI) ||
                        (kUnit.GetFormation()->HasMoved() && !kUnit.NeedsAttention())) {
                        ++kCounts.m_uiAutomatedMoveCount;
                    }
                }
            }
        }
        ++unit;
    }
}

// Linux XP2 RVA 0x2b5c720
void Processor::Update(Instance & kPlayer) {
    String::Buffer<256, String::ASCII> message;
    GameCore::Stopwatch stopwatch(nullptr, 0x762684d8u, nullptr, 0, false, true);
    const bool turnActive = kPlayer.IsTurnActive();
    if (turnActive) {
        DoTurnActivate(kPlayer);
        DoTurn(kPlayer);
        if (ms_UpdatesThisPhase[static_cast<std::int64_t>(kPlayer.GetID())] == 1) {
            kPlayer.m_eEndTurnBlockingType = static_cast<GameCore::EndTurnBlockingTypes>(-1);
        }
        UpdateEndTurnBlockingState(kPlayer);
    } else {
        kPlayer.GetAiControlManager().DoTurn();
    }
    if (kPlayer.IsHuman()) {
        stopwatch.SetDisabled(true);
    } else if (GameCore::Stopwatch::GetGlobalEnabled()) {
        message.Format("Player::Processor::Update player=%d turnActive=%d turn=%d",
                       static_cast<int>(kPlayer.GetID()), static_cast<int>(turnActive),
                       static_cast<int>(GameCore::Game::GetInstance().GetCurrentGameTurn()));
        stopwatch.SetMessage(message.c_str());
        stopwatch.SetData0(static_cast<int>(kPlayer.GetID()));
    }
}

// Linux XP2 RVA 0x2b5c8f0
uint32 Processor::GetPhaseTimeLimitForPlayer(PlayerTypes playerID, bool scaleOffTurn) {
    (void)playerID;
    if (Game::Processor::IsTurnProcessing() || GameCore::Phase::Processor::GetCurrentPhase() == -1) return 0;
    const auto & alive = Manager::GetInstance().GetAlive();
    auto player = alive.begin();
    if (player == alive.end()) return 0;
    Instance * firstPlayer = *player;
    if (scaleOffTurn && !firstPlayer->IsTurnActive()) {
        int turns = static_cast<int>(CountSeqHumanTurnsUntilPlayerTurn(firstPlayer->GetID(), false));
        if (turns == 0) turns = 1;
        return static_cast<uint32>(GameCore::Phase::Processor::GetPhaseTimeLimit() * turns);
    }
    return GameCore::Phase::Processor::GetPhaseTimeLimit();
}

// Linux XP2 RVA 0x2b5c990
uint32 Processor::CountSeqHumanTurnsUntilPlayerTurn(PlayerTypes playerID, bool onlyCountFinishedPlayers) {
    uint32 totalPlayersWaitingOn = 0;
    uint32 finishedPlayersWaitingOn = 0;
    uint turnOrderIdx = 0;
    for (; turnOrderIdx < 64; ++turnOrderIdx) {
        const int turnOrderPlayerID = Game::Processor::GetPlayerIDForTurnOrder(turnOrderIdx);
        Manager & players = Manager::GetInstance();
        if (!players.IsValid(static_cast<PlayerTypes>(turnOrderPlayerID))) continue;
        Instance & kTurnOrderPlayer =
            GameCore::Context::Globals::GetPlayer(static_cast<PlayerTypes>(turnOrderPlayerID));
        if (kTurnOrderPlayer.GetID() == playerID) {
            if (ms_abNeedsTurnActivate[static_cast<std::int64_t>(playerID)]) break;
            continue;
        }
        if (!kTurnOrderPlayer.IsAlive() || !kTurnOrderPlayer.IsHuman() ||
            kTurnOrderPlayer.IsSimultaneousTurns()) continue;
        ++totalPlayersWaitingOn;
        if (!ms_abNeedsTurnActivate[static_cast<std::int64_t>(kTurnOrderPlayer.GetID())] &&
            !kTurnOrderPlayer.IsTurnActive()) ++finishedPlayersWaitingOn;
    }
    return onlyCountFinishedPlayers ? finishedPlayersWaitingOn : totalPlayersWaitingOn;
}

// Linux XP2 RVA 0x2b5be10
void Processor::SetEndTurnBlockingState(Instance & kPlayer, EndTurnBlockingTypes eEndTurnBlockingType) {
    const EndTurnBlockingTypes previous = kPlayer.m_eEndTurnBlockingType;
    if (previous == eEndTurnBlockingType) return;
    kPlayer.m_eEndTurnBlockingType = eEndTurnBlockingType;
    if (kPlayer.GetID() == GameCore::Context::Globals::GetLocalPlayer()) {
        GameCore::Reporting::Event::Send(0x55f15a7bu,
                                         static_cast<int>(previous), static_cast<int>(eEndTurnBlockingType));
    }
}

// Linux XP2 RVA 0x2b5c3d0
void Processor::DoOverstackedCheck(Instance & kPlayer) {
    if (!kPlayer.IsHuman()) {
        using UnitIDArray = ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0>>;
        UnitIDArray kUnitIDs;
        Units & kUnits = kPlayer.EditUnits();
        kUnits.GetUnitIDs(kUnitIDs);
        for (UnitIDArray::const_iterator itr = kUnitIDs.begin(); itr != kUnitIDs.end(); ++itr) {
            GameCore::Unit::Instance * pkUnit = kUnits.Find(*itr);
            if (pkUnit) {
                bool bMoveMe = false;
                int iNumTurnsFortified = pkUnit->GetFortifyTurns();
                const GameCore::Map::Plot::Instance * pkPlot = pkUnit->GetPlot();
                (void)pkPlot;
                const GameCore::Map::ComponentIDFixedVector & kPlotUnits =
                    GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(pkUnit->GetLayeredLocation());
                for (GameCore::Map::ComponentIDFixedVector::const_iterator itrUnit = kPlotUnits.begin();
                     itrUnit != kPlotUnits.end(); ++itrUnit) {
                    GameCore::Unit::Instance * pkPlotUnit =
                        GameCore::Context::Globals::GetPlayer(itrUnit->GetOwner())
                            .GetUnits().Find(itrUnit->GetID());
                    if (pkPlotUnit && pkUnit != pkPlotUnit) {
                        if (pkPlotUnit->GetOwner() == pkUnit->GetOwner()) {
                            if (GameCore::Unit::Placement::CanShareLocation(pkUnit, pkPlotUnit) &&
                                GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(pkUnit, kPlotUnits, false) >
                                    GameCore::Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) {
                                if (pkPlotUnit->GetFortifyTurns() >= iNumTurnsFortified) {
                                    bMoveMe = true;
                                }
                            }
                        }
                    }
                }
                if (bMoveMe) {
                    GameCore::Unit::Placement::ValidateRange(pkUnit, 1, true);
                    break;
                }
                GameCore::Unit::Manager::Edit().DoDelayedDeath(pkUnit);
            }
        }
    }
}

// Linux XP2 RVA 0x2b5c620
uint Processor::GetActiveAIPlayerCount() {
    uint count = 0;
    for (const auto* player : Manager::GetInstance().GetAlive()) {
        if (!player->IsHuman() && player->IsTurnActive()) ++count;
    }
    return count;
}

} // namespace GameCore::Player
