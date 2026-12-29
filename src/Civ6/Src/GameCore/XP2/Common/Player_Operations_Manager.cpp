#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Operations_BribeClan.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_ExecuteScript.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.parts/HandlerEntry.hpp"

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player::Operations { struct HandlerEntry; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerOperations.h"

namespace GameCore::Player::Operations {

using HandlerRegistry = eastl::map<GameCore::Player::Operations::Types::TypeHash, GameCore::Player::Operations::HandlerEntry, eastl::less<GameCore::Player::Operations::Types::TypeHash>, eastl::allocator>;

} // namespace GameCore::Player::Operations

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::Player::Operations {

using HashToStringMap = eastl::map<unsigned int, ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII>, eastl::less<unsigned int>, eastl::allocator>;

} // namespace GameCore::Player::Operations

#include "Civ6/Src/GameCore/Shared/Base/Player_Operations_HireClan.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Operations_InciteClan.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Operations_RansomClan.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_StartObserverMode.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Localization/include/Localization.h"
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
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/ResolutionEras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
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
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.parts/Resolution.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CapturedSpy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.inl"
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
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

namespace GameCore::Player::Operations {

static HashToStringMap ms_mHashToName;
HandlerRegistry ms_kHandlerRegistry;

// Linux XP2 RVA 0x2b56860
void Manager::RegisterName(const char * szName) {
    if (szName) {
        const uint hash = Utilities::MakeHash(szName);
        auto it = ms_mHashToName.find(hash);
        if (it != ms_mHashToName.end()) return;
        ms_mHashToName[hash] = szName;
    }
}

// Linux XP2 RVA 0x2b568f0
const char * Manager::GetKeyName(uint hID) {
    HashToStringMap::const_iterator it = ms_mHashToName.find(hID);
    const auto end = ms_mHashToName.end();
    if (it != end) {
        return (*it).second.c_str();
    }
    return nullptr;
}

// Linux XP2 RVA 0x2b567e0
const char* Manager::GetKeyNameOrNumber(uint uiKey, char* pszBuffer, uint uiBufferSize) {
    const char* szName = GetKeyName(uiKey);
    if (szName) {
        if (pszBuffer) Platform::strncpy(pszBuffer, szName, uiBufferSize);
        if (std::strlen(szName) < uiBufferSize - 1 && pszBuffer) szName = pszBuffer;
    } else {
        if (pszBuffer) Platform::snprintf(pszBuffer, uiBufferSize, "%08x", uiKey);
        szName = pszBuffer;
    }
    return szName;
}

// Linux XP2 RVA 0x2b59510
void Manager::RegisterHandler(Types::TypeHash eType, CreateHandlerFunc kFunc) {
    auto it = ms_kHandlerRegistry.find(eType);
    if (it != ms_kHandlerRegistry.end()) {
        (*it).second.m_kCreator = kFunc;
        return;
    }
    HandlerEntry entry;
    entry.m_uiID = eType;
    entry.m_kCreator = kFunc;
    ms_kHandlerRegistry[eType] = entry;
}

// Linux XP2 RVA 0x2b56c40
void Manager::RegisterHandler(const char * pszName, CreateHandlerFunc kFunc) {
    if (!pszName || !*pszName) return;
    RegisterName(pszName);
    const Types::TypeHash type = static_cast<Types::TypeHash>(Utilities::MakeHash(pszName));
    auto it = ms_kHandlerRegistry.find(type);
    if (it != ms_kHandlerRegistry.end()) {
        (*it).second.m_kCreator = kFunc;
        return;
    }
    HandlerEntry entry;
    entry.m_uiID = type;
    entry.m_szID = pszName;
    entry.m_kCreator = kFunc;
    ms_kHandlerRegistry[type] = entry;
}

// Linux XP2 RVA 0x2b56990
void Manager::Initialize() {
    RegisterName("RESEARCH");
    RegisterName("DECLARE_WAR");
    RegisterName("MAKE_PEACE");
    RegisterName("PROGRESS_CIVIC");
    RegisterName("FOUND_PANTHEON");
    RegisterName("FOUND_RELIGION");
    RegisterName("ADD_BELIEF");
    RegisterName("GIVE_INFLUENCE_TOKEN");
    RegisterName("RECRUIT_GREAT_PERSON");
    RegisterName("REJECT_GREAT_PERSON");
    RegisterName("PATRONIZE_GREAT_PERSON");
    RegisterName("UNLOCK_POLICIES");
    RegisterName("LEVY_MILITARY");
    RegisterName("RETURN_LEVIED_MILITARY");
    RegisterName("SET_ESCAPE_ROUTE");
    RegisterName("CHOOSE_ARTIFACT_PLAYER");
    RegisterName("MOVE_GREAT_WORK");
    RegisterName("APPOINT_GOVERNOR");
    RegisterName("ASSIGN_GOVERNOR");
    RegisterName("PROMOTE_GOVERNOR");
    RegisterName("COMMEMORATE");
    RegisterName("COMPLIMENT_PRIDE_MOMENT");
    RegisterName("REJECT_EMERGENCY");
    RegisterName("ACCEPT_EMERGENCY");
    RegisterName("NAME_CORPORATION");
    RegisterHandler("EXECUTE_SCRIPT", ExecuteScript::Create);
    RegisterHandler("START_OBSERVER_MODE", StartObserverMode::Create);
    RegisterHandler("HIRE_CLAN", HireClan::Create);
    RegisterHandler("BRIBE_CLAN", BribeClan::Create);
    RegisterHandler("RANSOM_CLAN", RansomClan::Create);
    RegisterHandler("INCITE_CLAN", InciteClan::Create);
}

// Linux XP2 RVA 0x2b57830
static bool GetInsertMode(const Data::TypedVariantVectorMap & kParameters, Request * pkRequest) {
    const Data::TypedVariant * pkMode = kParameters.FindVariant(0xac2fdc09u);
    if (!pkMode) return true;
    const int mode = *pkMode;
    switch (static_cast<unsigned int>(mode)) {
    case 0x1609071a:
        pkRequest->m_eInsertMode = Request::APPEND;
        break;
    case 0x97fea5c6u:
        pkRequest->m_eInsertMode = Request::EXCLUSIVE;
        break;
    case 0x39d9fbb1:
        pkRequest->m_eInsertMode = Request::PREPEND;
        break;
    default:
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x2b56e20
bool Manager::MakeRequest(PlayerTypes ePlayer, Types::TypeHash eType,
                          const ParameterMap & kParameters, Request * pkRequest) {
    BaseHandler * pkHandler = CreateHandler(eType);
    if (pkHandler) {
        const bool bResult = pkHandler->MakeRequest(ePlayer, kParameters, pkRequest);
        delete pkHandler;
        return bResult;
    }

    switch (eType) {
    case Types::RESEARCH: {
        pkRequest->m_eType = eType;
        const Data::TypedVariant * value = kParameters.FindVariant(0x14b7f8a8u);
        if (!value) return false;
        if (value->IsArray()) {
            const GameCore::TechTypes * values = value->GetAs<GameCore::TechTypes>();
            if (!values) return false;
            for (uint count = value->GetElementCount(); count--;) {
                if (GameCore::Types::GetIndex(*values++) == static_cast<GameCore::TechTypes>(-1)) return false;
            }
        } else if (GameCore::Types::GetIndex(static_cast<GameCore::TechTypes>(static_cast<uint>(*value))) ==
                   static_cast<GameCore::TechTypes>(-1)) {
            return false;
        }
        if (!GetInsertMode(kParameters, pkRequest)) return false;
        break;
    }
    case Types::PROGRESS_CIVIC: {
        pkRequest->m_eType = eType;
        const Data::TypedVariant * value = kParameters.FindVariant(0xa60f82f4u);
        if (!value) return false;
        if (value->IsArray()) {
            const GameCore::CivicTypes * values = value->GetAs<GameCore::CivicTypes>();
            if (!values) return false;
            for (uint count = value->GetElementCount(); count--;) {
                if (GameCore::Types::GetIndex(*values++) == static_cast<GameCore::CivicTypes>(-1)) return false;
            }
        } else if (GameCore::Types::GetIndex(static_cast<GameCore::CivicTypes>(static_cast<uint>(*value))) ==
                   static_cast<GameCore::CivicTypes>(-1)) {
            return false;
        }
        if (!GetInsertMode(kParameters, pkRequest)) return false;
        break;
    }
    case Types::DECLARE_WAR:
    case Types::MAKE_PEACE:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x0483191cu) || !kParameters.FindVariant(0x6f25158bu)) return false;
        break;
    case Types::FOUND_RELIGION: {
        pkRequest->m_eType = eType;
        const Data::TypedVariant * value = kParameters.FindVariant(0x22a25b8bu);
        if (!value || GameCore::Types::GetIndex(static_cast<GameCore::ReligionTypes>(static_cast<uint>(*value))) ==
                      static_cast<GameCore::ReligionTypes>(-1)) return false;
        if (!GetInsertMode(kParameters, pkRequest)) return false;
        break;
    }
    case Types::FOUND_PANTHEON:
    case Types::ADD_BELIEF: {
        pkRequest->m_eType = eType;
        const Data::TypedVariant * value = kParameters.FindVariant(0xa44b2907u);
        if (!value || GameCore::Types::GetIndex(static_cast<GameCore::BeliefTypes>(static_cast<uint>(*value))) ==
                      static_cast<GameCore::BeliefTypes>(-1)) return false;
        if (!GetInsertMode(kParameters, pkRequest)) return false;
        break;
    }
    case Types::GIVE_INFLUENCE_TOKEN:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x0483191cu)) return false;
        if (!GetInsertMode(kParameters, pkRequest)) return false;
        break;
    case Types::RECRUIT_GREAT_PERSON:
    case Types::REJECT_GREAT_PERSON:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x385fc342u)) return false;
        if (!GetInsertMode(kParameters, pkRequest)) return false;
        break;
    case Types::PATRONIZE_GREAT_PERSON:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x385fc342u) || !kParameters.FindVariant(0x2b8aba02u)) return false;
        if (!GetInsertMode(kParameters, pkRequest)) return false;
        break;
    case Types::UNLOCK_POLICIES:
        pkRequest->m_eType = eType;
        break;
    case Types::LEVY_MILITARY:
    case Types::RETURN_LEVIED_MILITARY:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x0483191cu)) return false;
        if (!GetInsertMode(kParameters, pkRequest)) return false;
        break;
    case Types::SET_ESCAPE_ROUTE: {
        pkRequest->m_eType = eType;
        const Data::TypedVariant * value = kParameters.FindVariant(0x5fae19efu);
        if (!value || GameCore::Types::GetIndex(static_cast<GameCore::DistrictTypes>(static_cast<uint>(*value))) ==
                      static_cast<GameCore::DistrictTypes>(-1)) return false;
        kParameters.FindVariant(0xc26f6f5bu);
        if (!GetInsertMode(kParameters, pkRequest)) return false;
        break;
    }
    case Types::CHOOSE_ARTIFACT_PLAYER:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x0483191cu)) return false;
        if (!GetInsertMode(kParameters, pkRequest)) return false;
        break;
    case Types::MOVE_GREAT_WORK:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x0483191cu) || !kParameters.FindVariant(0x262cb79eu) ||
            !kParameters.FindVariant(0xe5f2cf9bu) || !kParameters.FindVariant(0xdc6e26b0u) ||
            !kParameters.FindVariant(0xb18e6fa8u) || !kParameters.FindVariant(0x2baddf94u)) return false;
        if (!GetInsertMode(kParameters, pkRequest)) return false;
        break;
    case Types::APPOINT_GOVERNOR:
    case Types::ASSIGN_GOVERNOR:
    case Types::PROMOTE_GOVERNOR:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0xaf5e1625u)) return false;
        if (!GetInsertMode(kParameters, pkRequest)) return false;
        break;
    case Types::COMMEMORATE:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x6a475e64u)) return false;
        if (!GetInsertMode(kParameters, pkRequest)) return false;
        break;
    case Types::COMPLIMENT_PRIDE_MOMENT:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0xdcbf23c7u)) return false;
        if (!GetInsertMode(kParameters, pkRequest)) return false;
        break;
    case Types::REJECT_EMERGENCY:
    case Types::ACCEPT_EMERGENCY:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x15323433u) || !kParameters.FindVariant(0xba2f6c9fu)) return false;
        if (!GetInsertMode(kParameters, pkRequest)) return false;
        break;
    case Types::WORLD_CONGRESS_RESOLUTION_VOTE:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x4adaf2b8u)) return false;
        if (!kParameters.FindVariant(0x0ee7635du) || !kParameters.FindVariant(0xf6c73455u) ||
            !kParameters.FindVariant(0xdf52dc5bu)) return false;
        if (!GetInsertMode(kParameters, pkRequest)) return false;
        break;
    case Types::WORLD_CONGRESS_RESOLUTION_SELECTION:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x0ee7635du) || !kParameters.FindVariant(0xf6c73455u) ||
            !kParameters.FindVariant(0xdf52dc5bu)) return false;
        if (!GetInsertMode(kParameters, pkRequest)) return false;
        break;
    case Types::WORLD_CONGRESS_DISCUSSION_SELECTION:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0xba2f6c9fu) || !kParameters.FindVariant(0xfb44138cu)) return false;
        if (!GetInsertMode(kParameters, pkRequest)) return false;
        break;
    case Types::WORLD_CONGRESS_DISCUSSION_VOTE:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x0483191cu) || !kParameters.FindVariant(0x6f25158bu) ||
            !kParameters.FindVariant(0x4adaf2b8u)) return false;
        if (!GetInsertMode(kParameters, pkRequest)) return false;
        break;
    case Types::WORLD_CONGRESS_INDICATE_DESIRE:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0xc65a8ea6u)) return false;
        if (!GetInsertMode(kParameters, pkRequest)) return false;
        break;
    case Types::WORLD_CONGRESS_LOOKED_AT_AVAILABLE:
    case Types::WORLD_CONGRESS_SUBMIT_TURN:
        pkRequest->m_eType = eType;
        if (!GetInsertMode(kParameters, pkRequest)) return false;
        break;
    case Types::NAME_CORPORATION:
        pkRequest->m_eType = eType;
        if (!kParameters.FindVariant(0x0483191cu) || !kParameters.FindVariant(0x1c32c6fcu) ||
            !kParameters.FindVariant(0x71730cc2u)) return false;
        if (!GetInsertMode(kParameters, pkRequest)) return false;
        break;
    default:
        return false;
    }

    pkRequest->m_kParameters.Copy(kParameters, nullptr, false);
    return true;
}

// Linux XP2 RVA 0x2b577c0
BaseHandler * Manager::CreateHandler(Types::TypeHash eType) {
    auto it = ms_kHandlerRegistry.find(eType);
    if (it != ms_kHandlerRegistry.end()) {
        return (*it).second.m_kCreator();
    }
    return nullptr;
}

// Linux XP2 RVA 0x2b57540
BaseHandler * Manager::CreateHandler(PlayerTypes ePlayer, const Request & kRequest) {
    BaseHandler * handler = CreateHandler(kRequest.m_eType);
    if (handler) {
        handler->Initialize(ePlayer, kRequest);
    }
    return handler;
}

// Linux XP2 RVA 0x2b57890
void Manager::Process(PlayerTypes ePlayer, const Request & kRequest) {
    if (static_cast<uint>(ePlayer) >= 64) return;

    BaseHandler * pkHandler = CreateHandler(ePlayer, kRequest);
    GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(ePlayer);
    if (pkHandler) {
        if (CanStart(pkHandler, false, nullptr)) {
            pkHandler->Start();
            Reporting::Event::Send(Reporting::Event::Type(0x059d6cc2u, kRequest.m_eType), static_cast<int>(ePlayer));
            GameCore::Player::Processor::UpdateEndTurnBlockingState(kPlayer);
        }
        delete pkHandler;
        return;
    }
    if (!CanStart(ePlayer, kRequest, false, nullptr)) return;

    switch (kRequest.m_eType) {
    case Types::RESEARCH: {
        const Data::TypedVariant * pkVariant = kRequest.GetParameters().FindVariant(0x14b7f8a8u);
        if (!pkVariant) break;
        if (pkVariant->IsArray()) {
            if (pkVariant->GetElementSize() != sizeof(GameCore::TechTypes)) break;
            GameCore::Player::Techs & kTechs = kPlayer.EditTechs();
            kTechs.SetResearchingTech(
                GameCore::Utilities::Queue<GameCore::TechTypes, 4>(
                    pkVariant->GetAs<GameCore::TechTypes>(), pkVariant->GetElementCount()),
                static_cast<GameCore::Player::Techs::InsertMode>(kRequest.m_eInsertMode));
        } else {
            GameCore::Player::Techs & kTechs = kPlayer.EditTechs();
            kTechs.SetResearchingTech(static_cast<GameCore::TechTypes>(static_cast<int>(*pkVariant)),
                                      static_cast<GameCore::Player::Techs::InsertMode>(kRequest.m_eInsertMode));
        }
        break;
    }
    case Types::PROGRESS_CIVIC: {
        const Data::TypedVariant * pkVariant = kRequest.GetParameters().FindVariant(0xa60f82f4u);
        if (!pkVariant) break;
        if (pkVariant->IsArray()) {
            if (pkVariant->GetElementSize() != sizeof(GameCore::CivicTypes)) break;
            GameCore::Player::Culture & kCulture = kPlayer.EditCulture();
            kCulture.SetProgressingCivic(
                GameCore::Utilities::Queue<GameCore::CivicTypes, 4>(
                    pkVariant->GetAs<GameCore::CivicTypes>(), pkVariant->GetElementCount()),
                static_cast<GameCore::Player::Culture::InsertMode>(kRequest.m_eInsertMode));
        } else {
            GameCore::Player::Culture & kCulture = kPlayer.EditCulture();
            kCulture.SetProgressingCivic(static_cast<GameCore::CivicTypes>(static_cast<int>(*pkVariant)),
                                         static_cast<GameCore::Player::Culture::InsertMode>(kRequest.m_eInsertMode));
        }
        break;
    }
    case Types::DECLARE_WAR: {
        const auto ePlayer1 = static_cast<PlayerTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0x0483191cu)));
        const auto ePlayer2 = static_cast<PlayerTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0x6f25158bu)));
        if (!Player::Manager::GetInstance().IsValid(ePlayer1) ||
            !Player::Manager::GetInstance().IsValid(ePlayer2) || ePlayer1 == ePlayer2) break;
        GameCore::Player::Instance & kFirstPlayer = Context::Globals::GetPlayer(ePlayer1);
        GameCore::Player::Instance & kSecondPlayer = Context::Globals::GetPlayer(ePlayer2);
        GameCore::Player::Diplomacy & kDiplomacy = kFirstPlayer.EditDiplomacy();
        kDiplomacy.DeclareWarOn(kSecondPlayer.GetID(), static_cast<GameCore::WarTypes>(0x4396d725u),
                                false, false, false);
        break;
    }
    case Types::MAKE_PEACE: {
        const auto ePlayer1 = static_cast<PlayerTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0x0483191cu)));
        const auto ePlayer2 = static_cast<PlayerTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0x6f25158bu)));
        if (!Player::Manager::GetInstance().IsValid(ePlayer1) ||
            !Player::Manager::GetInstance().IsValid(ePlayer2) || ePlayer1 == ePlayer2) break;
        GameCore::Player::Instance & kFirstPlayer = Context::Globals::GetPlayer(ePlayer1);
        GameCore::Player::Instance & kSecondPlayer = Context::Globals::GetPlayer(ePlayer2);
        GameCore::Player::Diplomacy & kDiplomacy = kFirstPlayer.EditDiplomacy();
        kDiplomacy.MakePeaceWith(kSecondPlayer.GetID(), false);
        break;
    }
    case Types::FOUND_PANTHEON: {
        GameCore::Game::Religion & kReligion = GameCore::Game::Religion::Edit();
        const PlayerTypes ePlayerID = kPlayer.GetID();
        const Data::TypedVariant & pkBelief = kRequest.GetParameters().GetVariant(0xa44b2907u);
        kReligion.FoundPantheon(ePlayerID, static_cast<GameCore::BeliefTypes>(static_cast<int>(pkBelief)));
        break;
    }
    case Types::FOUND_RELIGION: {
        const auto eReligion = static_cast<GameCore::ReligionTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0x22a25b8bu)));
        const GameCore::ReligionTypes eReligionIndex =
            static_cast<GameCore::ReligionTypes>(GameCore::Types::GetIndex(eReligion));
        const char * szName = kRequest.GetParameters().GetVariant(0x0addd95fu);
        GameCore::Game::Religion & kReligion = GameCore::Game::Religion::Edit();
        const PlayerTypes ePlayerID = kPlayer.GetID();
        kReligion.FoundReligion(ePlayerID, eReligionIndex, szName);
        break;
    }
    case Types::ADD_BELIEF: {
        GameCore::Game::Religion & kReligion = GameCore::Game::Religion::Edit();
        const PlayerTypes ePlayerID = kPlayer.GetID();
        const Data::TypedVariant & pkBelief = kRequest.GetParameters().GetVariant(0xa44b2907u);
        kReligion.AddBelief(ePlayerID, static_cast<GameCore::BeliefTypes>(static_cast<int>(pkBelief)));
        break;
    }
    case Types::GIVE_INFLUENCE_TOKEN: {
        const Data::TypedVariant & pkTarget = kRequest.GetParameters().GetVariant(0x0483191cu);
        const PlayerTypes eTarget = static_cast<PlayerTypes>(static_cast<int>(pkTarget));
        if (!Player::Manager::GetInstance().IsValid(eTarget)) break;
        kPlayer.EditInfluence().GiveTokenToPlayer(eTarget);
        break;
    }
    case Types::RECRUIT_GREAT_PERSON: {
        const auto person = static_cast<GameCore::GreatPersonIndividualTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0x385fc342u)));
        GameCore::Game::GreatPeople::Edit().RecruitPerson(kPlayer.GetID(), person);
        break;
    }
    case Types::REJECT_GREAT_PERSON: {
        const auto person = static_cast<GameCore::GreatPersonIndividualTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0x385fc342u)));
        GameCore::Game::GreatPeople::Edit().RejectPerson(kPlayer.GetID(), person);
        break;
    }
    case Types::PATRONIZE_GREAT_PERSON: {
        const auto person = static_cast<GameCore::GreatPersonIndividualTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0x385fc342u)));
        const auto yield = static_cast<GameCore::YieldTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0x2b8aba02u)));
        GameCore::Game::GreatPeople::Edit().PatronizePerson(kPlayer.GetID(), person, yield);
        break;
    }
    case Types::UNLOCK_POLICIES: {
        const int iCost = kPlayer.GetCulture().GetCostToUnlockPolicies();
        const bool bUseFaith = Context::Globals::GetParameters()->GOVERNMENT_UNLOCK_WITH_FAITH();
        if (bUseFaith) {
            kPlayer.EditReligion().ChangeFaithBalance(FixedPointT<8>(-iCost));
        } else {
            kPlayer.EditTreasury().ChangeGoldBalance(FixedPointT<8>(-iCost));
        }
        kPlayer.EditCulture().SetCivicCompletedThisTurn(true);
        break;
    }
    case Types::LEVY_MILITARY: {
        const Data::TypedVariant & pkTarget = kRequest.GetParameters().GetVariant(0x0483191cu);
        const PlayerTypes eTarget = static_cast<PlayerTypes>(static_cast<int>(pkTarget));
        if (!Player::Manager::GetInstance().IsValid(eTarget)) break;
        kPlayer.EditInfluence().LevyMilitary(eTarget);
        break;
    }
    case Types::RETURN_LEVIED_MILITARY: {
        const Data::TypedVariant & pkTarget = kRequest.GetParameters().GetVariant(0x0483191cu);
        const PlayerTypes eTarget = static_cast<PlayerTypes>(static_cast<int>(pkTarget));
        if (!Player::Manager::GetInstance().IsValid(eTarget)) break;
        kPlayer.EditInfluence().ReturnLeviedMilitary(eTarget);
        break;
    }
    case Types::SET_ESCAPE_ROUTE: {
        const auto eDistrict = static_cast<GameCore::DistrictTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0x5fae19efu)));
        uint uiUnitID = UINT32_MAX;
        if (kRequest.GetParameters().FindVariant(0xc26f6f5bu))
            uiUnitID = kRequest.GetParameters().GetVariant(0xc26f6f5bu);
        GameCore::Unit::Instance * pkSpy;
        if (uiUnitID == UINT32_MAX) {
            // XP2 0x2b58afa returns a const view; 0x2b58b0e edits that live spy.
            pkSpy = const_cast<GameCore::Unit::Instance *>(kPlayer.GetEspionage().GetNextEscapingSpy());
        } else {
            pkSpy = kPlayer.GetUnits().Find(uiUnitID);
        }
        if (pkSpy) {
            pkSpy->EditEspionage().SetEscapeRoute(eDistrict);
            GameCore::Rules::Espionage::Get().ResolveEscape(pkSpy);
        }
        break;
    }
    case Types::CHOOSE_ARTIFACT_PLAYER: {
        GameCore::Unit::Instance * pkUnit = kPlayer.GetUnits().Find(
            kPlayer.GetUnits().GetNextExtractingArchaeologistID());
        if (pkUnit) {
            const auto eOwner = static_cast<PlayerTypes>(
                static_cast<int>(kRequest.GetParameters().GetVariant(0x0483191cu)));
            const GameCore::GreatWorkListIndex iGreatWork = pkUnit->GetArchaeology().GetGreatWorkIndex();
            GameCore::Game::Culture::Edit().SetGreatWorkPlayer(static_cast<int>(iGreatWork), eOwner);
            pkUnit->EditArchaeology().SetChoosingArtifact(false);
            GameCore::Game::Culture::Edit().AddArtifactToBuilding(pkUnit);
            pkUnit->EditArchaeology().SetArtifactIndex(-1);
            pkUnit->EditArchaeology().SetGreatWorkIndex(static_cast<GameCore::GreatWorkListIndex>(-1));
            Reporting::Event::Send(0x9d4424f5u, pkUnit->GetComponentID());
            const GameCore::BuildingTypes eHomeBuilding = pkUnit->GetArchaeology().GetHomeBuilding();
            const auto uiHomeCity = pkUnit->GetArchaeology().GetHomeCityID();
            const GameCore::City::Instance * pkHomeCity = kPlayer.GetCities().Find(uiHomeCity);
            const int iFreeSlot = pkHomeCity->GetBuildings().GetFreeSlot(eHomeBuilding);
            if (iFreeSlot == -1) {
                for (auto & kOtherUnit : kPlayer.EditUnits()) {
                    const auto uiOtherCity = kOtherUnit.GetArchaeology().GetHomeCityID();
                    // XP2 checks the candidate city but rechecks the extracting unit's building.
                    const GameCore::BuildingTypes eUnitBuilding = pkUnit->GetArchaeology().GetHomeBuilding();
                    if (eHomeBuilding == eUnitBuilding && uiHomeCity == uiOtherCity &&
                        eUnitBuilding != static_cast<GameCore::BuildingTypes>(-1)) {
                        Reporting::Event::Send(0xc1300ee7u, kOtherUnit.GetComponentID(), 0);
                        kPlayer.EditUnits().DelayedDestroy(&kOtherUnit);
                    }
                }
            }
        }
        break;
    }
    case Types::MOVE_GREAT_WORK: {
        const PlayerTypes ePlayer1 = static_cast<PlayerTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0x0483191cu)));
        const uint uiSourceCityID = kRequest.GetParameters().GetVariant(0x262cb79eu);
        const uint uiDestCityID = kRequest.GetParameters().GetVariant(0xe5f2cf9bu);
        const auto iGreatWork = static_cast<GameCore::GreatWorkListIndex>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0xdc6e26b0u)));
        if (static_cast<int>(iGreatWork) == -1) break;
        GameCore::BuildingTypes eSourceBuilding = static_cast<GameCore::BuildingTypes>(-1);
        if (kRequest.GetParameters().FindVariant(0x84dbad68u))
            eSourceBuilding = static_cast<GameCore::BuildingTypes>(
                static_cast<int>(kRequest.GetParameters().GetVariant(0x84dbad68u)));
        const auto eDestBuilding = static_cast<GameCore::BuildingTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0xb18e6fa8u)));
        const int iSlot = kRequest.GetParameters().GetVariant(0x2baddf94u);
        GameCore::Player::Instance & kOtherPlayerInstance = Context::Globals::GetPlayer(ePlayer1);
        GameCore::City::Instance * pkSourceCity = kOtherPlayerInstance.GetCities().Find(uiSourceCityID);
        GameCore::City::Instance * pkDestCity = kOtherPlayerInstance.GetCities().Find(uiDestCityID);
        if (!pkSourceCity || !pkDestCity) break;
        const GameCore::GreatWorkListIndex iDestGreatWork =
            pkDestCity->GetBuildings().GetGreatWorkInSlot(eDestBuilding, iSlot);
        const int iSourceSlot = pkSourceCity->EditBuildings().RemoveGreatWork(iGreatWork);
        if (iSourceSlot < 0) break;
        if (eSourceBuilding != static_cast<GameCore::BuildingTypes>(-1) &&
            iDestGreatWork != static_cast<GameCore::GreatWorkListIndex>(-1)) {
            GameCore::Game::Instance & kGame = *Context::Globals::GetGame();
            GameCore::Game::Signals & kSignals = kGame.GetSignals();
            const GameCore::GreatWorkTypes eOtherWork =
                GameCore::Game::Culture::Get().GetGreatWorks()[static_cast<uint>(iDestGreatWork)].m_eType;
            kSignals.OnGreatWorkRemoved.Dispatch(pkSourceCity, eOtherWork);
            kSignals.OnGreatWorkAdded.Dispatch(pkDestCity, eOtherWork);
            pkDestCity->EditBuildings().RemoveGreatWork(iDestGreatWork);
            pkSourceCity->EditBuildings().AddGreatWorkToSlot(iDestGreatWork, eSourceBuilding, iSourceSlot);
            Reporting::Event::Send(0x9648f000u,
                pkDestCity->GetComponentID(), pkSourceCity->GetComponentID(),
                static_cast<int>(iDestGreatWork), static_cast<int>(eSourceBuilding));
        }
        GameCore::Game::Instance & kGame = *Context::Globals::GetGame();
        GameCore::Game::Signals & kSignals = kGame.GetSignals();
        const GameCore::GreatWorkTypes eWork =
            GameCore::Game::Culture::Get().GetGreatWorks()[static_cast<uint>(iGreatWork)].m_eType;
        kSignals.OnGreatWorkRemoved.Dispatch(pkSourceCity, eWork);
        kSignals.OnGreatWorkAdded.Dispatch(pkDestCity, eWork);
        pkDestCity->EditBuildings().AddGreatWorkToSlot(iGreatWork, eDestBuilding, iSlot);
        Reporting::Event::Send(0x9648f000u,
            pkSourceCity->GetComponentID(), pkDestCity->GetComponentID(),
            static_cast<int>(iGreatWork), static_cast<int>(eDestBuilding));
        break;
    }
    case Types::APPOINT_GOVERNOR: {
        const auto eGovernor = static_cast<GameCore::GovernorTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0xaf5e1625u)));
        if (eGovernor == static_cast<GameCore::GovernorTypes>(-1)) break;
        if (Player::Governors::Get(kPlayer).CanAppointGovernor(eGovernor))
            Player::Governors::Edit(kPlayer).AppointGovernor(eGovernor);
        break;
    }
    case Types::ASSIGN_GOVERNOR: {
        const auto eGovernor = static_cast<GameCore::GovernorTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0xaf5e1625u)));
        const auto eCityOwner = static_cast<PlayerTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0x0483191cu)));
        const uint uiCity = kRequest.GetParameters().GetVariant(0xe5f2cf9bu);
        if (static_cast<int>(eGovernor) == -1 || static_cast<int>(eCityOwner) == -1) break;
        GameCore::Player::CityID kCityID(eCityOwner, uiCity);
        Player::Governors::Edit(kPlayer).AssignGovernor(eGovernor, kCityID);
        break;
    }
    case Types::PROMOTE_GOVERNOR: {
        const auto eGovernor = static_cast<GameCore::GovernorTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0xaf5e1625u)));
        const GameCore::GovernorPromotionTypes ePromotion =
            static_cast<GameCore::GovernorPromotionTypes>(
                static_cast<int>(kRequest.GetParameters().GetVariant(0x6d4bd4eau)));
        if (static_cast<int>(eGovernor) == -1 || static_cast<int>(ePromotion) == -1) break;
        GameCore::Player::Governors & kGovernors = Player::Governors::Edit(kPlayer);
        GameCore::Governor::Instance * pkGovernorInstance = kGovernors.EditGovernor(eGovernor);
        if (pkGovernorInstance && kGovernors.CanEarnPromotion(pkGovernorInstance, ePromotion))
            kGovernors.PromoteGovernor(eGovernor, ePromotion);
        break;
    }
    case Types::COMMEMORATE: {
        const int iCommemoration = kRequest.GetParameters().GetVariant(0x6a475e64u);
        GameCore::Game::Eras::Edit().Commemorate(
            kPlayer.GetID(), static_cast<GameCore::CommemorationTypes>(iCommemoration));
        break;
    }
    case Types::COMPLIMENT_PRIDE_MOMENT: {
        const int iMomentID = kRequest.GetParameters().GetVariant(0xdcbf23c7u);
        GameCore::Game::Eras::Edit().ComplimentPrideMoment(kPlayer.GetID(), iMomentID);
        break;
    }
    case Types::ACCEPT_EMERGENCY:
    case Types::REJECT_EMERGENCY: {
        const int iPlayer = kRequest.GetParameters().GetVariant(0x15323433u);
        const int iEmergency = kRequest.GetParameters().GetVariant(0xba2f6c9fu);
        (void)iPlayer;
        (void)iEmergency;
        break;
    }
    case Types::WORLD_CONGRESS_RESOLUTION_VOTE: {
        const GameCore::ResolutionTypes eResolution =
            static_cast<GameCore::ResolutionTypes>(static_cast<int>(kRequest.GetParameters().GetVariant(0xee7635du)));
        const int iVotes = kRequest.GetParameters().GetVariant(0x4adaf2b8u);
        GameCore::Congress::Manager::Edit().SubmitResolutionVotes(kPlayer.GetID(), eResolution, iVotes);
        const int iOption = kRequest.GetParameters().GetVariant(0xdf52dc5bu);
        const int iSelection = kRequest.GetParameters().GetVariant(0xf6c73455u);
        const GameCore::Definition::Resolution * pkDefinition =
            GameCore::Definitions::GetResolutionDefinitions().Find(static_cast<uint>(eResolution));
        if (!pkDefinition) break;
        switch (pkDefinition->GetTargetKindHash()) {
        case 0x971e421cu:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<PlayerTypes>(iSelection), iOption);
            break;
        case 0x855d97a5u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::ResourceTypes>(iSelection), iOption);
            break;
        case 0xdf6d7483u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::FeatureTypes>(iSelection), iOption);
            break;
        case 0xa0ac91ecu:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::GreatPersonClassTypes>(iSelection), iOption);
            break;
        case 0x12739664u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::MinorCivBonusTypes>(iSelection), iOption);
            break;
        case 0xa886d6d0u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::GovernorTypes>(iSelection), iOption);
            break;
        case 0x2999974au:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::ReligionTypes>(iSelection), iOption);
            break;
        case 0x9ecbb9d8u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::GreatWorkObjectTypes>(iSelection), iOption);
            break;
        case 0x080d3734u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::DistrictTypes>(iSelection), iOption);
            break;
        case 0xd8a30267u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::BuildingTypes>(iSelection), iOption);
            break;
        case 0x5f149060u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::GovernmentTypes>(iSelection), iOption);
            break;
        case 0xef09d10bu:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::ProjectTypes>(iSelection), iOption);
            break;
        case 0x9bccf485u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::UnitOperationTypes>(iSelection), iOption);
            break;
        case 0xff7a3d6fu:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::PolicyTypes>(iSelection), iOption);
            break;
        case 0xb1ee7844u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::YieldTypes>(iSelection), iOption);
            break;
        case 0x3fb57bdbu:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::UnitPromotionClassTypes>(iSelection), iOption);
            break;
        }
        break;
    }
    case Types::WORLD_CONGRESS_RESOLUTION_SELECTION: {
        const GameCore::ResolutionTypes eResolution =
            static_cast<GameCore::ResolutionTypes>(static_cast<int>(kRequest.GetParameters().GetVariant(0xee7635du)));
        const int iOption = kRequest.GetParameters().GetVariant(0xdf52dc5bu);
        const int iSelection = kRequest.GetParameters().GetVariant(0xf6c73455u);
        const GameCore::Definition::Resolution * pkDefinition =
            GameCore::Definitions::GetResolutionDefinitions().Find(static_cast<uint>(eResolution));
        if (!pkDefinition) break;
        switch (pkDefinition->GetTargetKindHash()) {
        case 0x971e421cu:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<PlayerTypes>(iSelection), iOption);
            break;
        case 0x855d97a5u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::ResourceTypes>(iSelection), iOption);
            break;
        case 0xdf6d7483u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::FeatureTypes>(iSelection), iOption);
            break;
        case 0xa0ac91ecu:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::GreatPersonClassTypes>(iSelection), iOption);
            break;
        case 0x12739664u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::MinorCivBonusTypes>(iSelection), iOption);
            break;
        case 0xa886d6d0u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::GovernorTypes>(iSelection), iOption);
            break;
        case 0x2999974au:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::ReligionTypes>(iSelection), iOption);
            break;
        case 0x9ecbb9d8u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::GreatWorkObjectTypes>(iSelection), iOption);
            break;
        case 0x080d3734u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::DistrictTypes>(iSelection), iOption);
            break;
        case 0xd8a30267u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::BuildingTypes>(iSelection), iOption);
            break;
        case 0x5f149060u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::GovernmentTypes>(iSelection), iOption);
            break;
        case 0xef09d10bu:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::ProjectTypes>(iSelection), iOption);
            break;
        case 0x9bccf485u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::UnitOperationTypes>(iSelection), iOption);
            break;
        case 0xff7a3d6fu:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::PolicyTypes>(iSelection), iOption);
            break;
        case 0xb1ee7844u:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::YieldTypes>(iSelection), iOption);
            break;
        case 0x3fb57bdbu:
            GameCore::Congress::Manager::Edit().SubmitResolutionDecisionFromUi(
                kPlayer.GetID(), eResolution, static_cast<GameCore::UnitPromotionClassTypes>(iSelection), iOption);
            break;
        }
        break;
    }
    case Types::WORLD_CONGRESS_DISCUSSION_VOTE: {
        const auto ePlayer1 = static_cast<PlayerTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0x0483191cu)));
        const auto ePlayer2 = static_cast<PlayerTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0x6f25158bu)));
        const int iVotes = kRequest.GetParameters().GetVariant(0x4adaf2b8u);
        const GameCore::Congress::Discussion * pkDiscussion =
            GameCore::Congress::Manager::Get().FindDiscussion(ePlayer1, ePlayer2);
        if (pkDiscussion)
            GameCore::Congress::Manager::Edit().SubmitVotes(kPlayer.GetID(), *pkDiscussion, iVotes);
        break;
    }
    case Types::WORLD_CONGRESS_DISCUSSION_SELECTION: {
        const auto otherPlayer = static_cast<PlayerTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0xba2f6c9fu)));
        const auto discussion = static_cast<GameCore::DiscussionTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0xfb44138cu)));
        GameCore::Congress::Manager::Edit().SubmitDiscussionDecision(kPlayer.GetID(), otherPlayer, discussion);
        break;
    }
    case Types::WORLD_CONGRESS_INDICATE_DESIRE: {
        const bool wants = kRequest.GetParameters().GetVariant(0xc65a8ea6u);
        Player::Congress::Edit(kPlayer.GetID()).ChangeWantsCongressToMeet(wants);
        break;
    }
    case Types::WORLD_CONGRESS_LOOKED_AT_AVAILABLE: {
        Player::Congress::Edit(kPlayer.GetID()).SetLastTurnConsideredCongress(
            Context::Globals::GetGame()->GetCurrentGameTurn());
        break;
    }
    case Types::WORLD_CONGRESS_SUBMIT_TURN: {
        Player::Congress::Edit(kPlayer.GetID()).SetCongressCompletedTurn(
            Context::Globals::GetGame()->GetCurrentGameTurn());
        break;
    }
    case Types::NAME_CORPORATION: {
        const auto eResource = static_cast<GameCore::ResourceTypes>(
            static_cast<int>(kRequest.GetParameters().GetVariant(0x1c32c6fcu)));
        const char * szName = kRequest.GetParameters().GetVariant(0x71730cc2u);
        GameCore::Game::Economic::Manager & kEconomicManager = GameCore::Game::Economic::Manager::Edit();
        const PlayerTypes ePlayerID = kPlayer.GetID();
        kEconomicManager.SetCorporationName(ePlayerID, eResource, String::BasicU8(szName));
        break;
    }
    default:
        break;
    }

    Reporting::Event::Send(Reporting::Event::Type(0x059d6cc2u, kRequest.m_eType), static_cast<int>(kPlayer.GetID()));
    GameCore::Player::Processor::UpdateEndTurnBlockingState(kPlayer);
}

// Linux XP2 RVA 0x2b577a0
bool Manager::CanStart(BaseHandler * pkHandler, const bool bIsExclusionTest, ResultsType * pkResults) {
    if (!pkHandler) return false;
    return pkHandler->CanStart(bIsExclusionTest, pkResults);
}

// Linux XP2 RVA 0x2b56d60
bool Manager::CanStart(PlayerTypes ePlayer, Types::TypeHash eType, const ParameterMap & kParameters,
                       const bool bIsExclusionTest, ResultsType * pkResults) {
    Request request;
    if (!MakeRequest(ePlayer, eType, kParameters, &request)) return false;
    BaseHandler * handler = CreateHandler(ePlayer, request);
    if (handler) {
        const bool result = handler->CanStart(bIsExclusionTest, pkResults);
        delete handler;
        return result;
    }
    return CanStart(ePlayer, request, bIsExclusionTest, pkResults);
}

// Linux XP2 RVA 0x2b57570
bool Manager::CanStart(PlayerTypes ePlayer, const Request & kRequest, const bool bIsExclusionTest, ResultsType * pkResults) {
    if (!bIsExclusionTest) {
        auto & kPlayer = Context::Globals::GetPlayer(ePlayer);
        if (kPlayer.IsTurnActive() && !Phase::Processor::IsAllowStrategicCommands(ePlayer)) {
            switch (kRequest.m_eType) {
            case Types::RESEARCH:
            case Types::PROGRESS_CIVIC:
            case Types::FOUND_PANTHEON:
            case Types::FOUND_RELIGION:
            case Types::ADD_BELIEF:
            case Types::GIVE_INFLUENCE_TOKEN:
            case Types::LEVY_MILITARY:
            case Types::RETURN_LEVIED_MILITARY:
            case Types::RECRUIT_GREAT_PERSON:
            case Types::REJECT_GREAT_PERSON:
            case Types::PATRONIZE_GREAT_PERSON:
            case Types::UNLOCK_POLICIES:
            case Types::SET_ESCAPE_ROUTE:
            case Types::CHOOSE_ARTIFACT_PLAYER:
            case Types::MOVE_GREAT_WORK:
            case Types::APPOINT_GOVERNOR:
            case Types::ASSIGN_GOVERNOR:
            case Types::PROMOTE_GOVERNOR:
            case Types::COMMEMORATE:
            case Types::COMPLIMENT_PRIDE_MOMENT:
            case Types::REJECT_EMERGENCY:
            case Types::ACCEPT_EMERGENCY:
            case Types::NAME_CORPORATION:
            case Types::HIRE_CLAN:
            case Types::BRIBE_CLAN:
            case Types::RANSOM_CLAN:
            case Types::INCITE_CLAN:
                return false;
            default:
                break;
            }
        }
        if (!kPlayer.IsTurnActive()) return false;

        const auto & kGame = GameCore::Game::GetInstance();
        if (kPlayer.IsHuman() && kGame.IsPaused()) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2b56d50
void GameCore::Player::Operations::Manager::Uninitialize() {
}

// Linux XP2 RVA 0x2b562f0
AutoVariableString Manager::toString(const Request& kRequest) {
    ::String::Buffer<256, ::String::ASCII> name;
    GetKeyNameOrNumber(uint(kRequest.m_eType), name.GetBufferWriter(), name.GetBufferSize());
    AutoVariableString text;
    text.reserve(name.GetLength() + 64);
    text.append_sprintf("InsertMode=%i, %s", kRequest.m_eInsertMode, name.c_str());
    switch (kRequest.m_eType) {
        case Types::RESEARCH:
            if (const auto* variant = kRequest.GetParameters().FindVariant(0x14b7f8a8u)) {
                if (variant->IsArray()) {
                    if (variant->GetElementSize() == sizeof(TechTypes)) {
                        if (const auto* items = variant->GetAs<TechTypes>()) {
                            uint count = variant->GetElementCount();
                            while (count-- > 0)
                                text.append_sprintf(", %s", GameCore::Types::GetName(*items++));
                        }
                    }
                } else {
                    text.append_sprintf(", %s", GameCore::Types::GetName(TechTypes(int(*variant))));
                }
            }
            break;
        case Types::PROGRESS_CIVIC:
            if (const auto* variant = kRequest.GetParameters().FindVariant(0xa60f82f4u)) {
                if (variant->IsArray()) {
                    if (variant->GetElementSize() == sizeof(CivicTypes)) {
                        if (const auto* items = variant->GetAs<CivicTypes>()) {
                            uint count = variant->GetElementCount();
                            while (count-- > 0)
                                text.append_sprintf(", %s", GameCore::Types::GetName(*items++));
                        }
                    }
                } else {
                    text.append_sprintf(", %s", GameCore::Types::GetName(CivicTypes(int(*variant))));
                }
            }
            break;
        case Types::FOUND_PANTHEON:
            text.append_sprintf(", %s", GameCore::Types::GetName(BeliefTypes(int(kRequest.GetParameters().GetVariant(0xa44b2907u)))));
            break;
        case Types::FOUND_RELIGION:
            text.append_sprintf(", %s", GameCore::Types::GetName(ReligionTypes(int(kRequest.GetParameters().GetVariant(0x22a25b8bu)))));
            break;
        case Types::ADD_BELIEF:
            text.append_sprintf(", %s", GameCore::Types::GetName(BeliefTypes(int(kRequest.GetParameters().GetVariant(0xa44b2907u)))));
            break;
        case Types::RECRUIT_GREAT_PERSON:
        case Types::REJECT_GREAT_PERSON:
            text.append_sprintf(", %s", GameCore::Types::GetName(GreatPersonIndividualTypes(int(kRequest.GetParameters().GetVariant(0x385fc342u)))));
            break;
        case Types::PATRONIZE_GREAT_PERSON:
            text.append_sprintf(", %s", GameCore::Types::GetName(GreatPersonIndividualTypes(int(kRequest.GetParameters().GetVariant(0x385fc342u)))));
            text.append_sprintf(", %s", GameCore::Types::GetName(YieldTypes(int(kRequest.GetParameters().GetVariant(0x2b8aba02u)))));
            break;
        case Types::COMMEMORATE:
            text.append_sprintf(", %d", int(kRequest.GetParameters().GetVariant(0x6a475e64u)));
            break;
        case Types::COMPLIMENT_PRIDE_MOMENT:
            text.append_sprintf(", %d", int(kRequest.GetParameters().GetVariant(0xdcbf23c7u)));
            break;
        default: break;
    }
    return text;
}

} // namespace GameCore::Player::Operations

using Handler = GameCore::Player::Operations::HandlerEntry;
using HandlerKey = GameCore::Player::Operations::Types::TypeHash;

// Linux XP2 RVA 0x2b59fd0
template eastl::pair<const HandlerKey, Handler>::pair(const HandlerKey&, const Handler&);

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x2b56970
const char * Manager::GetSafeKeyName(uint uiKey) {
    const char * name = GetKeyName(uiKey);
    return name ? name : "Unknown";
}

} // namespace GameCore::Player::Operations
