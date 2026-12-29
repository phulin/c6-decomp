#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.parts/Agreements.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_War.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action_SetWarState.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "Reconstruction/src/String/Buffer.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Cities.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_DeclareWar.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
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
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.parts/Agreements.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Captive.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Favor.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDemand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Platform/Functions.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.auto.inl"
#include "Reconstruction/auto/GameCore/Diplomacy/Deal/Item/Functions.inl"

namespace Data {
Serialization::IStream& operator>>(Serialization::IStream&, TypedVariantMap&);
Serialization::OStream& operator<<(Serialization::OStream&, const TypedVariantMap&);
}

namespace GameCore::Diplomacy::Deal::Item {
bool IsActionTypeAlliance(ActionTypes);
}

// Linux XP2 RVA 0x2c6d440
bool GameCore::Diplomacy::Deal::Item::Agreements::HasPossibleDurations() const {
    return false;
}

// Linux XP2 RVA 0x2c6d450
bool GameCore::Diplomacy::Deal::Item::Agreements::HasPossibleAmounts() const {
    return false;
}

namespace GameCore::Diplomacy::Deal::Item {

// Linux XP2 RVA 0x2c6d3f0
bool Agreements::HasPossibleValues() const {
    if (GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT ||
        GetAgreementType() == AgreementTypes::JOINT_WAR ||
        GetAgreementType() == AgreementTypes::THIRD_PARTY_WAR ||
        GetAgreementType() == AgreementTypes::ALLIANCE)
        return true;
    return false;
}

// Linux XP2 RVA 0x2c6b100
void Agreements::Revoke() {
    if (!Game::GetInstance().IsInitialized() || m_iEnactTurn < 0) return;
    m_iEnactTurn = -1;
    auto& from = Context::Globals::GetPlayer(GetFromPlayer());
    auto& to = Context::Globals::GetPlayer(GetToPlayer());
    const auto type = GetAgreementType();
    if (type == AgreementTypes::RESEARCH_AGREEMENT) {
        to.EditDiplomacy().SetResearchAgreementTech(from.GetID(), TechTypes::NO_TECH);
        return;
    }
    if (type == AgreementTypes::JOINT_WAR) {
        const auto target = static_cast<PlayerTypes>(static_cast<int>(GetValueType()));
        to.EditDiplomacy().SetFightingJointWar(target, PlayerTypes::NO_PLAYER);
        return;
    }
    if (type == AgreementTypes::DEFENSIVE_PACT) {
        to.EditDiplomacy().SetHasDefensivePact(from.GetID(), false);
        return;
    }
    if (type == AgreementTypes::THIRD_PARTY_WAR) {
        const auto target = static_cast<PlayerTypes>(static_cast<int>(GetValueType()));
        from.EditDiplomacy().SetFightingJointWar(target, PlayerTypes::NO_PLAYER);
        to.EditDiplomacy().SetFightingJointWar(target, PlayerTypes::NO_PLAYER);
        return;
    }
    if (type == AgreementTypes::OPEN_BORDERS)
        to.EditDiplomacy().SetHasOpenBordersFrom(from.GetID(), false);
}

// Linux XP2 RVA 0x2c6bcc0
bool Agreements::IsEquivalent(const Instance& other) const {
    if (!Instance::IsEquivalent(other) &&
        (!IsBidirectional() || GetType() != other.GetType() || GetSubType() != other.GetSubType()))
        return false;
    return true;
}

// Linux XP2 RVA 0x2c6bd30
bool Agreements::IsMutuallyExclusiveWith(const Instance& other) const {
    return IsBidirectional() && IsEquivalent(other) &&
           other.GetSubType() != static_cast<uint>(AgreementTypes::MAKE_PEACE);
}

// Linux XP2 RVA 0x2c6d840
bool Agreements::IsAssociatedWith(const Instance& other) const {
    if (other.GetType() == GetType() && other.IsBidirectional() &&
        other.GetToPlayer() == GetFromPlayer() && other.GetFromPlayer() == GetToPlayer() &&
        static_cast<const Agreements&>(other).GetAgreementType() == GetAgreementType())
        return true;

    if (GetAgreementType() == AgreementTypes::MAKE_PEACE &&
        other.GetType() == static_cast<uint>(Types::CITIES)) {
        if (static_cast<const Cities&>(other).GetCity()->IsOccupied(true)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c6d900
bool Agreements::ValidateAssociated(Instance& other) const {
    if (other.GetType() == GetType()) {
        auto& reverse = static_cast<Agreements&>(other);
        reverse.SetPlayers(GetToPlayer(), GetFromPlayer());
        reverse.EditParameters().Copy(GetParameters(), nullptr, false);
        reverse.SetAgreementType(GetAgreementType());
        reverse.SetValueType(GetValueType());
        reverse.SetDuration(GetDuration());
        reverse.SetLocked(IsLocked());
        return true;
    }
    return GetAgreementType() == AgreementTypes::MAKE_PEACE &&
               other.GetType() == static_cast<uint>(Types::CITIES) &&
               static_cast<const Cities&>(other).GetCity()->IsOccupied(true);
}

const int CurrentVersion = 2;
const int CurrentParameterVersion = 1;

// Linux XP2 RVA 0x2c6b280
void Agreements::DoTurn(uint dealId) {
    if (IsStillValid()) {
        if (!IsExpired()) return;
        if (GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT) {
            GameCore::Player::Instance& kFromPlayer =
                Context::Globals::GetPlayer(GetFromPlayer());
            const GameCore::TechTypes eTech = static_cast<GameCore::TechTypes>(
                GameCore::Types::GetIndex(static_cast<GameCore::TechTypes>(static_cast<int>(GetValueType()))));
            if (!kFromPlayer.GetTechs().HasBoostBeenTriggered(eTech))
                kFromPlayer.EditTechs().TriggerBoost(eTech, GameCore::BOOST_SOURCE_RESEARCH_AGREEMENT);

            GameCore::Player::Instance& kToPlayer =
                Context::Globals::GetPlayer(GetToPlayer());
            if (!kToPlayer.GetTechs().HasBoostBeenTriggered(eTech))
                kToPlayer.EditTechs().TriggerBoost(eTech, GameCore::BOOST_SOURCE_RESEARCH_AGREEMENT);
        }
    }
    Revoke();
    (void)dealId;
}

// Linux XP2 RVA 0x2c6b380
void Agreements::Enact(uint dealId) {
    GameCore::Player::Instance& kFromPlayer =
        Context::Globals::GetPlayer(GetFromPlayer());
    GameCore::Player::Instance& kToPlayer =
        Context::Globals::GetPlayer(GetToPlayer());

    switch (GetAgreementType()) {
    case AgreementTypes::DEFENSIVE_PACT:
        kToPlayer.EditDiplomacy().SetHasDefensivePact(kFromPlayer.GetID(), true);
        break;
    case AgreementTypes::MAKE_PEACE:
        if (kFromPlayer.GetDiplomacy().IsAtWarWith(kToPlayer.GetID()))
            kFromPlayer.EditDiplomacy().MakePeaceWith(kToPlayer.GetID(), false);
        break;
    case AgreementTypes::ALLIANCE: {
        const GameCore::PlayerTypes eFromPlayer = kFromPlayer.GetID();
        kToPlayer.EditDiplomacy().SetHasAllied(eFromPlayer, static_cast<GameCore::AllianceTypes>(
            GameCore::Types::GetIndex(static_cast<GameCore::AllianceTypes>(
                static_cast<int>(GetValueType())))));
        break;
    }
    case AgreementTypes::JOINT_WAR: {
        const GameCore::PlayerTypes eTargetPlayer =
            static_cast<GameCore::PlayerTypes>(static_cast<int>(GetValueType()));
        kFromPlayer.EditDiplomacy().SetFightingJointWar(eTargetPlayer, kToPlayer.GetID());
        kToPlayer.EditDiplomacy().SetFightingJointWar(eTargetPlayer, kFromPlayer.GetID());
        GameCore::WarTypes JointWarType;
        if (GetParameters().FindVariant(0xc9f3bfe3u))
            JointWarType = static_cast<GameCore::WarTypes>(static_cast<uint>(
                GetParameters().GetVariant(0xc9f3bfe3u)));
        else
            JointWarType = static_cast<GameCore::WarTypes>(0x1d3fe969u);
        GameCore::Diplomacy::Manager::SendAction(
            GameCore::Diplomacy::Action::SetWarState::Create(
                kFromPlayer.GetID(), eTargetPlayer, JointWarType, true));
        GameCore::Diplomacy::Manager::SendAction(
            GameCore::Diplomacy::Action::SetWarState::Create(
                kToPlayer.GetID(), eTargetPlayer, JointWarType, true));
        break;
    }
    case AgreementTypes::THIRD_PARTY_WAR: {
        const GameCore::PlayerTypes eWarTargetPlayer =
            static_cast<GameCore::PlayerTypes>(static_cast<int>(GetValueType()));
        GameCore::WarTypes ThirdPartyWarType;
        if (GetParameters().FindVariant(0xc9f3bfe3u))
            ThirdPartyWarType = static_cast<GameCore::WarTypes>(static_cast<uint>(
                GetParameters().GetVariant(0xc9f3bfe3u)));
        else
            ThirdPartyWarType = static_cast<GameCore::WarTypes>(0x4396d725u);
        GameCore::Diplomacy::Manager::SendAction(
            GameCore::Diplomacy::Action::SetWarState::Create(
                kFromPlayer.GetID(), eWarTargetPlayer, ThirdPartyWarType, true));
        break;
    }
    case AgreementTypes::OPEN_BORDERS:
        kToPlayer.EditDiplomacy().SetHasOpenBordersFrom(kFromPlayer.GetID(), true);
        break;
    case AgreementTypes::RESEARCH_AGREEMENT: {
        const GameCore::TechTypes eTech = static_cast<GameCore::TechTypes>(
            GameCore::Types::GetIndex(static_cast<GameCore::TechTypes>(
                static_cast<int>(GetValueType()))));
        kFromPlayer.EditDiplomacy().SetResearchAgreementTech(kToPlayer.GetID(), eTech);
        const int iDuration = kFromPlayer.GetDiplomacy().ComputeResearchAgreementTurns(
            kToPlayer.GetID(), eTech);
        SetDuration(iDuration);
        break;
    }
    default:
        break;
    }
    Instance::Enact(dealId);
}

// Linux XP2 RVA 0x2c6b7c0
GameCore::Diplomacy::Deal::ValidationResult Agreements::IsValid(
    const GameCore::Diplomacy::Deal::Instance* pkDeal,
    GameCore::Diplomacy::Deal::ResultsType* pkResults) const {
    auto eResult = Instance::IsValid(pkDeal, pkResults);
    if (eResult == ValidationResult::VALID) {
        if (GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT) {
            if (GameCore::Types::GetIndex(static_cast<TechTypes>(static_cast<int>(GetValueType()))) ==
                TechTypes::NO_TECH) {
                eResult = ValidationResult::MISSING_DEPENDENCY;
            }
        } else if (IsActionTypeAlliance(GetAgreementType())) {
            AllianceTypes iIndex = GameCore::Types::GetIndex(
                static_cast<AllianceTypes>(static_cast<int>(GetValueType())));
            if (iIndex != AllianceTypes::NO_ALLIANCE) {
                Player::Instance& kFromPlayer = Context::Globals::GetPlayer(GetFromPlayer());
                Player::Instance& kToPlayer = Context::Globals::GetPlayer(GetToPlayer());
                if (kFromPlayer.GetDiplomacy().GetPlayerWithAllianceType(iIndex) != PlayerTypes::NO_PLAYER ||
                    kToPlayer.GetDiplomacy().GetPlayerWithAllianceType(iIndex) != PlayerTypes::NO_PLAYER ||
                    !kFromPlayer.GetDiplomacy().HasDeclaredFriendship(GetToPlayer())) {
                    eResult = ValidationResult::INVALID;
                }
            } else {
                eResult = ValidationResult::MISSING_DEPENDENCY;
            }
        } else if (GetAgreementType() == AgreementTypes::JOINT_WAR) {
            PlayerTypes eWarWithPlayer = static_cast<PlayerTypes>(static_cast<int>(GetValueType()));
            const auto& gameDiplomacy = Game::DiplomaticRelations::Get();

            if (!Player::Manager::GetInstance().IsValid(eWarWithPlayer) ||
                !Player::Manager::GetInstance().IsAlive(eWarWithPlayer) ||
                !Player::Manager::GetInstance().IsMajor(eWarWithPlayer)) {
                eResult = ValidationResult::MISSING_DEPENDENCY;
            } else if (gameDiplomacy.IsAtWar(GetFromPlayer(), eWarWithPlayer) ||
                       gameDiplomacy.IsAtWar(GetToPlayer(), eWarWithPlayer)) {
                eResult = ValidationResult::INVALID;
            } else {
                const Player::Instance& kFromPlayer =
                    Player::Manager::GetInstance().GetPlayer(GetFromPlayer());
                if (!kFromPlayer.GetDiplomacy().IsDealItemValid(*this)) {
                    eResult = ValidationResult::INVALID;
                }
            }
        } else if (GetAgreementType() == AgreementTypes::THIRD_PARTY_WAR) {
            PlayerTypes eWarWithPlayer = static_cast<PlayerTypes>(static_cast<int>(GetValueType()));
            const auto& gameDiplomacy = Game::DiplomaticRelations::Get();

            if (!Player::Manager::GetInstance().IsValid(eWarWithPlayer) ||
                !Player::Manager::GetInstance().IsAlive(eWarWithPlayer) ||
                !Player::Manager::GetInstance().IsMajor(eWarWithPlayer)) {
                eResult = ValidationResult::MISSING_DEPENDENCY;
            } else if (!gameDiplomacy.IsAtWar(GetFromPlayer(), eWarWithPlayer) ||
                       !gameDiplomacy.IsAtWar(GetToPlayer(), eWarWithPlayer)) {
                const Player::Instance& kFromPlayer =
                    Player::Manager::GetInstance().GetPlayer(GetFromPlayer());
                const Player::Instance& kToPlayer =
                    Player::Manager::GetInstance().GetPlayer(GetToPlayer());
                (void)kToPlayer;
                if (!kFromPlayer.GetDiplomacy().IsDealItemValid(*this)) {
                    eResult = ValidationResult::INVALID;
                }
            } else {
                eResult = ValidationResult::INVALID;
            }
        }
    }
    return eResult;
}

// Linux XP2 RVA 0x2c6bad0
bool Agreements::IsStillValid() const {
    if (GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT) {
        GameCore::Player::Instance& kFromPlayer = Context::Globals::GetPlayer(GetFromPlayer());
        GameCore::TechTypes eTech = static_cast<GameCore::TechTypes>(
            GameCore::Types::GetIndex(static_cast<GameCore::TechTypes>(
                static_cast<int>(GetValueType()))));
        if (kFromPlayer.GetTechs().HasBoostBeenTriggered(eTech) || kFromPlayer.GetTechs().HasTech(eTech))
            return false;
        GameCore::Player::Instance& kToPlayer = Context::Globals::GetPlayer(GetToPlayer());
        if (kToPlayer.GetTechs().HasBoostBeenTriggered(eTech) || kToPlayer.GetTechs().HasTech(eTech))
            return false;
    } else if (GetAgreementType() == AgreementTypes::JOINT_WAR) {
        const GameCore::PlayerTypes eWarWithPlayer =
            static_cast<GameCore::PlayerTypes>(static_cast<int>(GetValueType()));
        GameCore::Player::Instance& kFromPlayer = Context::Globals::GetPlayer(GetFromPlayer());
        if (!kFromPlayer.GetDiplomacy().IsAtWarWith(eWarWithPlayer)) return false;
        GameCore::Player::Instance& kToPlayer = Context::Globals::GetPlayer(GetToPlayer());
        if (!kToPlayer.GetDiplomacy().IsAtWarWith(eWarWithPlayer)) return false;
    } else if (GetAgreementType() == AgreementTypes::THIRD_PARTY_WAR) {
        const GameCore::PlayerTypes eWarWithPlayer =
            static_cast<GameCore::PlayerTypes>(static_cast<int>(GetValueType()));
        GameCore::Player::Instance& kFromPlayer = Context::Globals::GetPlayer(GetFromPlayer());
        if (!kFromPlayer.GetDiplomacy().IsAtWarWith(eWarWithPlayer)) return false;
        GameCore::Player::Instance& kToPlayer = Context::Globals::GetPlayer(GetToPlayer());
        if (!kToPlayer.GetDiplomacy().IsAtWarWith(eWarWithPlayer)) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2c6bd80
void Agreements::Read(Serialization::IStream& kLoadFrom) {
    Instance::Read(kLoadFrom);
    int iVersion;
    kLoadFrom >> iVersion;
    if (iVersion == 1) {
        AgreementTypes eAgreementType;
        Serialization::EnumFromStream(kLoadFrom, eAgreementType);
        m_uiSubType = static_cast<uint>(eAgreementType);
    }
}

// Linux XP2 RVA 0x2c6bdc0
void Agreements::Write(Serialization::OStream& kSaveTo) {
    Instance::Write(kSaveTo);
    kSaveTo << CurrentVersion;
}

// Linux XP2 RVA 0x2c6bde0
void Agreements::ReadParameters(Serialization::IStream& kLoadFrom) {
    int iVersion;
    kLoadFrom >> iVersion;
    kLoadFrom >> m_kParameters;
    if (GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT) {
        SetValueType(Data::TypedVariant(static_cast<int>(GameCore::Types::GetIndex(
            static_cast<GameCore::TechTypes>(static_cast<int>(GetValueType()))))));
    }
}

// Linux XP2 RVA 0x2c6be80
void Agreements::WriteParameters(Serialization::OStream& kSaveTo) {
    Data::TypedVariantMap kTemp(m_kParameters);
    if (GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT) {
        kTemp.SetVariant(0x234988cfu, static_cast<int>(GameCore::Types::GetHash(
            static_cast<GameCore::TechTypes>(static_cast<int>(GetValueType())))));
    }
    kSaveTo << CurrentParameterVersion;
    Data::operator<<(kSaveTo, kTemp);
}

// Linux XP2 RVA 0x2c6bf60
Agreements* Agreements::Create() {
    return new (Platform::GetMemBlockType(),
                C6_SRC_XP2_COMMON_DIPLOMACY_DEALS("Deal_Item_Agreements.cpp"),
                0x1e4, 0x33, 0) Agreements();
}

// Linux XP2 RVA 0x2c6c0f0
void Agreements::CreatePossible(const GameCore::Diplomacy::Deal::Instance* pkForDeal,
                                GameCore::PlayerTypes eFromPlayer,
                                GameCore::PlayerTypes eToPlayer,
                                uint uiSubType,
                                GameCore::Diplomacy::Deal::ItemArray& kItems) {
    const GameCore::Definition::DiplomaticActionCollection& kDiploActions =
        GameCore::Definitions::GetDiplomaticActionDefinitions();
    if (!GameCore::Player::Manager::GetInstance().IsAlive(eFromPlayer) ||
        !GameCore::Player::Manager::GetInstance().IsAlive(eToPlayer)) return;

    const GameCore::Player::Instance& kFromPlayer =
        GameCore::Player::Manager::GetInstance().GetPlayer(eFromPlayer);
    const GameCore::Player::Instance& kToPlayer =
        GameCore::Player::Manager::GetInstance().GetPlayer(eToPlayer);

    switch (uiSubType) {
    case 0: {
        for (auto itr = kDiploActions.begin(); itr != kDiploActions.end(); ++itr) {
            GameCore::Definition::DiplomaticActionReference kAction = *itr;
            if (!kAction->IsAgreement()) continue;
            AgreementTypes eType = static_cast<AgreementTypes>(kAction->GetTypeHash());
            if (GameCore::Diplomacy::Deal::Manager::FindDealItemByType(
                    eFromPlayer, eToPlayer, GameCore::Diplomacy::Deal::Item::Types::AGREEMENTS,
                    static_cast<uint>(eType)))
                continue;
            if (!kFromPlayer.GetDiplomacy().IsDiplomaticActionValid(
                    static_cast<GameCore::AI::DiplomaticActions>(kAction->GetCollectionIndex()),
                    eToPlayer, kFromPlayer.IsHuman(), false, false, nullptr, true))
                continue;

            bool bAdd = true;
            switch (eType) {
            case AgreementTypes::RESEARCH_AGREEMENT: {
                Agreements kTemp;
                kTemp.SetAgreementType(AgreementTypes::RESEARCH_AGREEMENT);
                kTemp.SetPlayers(eFromPlayer, eToPlayer);
                bAdd = false;
                const GameCore::Definition::TechnologyCollection& kTechnologies =
                    GameCore::Definitions::GetTechnologyDefinitions();
                for (const auto* kTech : kTechnologies) {
                    kTemp.SetValueType(Data::TypedVariant(kTech->GetCollectionIndex()));
                    if (kFromPlayer.GetDiplomacy().IsDealItemValid(kTemp)) {
                        bAdd = true;
                        break;
                    }
                }
                break;
            }
            case AgreementTypes::JOINT_WAR: {
                Agreements kTemp;
                kTemp.SetAgreementType(AgreementTypes::JOINT_WAR);
                kTemp.SetPlayers(eFromPlayer, eToPlayer);
                bAdd = false;
                const GameCore::Player::List& kAliveMajors =
                    GameCore::Player::Manager::GetInstance().GetAliveMajors();
                for (GameCore::Player::Instance* pkPlayer : kAliveMajors) {
                    if (pkPlayer->GetID() == eFromPlayer || pkPlayer->GetID() == eToPlayer) continue;
                    kTemp.SetValueType(Data::TypedVariant(static_cast<uint>(pkPlayer->GetID())));
                    if (kFromPlayer.GetDiplomacy().IsDealItemValid(kTemp)) {
                        bAdd = true;
                        break;
                    }
                }
                break;
            }
            case AgreementTypes::THIRD_PARTY_WAR: {
                Agreements kTemp;
                kTemp.SetAgreementType(AgreementTypes::THIRD_PARTY_WAR);
                kTemp.SetPlayers(eFromPlayer, eToPlayer);
                bAdd = false;
                const GameCore::Player::List& kAliveMajors =
                    GameCore::Player::Manager::GetInstance().GetAliveMajors();
                for (GameCore::Player::Instance* pkPlayer : kAliveMajors) {
                    if (pkPlayer->GetID() == eFromPlayer || pkPlayer->GetID() == eToPlayer) continue;
                    kTemp.SetValueType(Data::TypedVariant(static_cast<uint>(pkPlayer->GetID())));
                    if (kFromPlayer.GetDiplomacy().IsDealItemValid(kTemp)) {
                        bAdd = true;
                        break;
                    }
                }
                break;
            }
            case AgreementTypes::ALLIANCE:
                bAdd = false;
                break;
            default:
                break;
            }
            if (bAdd) {
                Agreements* pkItem = Create();
                pkItem->SetPlayers(eFromPlayer, eToPlayer);
                pkItem->m_iDuration = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
                    kAction->GetDuration(), static_cast<GameCore::GameSpeed_ScalingTypes>(0xafc894aa));
                pkItem->SetAgreementType(eType);
                kItems.push_back(GameCore::Diplomacy::Deal::ItemRef(pkItem));
            }
        }
        break;
    }
    case static_cast<uint>(AgreementTypes::RESEARCH_AGREEMENT): {
        Agreements kTemp;
        kTemp.SetAgreementType(AgreementTypes::RESEARCH_AGREEMENT);
        kTemp.SetPlayers(eFromPlayer, eToPlayer);
        const GameCore::Definition::TechnologyCollection& kTechnologies =
            GameCore::Definitions::GetTechnologyDefinitions();
        for (const auto* kTech : kTechnologies) {
            kTemp.SetValueType(Data::TypedVariant(kTech->GetCollectionIndex()));
            if (kFromPlayer.GetDiplomacy().IsDealItemValid(kTemp)) {
                Agreements* pkItem = Create();
                pkItem->SetPlayers(eFromPlayer, eToPlayer);
                pkItem->m_iDuration = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
                    kDiploActions.Find(uiSubType)->GetDuration(),
                    static_cast<GameCore::GameSpeed_ScalingTypes>(0xafc894aa));
                pkItem->SetAgreementType(static_cast<AgreementTypes>(uiSubType));
                pkItem->SetValueType(Data::TypedVariant(kTech->GetTypeHash()));
                kItems.push_back(GameCore::Diplomacy::Deal::ItemRef(pkItem));
            }
        }
        break;
    }
    case static_cast<uint>(AgreementTypes::JOINT_WAR): {
        Agreements kTemp;
        kTemp.SetAgreementType(AgreementTypes::JOINT_WAR);
        kTemp.SetPlayers(eFromPlayer, eToPlayer);
        const GameCore::Player::List& kAliveMajors =
            GameCore::Player::Manager::GetInstance().GetAliveMajors();
        for (GameCore::Player::Instance* pkPlayer : kAliveMajors) {
            if (pkPlayer->GetID() == eFromPlayer || pkPlayer->GetID() == eToPlayer) continue;
            kTemp.SetValueType(Data::TypedVariant(static_cast<uint>(pkPlayer->GetID())));
            const auto& kWars = GameCore::Definitions::GetWarDefinitions();
            for (auto* const& kWar : kWars) {
                kTemp.EditParameters().SetVariant(
                    0xc9f3bfe3u, kWar->GetWarTypeHash());
                if (kFromPlayer.GetDiplomacy().IsDealItemValid(kTemp)) {
                    Agreements* pkItem = Create();
                    pkItem->SetPlayers(eFromPlayer, eToPlayer);
                    pkItem->m_iDuration = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
                        kDiploActions.Find(uiSubType)->GetDuration(),
                        static_cast<GameCore::GameSpeed_ScalingTypes>(0xafc894aa));
                    pkItem->SetAgreementType(static_cast<AgreementTypes>(uiSubType));
                    pkItem->SetValueType(Data::TypedVariant(static_cast<uint>(pkPlayer->GetID())));
                    pkItem->EditParameters().SetVariant(
                        0xc9f3bfe3u, kWar->GetWarTypeHash());
                    kItems.push_back(GameCore::Diplomacy::Deal::ItemRef(pkItem));
                }
            }
        }
        break;
    }
    case static_cast<uint>(AgreementTypes::THIRD_PARTY_WAR): {
        Agreements kTemp;
        kTemp.SetAgreementType(AgreementTypes::THIRD_PARTY_WAR);
        kTemp.SetPlayers(eFromPlayer, eToPlayer);
        const GameCore::Player::List& kAliveMajors =
            GameCore::Player::Manager::GetInstance().GetAliveMajors();
        for (GameCore::Player::Instance* pkPlayer : kAliveMajors) {
            if (pkPlayer->GetID() == eFromPlayer || pkPlayer->GetID() == eToPlayer) continue;
            kTemp.SetValueType(Data::TypedVariant(static_cast<uint>(pkPlayer->GetID())));
            const auto& kWars = GameCore::Definitions::GetWarDefinitions();
            for (auto* const& kWar : kWars) {
                kTemp.EditParameters().SetVariant(
                    0xc9f3bfe3u, kWar->GetWarTypeHash());
                if (kFromPlayer.GetDiplomacy().IsDealItemValid(kTemp)) {
                    Agreements* pkItem = Create();
                    pkItem->SetPlayers(eFromPlayer, eToPlayer);
                    pkItem->m_iDuration = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
                        kDiploActions.Find(uiSubType)->GetDuration(),
                        static_cast<GameCore::GameSpeed_ScalingTypes>(0xafc894aa));
                    pkItem->SetAgreementType(static_cast<AgreementTypes>(uiSubType));
                    pkItem->SetValueType(Data::TypedVariant(static_cast<uint>(pkPlayer->GetID())));
                    pkItem->EditParameters().SetVariant(
                        0xc9f3bfe3u, kWar->GetWarTypeHash());
                    kItems.push_back(GameCore::Diplomacy::Deal::ItemRef(pkItem));
                }
            }
        }
        break;
    }
    case static_cast<uint>(AgreementTypes::ALLIANCE): {
        Agreements kTemp;
        kTemp.SetAgreementType(AgreementTypes::ALLIANCE);
        kTemp.SetPlayers(eFromPlayer, eToPlayer);
        const GameCore::Definition::AllianceCollection& kAlliances =
            GameCore::Definitions::GetAllianceDefinitions();
        for (auto* const kDiploAction : kAlliances) {
            kTemp.SetValueType(Data::TypedVariant(kDiploAction->GetCollectionIndex()));
            if (kFromPlayer.GetDiplomacy().IsDealItemValid(kTemp)) {
                Agreements* pkItem = Create();
                pkItem->SetPlayers(eFromPlayer, eToPlayer);
                pkItem->m_iDuration = GameCore::Rules::Economic::Get().AdjustForGameSpeed(
                    kDiploActions.Find(uiSubType)->GetDuration(),
                    static_cast<GameCore::GameSpeed_ScalingTypes>(0xafc894aa));
                pkItem->SetAgreementType(static_cast<AgreementTypes>(uiSubType));
                pkItem->SetValueType(Data::TypedVariant(kDiploAction->GetTypeHash()));
                kItems.push_back(GameCore::Diplomacy::Deal::ItemRef(pkItem));
            }
        }
        break;
    }
    }
    (void)pkForDeal;
}

// Linux XP2 RVA 0x2c6d1f0
const char* Agreements::GetSubTypeNameID(char* pszBuffer, size_t uiBufferSize) const {
    if (reinterpret_cast<std::uintptr_t>(pszBuffer) > 0) {
        *pszBuffer = '\0';
        const char* pszName = GameCore::Types::GetDisplayName(
            static_cast<GameCore::AI::DiplomaticActions>(GetAgreementType()));
        if (pszName) Platform::strcpy_s(pszBuffer, uiBufferSize, pszName);
        return pszBuffer;
    }
    return pszBuffer;
}

// Linux XP2 RVA 0x2c6cf40
void Agreements::SetPossibleTableItems(lua_State* L, GameCore::PlayerTypes aiPlayer) {
    Instance::SetPossibleTableItems(L, aiPlayer);
    const GameCore::Definition::DiplomaticAction* rAgreementType =
        GameCore::Definitions::GetDiplomaticActionDefinitions().Find(GetSubType());
    if (rAgreementType)
        lua_pushstring(L, rAgreementType->GetName());
    else
        lua_pushnil(L);
    lua_setfield(L, -2, "SubTypeName");

    lua_pushinteger(L, static_cast<int>(GetValueType()));
    lua_setfield(L, -2, "ForType");

    String::Buffer<512, String::ASCII> szTemp;
    const char* pszName;
    pszName = GetValueTypeID(szTemp.GetBufferWriter(), szTemp.GetBufferSize());
    if (pszName && *pszName)
        lua_pushstring(L, pszName);
    else
        lua_pushnil(L);
    lua_setfield(L, -2, "ForTypeName");

    pszName = GetValueTypeNameID(szTemp.GetBufferWriter(), szTemp.GetBufferSize());
    if (pszName && *pszName)
        lua_pushstring(L, pszName);
    else
        lua_pushnil(L);
    lua_setfield(L, -2, "ForTypeDisplayName");

    Context::Globals::GetScriptSystem()->PushDataVariantMapOrNil(L, GetParameters(), true);
    lua_setfield(L, -2, "Parameters");
}

// Linux XP2 RVA 0x2c6d460
void Agreements::MakeAssociated(GameCore::Diplomacy::Deal::ItemArray& kList) const {
    if (IsBidirectional()) {
        GameCore::Diplomacy::Deal::ItemRef kItem =
            GameCore::Diplomacy::Deal::Manager::CreateDealItem(
                static_cast<GameCore::Diplomacy::Deal::Item::Types>(GetType()));
        if (kItem) {
            kItem->SetPlayers(GetToPlayer(), GetFromPlayer());
            ValidateAssociated(*kItem);
            GameCore::Diplomacy::Deal::ItemRef kNewItem(std::move(kItem));
            kList.push_back(std::move(kNewItem));
        }
    }

    if (GetAgreementType() != AgreementTypes::MAKE_PEACE) return;
    const GameCore::Player::Instance& fromPlayer =
        GameCore::Player::Manager::GetInstance().GetPlayer(GetFromPlayer());
    for (const GameCore::City::Instance& fromPlayerCity : fromPlayer.GetCities().GetList()) {
        if (!fromPlayerCity.IsOccupied(true) ||
            fromPlayerCity.GetOwnerBeforeOccupation() != GetToPlayer())
            continue;
        Cities* cedeCity = Cities::Create();
        cedeCity->SetPlayers(GetToPlayer(), GetFromPlayer());
        cedeCity->SetCityID(fromPlayerCity.GetID());
        cedeCity->SetSubType(1);
        kList.push_back(GameCore::Diplomacy::Deal::ItemRef(cedeCity));
    }

    const GameCore::Player::Instance& toPlayer =
        GameCore::Player::Manager::GetInstance().GetPlayer(GetToPlayer());
    for (const GameCore::City::Instance& toPlayerCity : toPlayer.GetCities().GetList()) {
        if (!toPlayerCity.IsOccupied(true) ||
            toPlayerCity.GetOwnerBeforeOccupation() != GetFromPlayer())
            continue;
        Cities* cedeCity = Cities::Create();
        cedeCity->SetPlayers(GetFromPlayer(), GetToPlayer());
        cedeCity->SetCityID(toPlayerCity.GetID());
        cedeCity->SetSubType(1);
        kList.push_back(GameCore::Diplomacy::Deal::ItemRef(cedeCity));
    }
}

// Linux XP2 RVA 0x2c6d1b0
const char* Agreements::GetSubTypeID(char* pszBuffer, size_t uiBufferSize) const {
    if (reinterpret_cast<std::uintptr_t>(pszBuffer) > 0) {
        *pszBuffer = '\0';
        const char* pszName = GameCore::Types::GetName(
            static_cast<GameCore::AI::DiplomaticActions>(GetAgreementType()));
        if (pszName) Platform::strcpy_s(pszBuffer, uiBufferSize, pszName);
        return pszBuffer;
    }
    return pszBuffer;
}

// Linux XP2 RVA 0x2c6d230
const char* Agreements::GetValueTypeID(char* pszBuffer, size_t uiBufferSize) {
    if (pszBuffer) {
        *pszBuffer = '\0';
        if (GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT) {
            const auto tech = static_cast<TechTypes>(static_cast<int>(GetValueType()));
            const char* pszName = GameCore::Types::GetName(tech);
            if (pszName) Platform::strcpy_s(pszBuffer, uiBufferSize, pszName);
        }
        if (GetAgreementType() == AgreementTypes::ALLIANCE) {
            const auto alliance = static_cast<AllianceTypes>(static_cast<int>(GetValueType()));
            const char* pszName = GameCore::Types::GetName(alliance);
            if (pszName) Platform::strcpy_s(pszBuffer, uiBufferSize, pszName);
        }
        return pszBuffer;
    }
    return pszBuffer;
}

// Linux XP2 RVA 0x2c6d2d0
const char* Agreements::GetValueTypeNameID(char* pszBuffer, size_t uiBufferSize) {
    if (pszBuffer) {
        *pszBuffer = '\0';
        const char* pszName = nullptr;
        if (GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT) {
            const auto tech = static_cast<TechTypes>(static_cast<int>(GetValueType()));
            pszName = GameCore::Types::GetDisplayName(tech);
        } else if (GetAgreementType() == AgreementTypes::JOINT_WAR ||
                   GetAgreementType() == AgreementTypes::THIRD_PARTY_WAR) {
            const auto target = static_cast<PlayerTypes>(static_cast<int>(GetValueType()));
            if (Player::Manager::GetInstance().IsValid(target)) {
                const auto& player = Player::Manager::GetInstance().GetPlayer(target);
                pszName = player.GetConfiguration().GetPlayerName();
                if (!pszName) pszName = GameCore::Types::GetName(player.GetConfiguration().GetLeaderTypeID());
            }
        } else if (GetAgreementType() == AgreementTypes::ALLIANCE) {
            const auto alliance = static_cast<AllianceTypes>(static_cast<int>(GetValueType()));
            pszName = GameCore::Types::GetDisplayName(alliance);
        }
        if (pszName) Platform::strcpy_s(pszBuffer, uiBufferSize, pszName);
        return pszBuffer;
    }
    return pszBuffer;
}

// Linux XP2 RVA 0x2c6b6e0
const char* Agreements::ItemDescription(char* pszBuffer, size_t uiBufferSize) const {
    if (reinterpret_cast<std::uintptr_t>(pszBuffer) <= 0) return pszBuffer;
    *pszBuffer = '\0';
    switch (GetAgreementType()) {
    case AgreementTypes::MAKE_PEACE:
        Platform::strcpy_s(pszBuffer, uiBufferSize, "Peace");
        break;
    case AgreementTypes::OPEN_BORDERS:
        Platform::strcpy_s(pszBuffer, uiBufferSize, "Open Borders");
        break;
    case AgreementTypes::DEFENSIVE_PACT:
        Platform::strcpy_s(pszBuffer, uiBufferSize, "Defensive Pact");
        break;
    case AgreementTypes::RESEARCH_AGREEMENT:
        Platform::strcpy_s(pszBuffer, uiBufferSize, "Research Agreement");
        break;
    case AgreementTypes::JOINT_WAR:
        Platform::strcpy_s(pszBuffer, uiBufferSize, "Joint War");
        break;
    case AgreementTypes::THIRD_PARTY_WAR:
        Platform::strcpy_s(pszBuffer, uiBufferSize, "Third-Party War");
        break;
    case AgreementTypes::ALLIANCE: {
        const auto alliance = static_cast<AllianceTypes>(static_cast<int>(GetValueType()));
        Platform::strcpy_s(pszBuffer, uiBufferSize, GameCore::Types::GetDisplayName(alliance));
        break;
    }
    default:
        Platform::strcpy_s(pszBuffer, uiBufferSize, "Unknown agreement");
        break;
    }
    return pszBuffer;
}

// Linux XP2 RVA 0x3c0051c
uint Agreements::ms_uiTypeHash = 0x8bbf84cc;

// Linux XP2 RVA 0x2c6bc90
bool Agreements::IsBidirectional() const {
    if (GetAgreementType() == AgreementTypes::OPEN_BORDERS ||
        GetAgreementType() == AgreementTypes::THIRD_PARTY_WAR) return false;
    return true;
}

// Linux XP2 RVA 0x2c6d190
Types Agreements::GetValueCategory() const { return GetAgreementType() == AgreementTypes::RESEARCH_AGREEMENT ? Types::TECHNOLOGY : Types::NONE; }

// Linux XP2 RVA 0x2c6d170
uint Agreements::TranslateValueType(uint uiForSubType, uint eValueType) {
    if (uiForSubType == static_cast<uint>(AgreementTypes::RESEARCH_AGREEMENT))
        return static_cast<uint>(GameCore::Types::GetIndex(static_cast<TechTypes>(eValueType)));
    return eValueType;
}

// Linux XP2 RVA 0x2c6bf20
Instance& Agreements::operator=(const Instance& rhs) {
    if (this != &rhs && GetType() == rhs.GetType()) {
        Instance::operator=(rhs);
    }
    return *this;
}

// Linux XP2 RVA 0x2c6b0a0
Agreements::Agreements() { m_uiSubType = static_cast<uint>(AgreementTypes::NO_DIPLOACTION); }

// Linux XP2 RVA 0x2c6bf10
void Agreements::SetAgreementType(AgreementTypes eAgreementType) { m_uiSubType = static_cast<uint>(eAgreementType); }

// Linux XP2 RVA 0x2c6bfd0
const Agreements* Agreements::Find(GameCore::PlayerTypes eFromPlayer,
                                   GameCore::PlayerTypes eToPlayer,
                                   AgreementTypes eAgreementType) {
    const GameCore::Diplomacy::Deal::DealArray& kDeals =
        GameCore::Diplomacy::Deal::Manager::GetPlayerDeals(eFromPlayer);
    for (GameCore::Diplomacy::Deal::DealArray::const_iterator itrDeal = kDeals.begin();
         itrDeal != kDeals.end(); ++itrDeal) {
        const GameCore::Diplomacy::Deal::Instance* pkDeal = *itrDeal;
        const GameCore::Diplomacy::Deal::ItemArray& kItems = pkDeal->GetItems();
        for (const auto& rItem : kItems) {
            if (rItem->GetType() != static_cast<uint>(GameCore::Diplomacy::Deal::Item::Types::AGREEMENTS) ||
                !rItem->IsEnacted() || rItem->IsExpired())
                continue;
            Agreements* pkAgreement = static_cast<Agreements*>(rItem.get());
            if (pkAgreement->GetOtherPlayer(eFromPlayer) == eToPlayer &&
                pkAgreement->GetAgreementType() == eAgreementType) return pkAgreement;
        }
    }
    return nullptr;
}

} // namespace GameCore::Diplomacy::Deal::Item
