#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Resources.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Rules/Placement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.parts/Agreements.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSourceSummary.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/Functions.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.parts/Agreements.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Resources.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreatorArray.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreatorMap.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDeal.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDealList.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDeals.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDealsArray.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDeals.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDealsArray.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDeal.hpp"
#include "Reconstruction/inc/GameCore/Diplomacy/Deal/_INTERNAL/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Captive.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Favor.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDemand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.parts/ExpelOptions.auto.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location1.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.auto.inl"

namespace GameCore::Diplomacy::Deal::Item {
const int CurrentVersion = 1;
}

// Linux XP2 RVA 0x2c6fe80
bool GameCore::Diplomacy::Deal::Item::Cities::HasPossibleValues() const {
    return true;
}

// Linux XP2 RVA 0x2c6fe90
bool GameCore::Diplomacy::Deal::Item::Cities::HasPossibleDurations() const {
    return false;
}

// Linux XP2 RVA 0x2c6fea0
bool GameCore::Diplomacy::Deal::Item::Cities::HasPossibleAmounts() const {
    return false;
}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c6e560
void Cities::SetCityID(uint uiCityID) {
    SetValueType(::Data::TypedVariant(uiCityID));
}

// Linux XP2 RVA 0x2c6e600
void Cities::Enact(uint dealId) {
    Instance::Enact(dealId);
    if (!Player::Manager::GetInstance().IsAlive(m_eFromPlayer) ||
        !Player::Manager::GetInstance().IsAlive(m_eToPlayer)) return;

    City::Instance* pkCity = EditCity();
    if (!pkCity) return;

    if (GetSubType() == 1) {
        pkCity->SetOccupied(false);
        Context::Globals::GetGame()->GetSignals().OnCityCeded.Dispatch(m_eFromPlayer, pkCity);
        return;
    }

    Player::Instance& kFromPlayer = Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
    ::Types::StaticArray<int, 64> tempWarmonger;
    for (GameCore::PlayerTypes playerID : Player::Manager::GetInstance().GetAliveMajorIDs())
        tempWarmonger[static_cast<int>(playerID)] = pkCity->GetLastWarmongerPenalty(playerID);

    if (pkCity->GetOwner() == pkCity->GetOriginalOwner() &&
        pkCity->GetOwner() == pkCity->GetOwnerBeforeOccupation()) {
        pkCity = City::Manager::Transfer(pkCity, m_eToPlayer,
                                         static_cast<GameCore::CityTransferTypes>(0x9368ee51));
    } else {
        pkCity = City::Manager::Transfer(pkCity, m_eToPlayer,
                                         static_cast<GameCore::CityTransferTypes>(0x9368ee51));
        pkCity->SetJustConqueredFrom(m_eFromPlayer);
        Reporting::Notification::Send(m_eToPlayer, 0xdac0133b,
                                      pkCity->GetLocation());
    }

    for (GameCore::PlayerTypes playerID : Player::Manager::GetInstance().GetAliveMajorIDs())
        pkCity->SetLastWarmongerPenalty(playerID, tempWarmonger[static_cast<int>(playerID)]);

    Rules::Placement::Get().ExpelFromCity(
        pkCity->GetComponentID(), Player::Diplomacy::ExpelReason::TRANSFER);
    Context::Globals::GetGame()->GetSignals().OnCityReturned.Dispatch(m_eFromPlayer, pkCity);

    for (GameCore::PlayerTypes playerID : Player::Manager::GetInstance().GetAliveMajorIDs())
        pkCity->SetLastWarmongerPenalty(playerID, 0);
    SetCityID(static_cast<uint>(-1));
    (void)kFromPlayer;
}

// Linux XP2 RVA 0x2c6eaa0
GameCore::Diplomacy::Deal::ValidationResult Cities::IsValid(
    const GameCore::Diplomacy::Deal::Instance* pkDeal,
    GameCore::Diplomacy::Deal::ResultsType* pkResults) const {
    auto eResult = Instance::IsValid(pkDeal, pkResults);
    if (eResult == ValidationResult::VALID) {
        const City::Instance* pkCity = GetCity();
        if (!pkCity) {
            if (pkResults) {
                Localization::String szString = Localization::Lookup("LOC_DEAL_CITY_NOT_FOUND");
                Reporting::AddString(*pkResults, 0x87150719, szString);
            }
            return ValidationResult::INVALID;
        }

        if (pkCity->IsOriginalCapital() && !pkCity->IsOccupied(true) &&
            Player::Manager::GetInstance().GetPlayer(pkCity->GetOriginalOwner()).IsMajor()) {
            return ValidationResult::INVALID;
        }

        if (GetSubType() == 1 && pkCity->GetOwnerBeforeOccupation() != GetFromPlayer()) {
            return ValidationResult::INVALID;
        }

        if (pkDeal) {
            for (ItemArray::const_iterator itr = pkDeal->GetItems().begin();
                 itr != pkDeal->GetItems().end(); ++itr) {
                if (itr->get() != this && (*itr)->GetType() == GetType()) {
                    if (static_cast<const Cities*>(itr->get())->GetCity() == pkCity) {
                        if (pkResults) {
                            Localization::String szString =
                                Localization::Lookup("LOC_DEAL_CITY_DUPLICATE");
                            Reporting::AddString(*pkResults, 0x87150719, szString);
                        }
                        return ValidationResult::INVALID;
                    }
                }
            }
        }
    }
    return eResult;
}

// Linux XP2 RVA 0x2c6ecc0
void Cities::Read(Serialization::IStream& kLoadFrom) {
    Instance::Read(kLoadFrom);
    int version;
    kLoadFrom >> version;
}

// Linux XP2 RVA 0x2c6ece0
void Cities::Write(Serialization::OStream& kSaveTo) {
    Instance::Write(kSaveTo);
    kSaveTo << CurrentVersion;
}

// Linux XP2 RVA 0x2c6ed00
Cities* Cities::Create() {
    return new (Platform::GetMemBlockType(),
                C6_SRC_XP2_COMMON_DIPLOMACY_DEALS("Deal_Item_Cities.cpp"),
                0xf2, 0x33, 0) Cities();
}

// Linux XP2 RVA 0x2c6ed70
void Cities::CreatePossible(const GameCore::Diplomacy::Deal::Instance* pkForDeal,
                            GameCore::PlayerTypes eFromPlayer,
                            GameCore::PlayerTypes eToPlayer,
                            uint uiSubType,
                            GameCore::Diplomacy::Deal::ItemArray& kItems) {
    if (!Player::Manager::GetInstance().IsAlive(eFromPlayer)) return;
    if (!Player::Manager::GetInstance().IsAlive(eToPlayer)) return;

    const Player::Instance& kFromPlayer = Player::Manager::GetInstance().GetPlayer(eFromPlayer);
    bool bIsPeaceDeal = false;
    if (pkForDeal) {
        const auto* pkPeaceAgreement = pkForDeal->FindItemByType(
            eFromPlayer, eToPlayer, Types::AGREEMENTS, 0x209afa81);
        bIsPeaceDeal = pkPeaceAgreement && pkPeaceAgreement->IsLocked();
    }

    for (auto itr = kFromPlayer.GetCities().Begin(); itr != kFromPlayer.GetCities().End(); ++itr) {
        if (itr->IsDelayedDeath()) continue;
        if (itr->IsTransferring()) continue;
        if (!itr->GetDistricts().GetNumDistricts(false, false, false, false, false)) continue;

        bool cityIsDamaged =
            itr->GetDistrict().GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) > 0 ||
            itr->GetDistrict().GetDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER) > 0;
        if (!cityIsDamaged) {
            for (const unsigned int cityDistrictId : itr->GetDistricts()) {
                auto* const cityDistrict = kFromPlayer.GetDistricts().Find(cityDistrictId);
                if (!cityDistrict || cityDistrict->IsCityCenter()) continue;
                if (cityDistrict->GetMaxDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON) <= 0)
                    continue;
                cityIsDamaged |=
                    cityDistrict->GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON) > 0 ||
                    cityDistrict->GetDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER) > 0;
            }
        }

        if (!itr->IsCapital() &&
            (!itr->IsOccupied(true) || itr->GetOwnerBeforeOccupation() != eToPlayer)) {
            if (((cityIsDamaged && !bIsPeaceDeal) || itr->IsOccupied(true)) &&
                itr->GetOwnerBeforeOccupation() != eToPlayer)
                continue;

            Cities* pkItem = Create();
            pkItem->SetPlayers(eFromPlayer, eToPlayer);
            pkItem->SetCityID(itr->GetID());
            pkItem->SetSubType(2);
            kItems.push_back(GameCore::Diplomacy::Deal::ItemRef(pkItem));
        }
    }

    const Player::Instance& kToPlayer = Player::Manager::GetInstance().GetPlayer(eToPlayer);
    for (auto itr = kToPlayer.GetCities().Begin(); itr != kToPlayer.GetCities().End(); ++itr) {
        if (!itr->IsOccupied(true) ||
            itr->GetOwnerBeforeOccupation() == eFromPlayer) {
            Cities* pkOccupiedCity = Create();
            pkOccupiedCity->SetPlayers(eFromPlayer, eToPlayer);
            pkOccupiedCity->SetCityID(itr->GetID());
            pkOccupiedCity->SetSubType(1);
            kItems.push_back(GameCore::Diplomacy::Deal::ItemRef(pkOccupiedCity));
        }
    }
    (void)uiSubType;
}

// Linux XP2 RVA 0x2c6f270
void Cities::SetPossibleTableItems(lua_State* L, GameCore::PlayerTypes aiPlayer) {
    if (!Player::Manager::GetInstance().IsValid(m_eFromPlayer)) return;
    if (!Player::Manager::GetInstance().IsValid(m_eToPlayer)) return;
    const City::Instance* city = GetCity();
    if (!city) return;

    Instance::SetPossibleTableItems(L, aiPlayer);
    lua_pushinteger(L, GetCityID());
    lua_setfield(L, -2, "ForType");

    Localization::String szTypeName;
    Localization::String szTypeNameToolTip;
    const GameCore::Player::Instance& kFromPlayer =
        Player::Manager::GetInstance().GetPlayer(m_eFromPlayer);
    const GameCore::Player::Instance& kToPlayer =
        Player::Manager::GetInstance().GetPlayer(m_eToPlayer);
    if (GetSubType() == 0 || GetSubType() == 2) {
        if (city->IsOccupied(true)) {
            szTypeName = Localization::Lookup("LOC_DIPLOMACY_DEAL_RETURN_CITY");
            szTypeName << city->GetName();
            szTypeNameToolTip = Localization::Lookup("LOC_DIPLOMACY_DEAL_RETURN_CITY_TOOLTIP");
            szTypeNameToolTip << city->GetName();
            szTypeNameToolTip << kToPlayer.GetConfiguration().GetLeaderName();
        } else {
            szTypeName = city->GetName();
        }
    } else if (GetSubType() == 1) {
        szTypeName = Localization::Lookup("LOC_DIPLOMACY_DEAL_CEDE_CITY");
        szTypeName << city->GetName();
        szTypeNameToolTip = Localization::Lookup("LOC_DIPLOMACY_DEAL_CEDE_CITY_TOOLTIP");
        szTypeNameToolTip << city->GetName();
        szTypeNameToolTip << kToPlayer.GetConfiguration().GetLeaderName();
    }

    if (szTypeName.IsEmpty()) {
        lua_pushnil(L);
    } else {
        lua_pushstring(L, szTypeName.toUTF8());
    }
    lua_setfield(L, -2, "ForTypeName");
    if (szTypeNameToolTip.IsEmpty()) {
        lua_pushnil(L);
    } else {
        lua_pushstring(L, szTypeNameToolTip.toUTF8());
    }
    lua_setfield(L, -2, "ForTypeNameToolTip");
    (void)kFromPlayer;
}

// Linux XP2 RVA 0x2c6f660
GameCore::Player::CityID Cities::GetCityComponentID() const {
    if ((GetSubType() == 0 || GetSubType() == 2) &&
        Player::Manager::GetInstance().IsValid(m_eFromPlayer))
        return GameCore::Player::CityID(m_eFromPlayer, GetCityID());
    if (GetSubType() == 1 && Player::Manager::GetInstance().IsValid(m_eToPlayer))
        return GameCore::Player::CityID(m_eToPlayer, GetCityID());
    return GameCore::Player::CityID();
}

// Linux XP2 RVA 0x2c6f700
void Cities::OnRemoveFromDeal(GameCore::Diplomacy::Deal::Instance* pkParentDeal) {
    const City::Instance* city = GetCity();
    if (!city || !city->IsOccupied(true) || pkParentDeal->FindEquivalent(*this, nullptr)) return;

    Cities* reverse = Create();
    reverse->SetPlayers(GetToPlayer(), GetFromPlayer());
    reverse->SetCityID(city->GetID());
    if (city->GetOwner() == GetFromPlayer()) reverse->SetSubType(1);
    pkParentDeal->AddItem(reverse);
}

// Linux XP2 RVA 0x2c6f7c0
void Cities::SetValueType(const Instance::ValueType& kValue) {
    const uint translated = TranslateValueType(
        GetSubType(), static_cast<uint>(kValue));
    m_kParameters.SetVariant(0x234988cfu, translated);
}

// Linux XP2 RVA 0x2c6fa20
void Cities::MakeAssociated(GameCore::Diplomacy::Deal::ItemArray& kList) const {
    if (GetSubType() == 1) return;

    {
        Player::ResourceSourceSummaryArray kResources;
        Player::Manager::GetInstance().GetPlayer(GetFromPlayer()).GetResources().GetResourcesExtractedByCity(GetCityID(), kResources);
        if (kResources.size()) {
            for (Player::ResourceSourceSummary& kResource : kResources) {
                if (Resources::CanTrade(kResource.m_eResource)) {
                    GameCore::Diplomacy::Deal::ItemRef kItem =
                        GameCore::Diplomacy::Deal::Manager::CreateDealItem(Types::RESOURCES);
                    if (kItem) {
                        kItem->SetPlayers(GetFromPlayer(), GetToPlayer());
                        kItem->SetLocked(true);
                        kItem->SetParentID(GetID());
                        static_cast<Resources&>(*kItem).SetResource(kResource.m_eResource);
                        kItem->SetAmount(kResource.m_iResourceAmount);
                        ValidateAssociated(*kItem);
                        kList.push_back(GameCore::Diplomacy::Deal::ItemRef(kItem.release()));
                    }
                }
            }
        }
    }

    Player::Culture::GreatWorkList kGreatWorks;
    Player::Manager::GetInstance().GetPlayer(GetFromPlayer()).GetCulture().GetGreatWorksInCity(GetCityID(), kGreatWorks);
    if (kGreatWorks.size()) {
        for (GameCore::GreatWorkListIndex& eGreatWorkIndex : kGreatWorks) {
            GameCore::Diplomacy::Deal::ItemRef kItem =
                GameCore::Diplomacy::Deal::Manager::CreateDealItem(Types::GREATWORK);
            if (kItem) {
                kItem->SetPlayers(GetFromPlayer(), GetToPlayer());
                kItem->SetLocked(true);
                kItem->SetParentID(GetID());
                static_cast<GreatWork&>(*kItem).SetGreatWorkIndex(eGreatWorkIndex);
                ValidateAssociated(*kItem);
                kList.push_back(GameCore::Diplomacy::Deal::ItemRef(kItem.release()));
            }
        }
    }
}

// Linux XP2 RVA 0x2c6f6f0
bool Cities::IsMutuallyExclusiveWith(const GameCore::Diplomacy::Deal::Item::Instance & other) const { return IsEquivalent(other); }

// Linux XP2 RVA 0x2c6e8d0
City::Instance* Cities::EditCity() {
    if ((GetSubType() == 0 || GetSubType() == 2) && Player::Manager::GetInstance().IsValid(m_eFromPlayer))
        return Player::Manager::GetInstance().GetPlayer(m_eFromPlayer).GetCities().Find(GetCityID());
    if (GetSubType() == 1 && Player::Manager::GetInstance().IsValid(m_eToPlayer))
        return Player::Manager::GetInstance().GetPlayer(m_eToPlayer).GetCities().Find(GetCityID());
    return nullptr;
}

// Linux XP2 RVA 0x2c6ea00
const City::Instance* Cities::GetCity() const {
    if ((GetSubType() == 0 || GetSubType() == 2) && Player::Manager::GetInstance().IsValid(m_eFromPlayer))
        return Player::Manager::GetInstance().GetPlayer(m_eFromPlayer).GetCities().Find(GetCityID());
    if (GetSubType() == 1 && Player::Manager::GetInstance().IsValid(m_eToPlayer))
        return Player::Manager::GetInstance().GetPlayer(m_eToPlayer).GetCities().Find(GetCityID());
    return nullptr;
}

// Linux XP2 RVA 0x2c6f600
bool Cities::IsEquivalent(const Instance& other) const {
    if (GetType() == other.GetType()) {
        if (GetCityComponentID() == static_cast<const Cities&>(other).GetCityComponentID())
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c6fe00
bool Cities::ValidateAssociated(Instance& child) const {
    if (child.GetParentID() == GetID()) {
        child.SetLocked(true);
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c6e970
const char* Cities::ItemDescription(char* pszBuffer, size_t uiBufferSize) const {
    if (reinterpret_cast<std::uintptr_t>(pszBuffer) <= 0) return pszBuffer;
    *pszBuffer = '\0';
    if (const auto* city = GetCity()) {
        Platform::snprintf(pszBuffer, uiBufferSize, "%s %s", city->GetName(),
                           GetSubType() == 1 ? "Ceded" : "Traded");
    } else {
        Platform::strcpy_s(pszBuffer, uiBufferSize, "City");
    }
    return pszBuffer;
}

// Linux XP2 RVA 0x2c6f800
const char* Cities::GetValueTypeID(char* pszBuffer, size_t uiBufferSize) {
    if (reinterpret_cast<std::uintptr_t>(pszBuffer) > 0) {
        *pszBuffer = '\0';
        Platform::strcpy_s(pszBuffer, uiBufferSize, "CITY");
        return pszBuffer;
    }
    return pszBuffer;
}

// Linux XP2 RVA 0x2c6f830
const char* Cities::GetValueTypeNameID(char* pszBuffer, size_t uiBufferSize) {
    if (reinterpret_cast<std::uintptr_t>(pszBuffer) > 0) {
        *pszBuffer = '\0';
        if ((GetSubType() == 0 || GetSubType() == 2) &&
            Player::Manager::GetInstance().IsValid(m_eFromPlayer)) {
            if (const auto* city = GetCity()) {
                if (city->IsOccupied(true)) {
                    Localization::String szTypeName;
                    szTypeName = Localization::Lookup("LOC_DIPLOMACY_DEAL_RETURN_CITY");
                    szTypeName << city->GetName();
                    Platform::strcpy_s(pszBuffer, uiBufferSize, szTypeName.toUTF8());
                } else {
                    Platform::strcpy_s(pszBuffer, uiBufferSize, city->GetName());
                }
            }
        } else if (GetSubType() == 1 && Player::Manager::GetInstance().IsValid(m_eToPlayer)) {
            if (const auto* city = GetCity()) {
                Localization::String szTypeName;
                szTypeName = Localization::Lookup("LOC_DIPLOMACY_DEAL_CEDE_CITY");
                szTypeName << city->GetName();
                Platform::strcpy_s(pszBuffer, uiBufferSize, szTypeName.toUTF8());
            }
        }
        return pszBuffer;
    }
    return pszBuffer;
}

// Linux XP2 RVA 0x3c00524
uint Cities::ms_uiTypeHash = 0xd384eeb7;

// Linux XP2 RVA 0x2c6f5f0
Types Cities::GetValueCategory() const { return Types::CITIES; }

// Linux XP2 RVA 0x2c6ec80
Instance& Cities::operator=(const Instance& rhs) {
    if (this != &rhs && GetType() == rhs.GetType()) {
        Instance::operator=(rhs);
    }
    return *this;
}

// Linux XP2 RVA 0x2c6e510
Cities::Cities() { SetCityID(~0u); }

// Linux XP2 RVA 0x2c6e5f0
void Cities::DoTurn(uint dealId) {}

} // namespace GameCore::Diplomacy::Deal::Item
