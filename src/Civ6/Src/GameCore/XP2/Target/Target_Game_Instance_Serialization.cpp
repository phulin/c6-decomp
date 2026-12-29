#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Reconstruction/inc/GameCore/Configuration/Game/Resolver/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_XP2.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityPlots.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Reconstruction/inc/GameCore/Rules/Cities/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Players/Functions.hpp"
#include "Reconstruction/inc/GameCore/YieldMonitor/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Yield_Monitor.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Favor.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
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
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Map_Generator.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Reconstruction/src/GameCore/Definition/AgendaAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "Reconstruction/inc/GameCore/Configuration/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTag.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Calendar.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IErrorResults1.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Reconstruction/src/GameCore/Lua/Utility/Events.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/UnitTests/UnitTest_Game.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Serializer.h"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Reconstruction/inc/MSVC2012.hpp"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/Telemetry/src/Telemetry.h"
#include "Reconstruction/inc/c6elems.hpp"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Cities_Shared.h"
#include "Civ6/Src/GameCore/Core/Common/City_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Definition_Properties.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Reconstruction/auto/Serialization/Functions.inl"

namespace Serialization {

static const int CurrentVersion = 22;

// Linux XP2 RVA 0x2d7a7c0
OStream& operator<<(OStream& saveTo, const GameCore::Game::Instance& readFrom) {
    saveTo << CurrentVersion;
    GameCore::Rules::Manager::Get().Write(saveTo);
    GameCore::Game::Processor::Write(saveTo);
    saveTo << readFrom.m_iCurrentTurn;
    saveTo << readFrom.m_iMaxTurns;
    const GameCore::PlayerTypes ePlayer = readFrom.GetLocalPlayer();
    saveTo << ePlayer;
    saveTo << readFrom.m_kKeyedParameters;
    saveTo << readFrom.GetMap();
    saveTo << GameCore::Game::Religion::Get();
    saveTo << readFrom.GetPlayerManager();
    saveTo << readFrom.GetGlobalAi();
    saveTo << GameCore::Barbarian::Manager::Get();
    saveTo << GameCore::FreeCities::Manager::Get();
    saveTo << readFrom.GetSyncRandom();
    saveTo << GameCore::Trade::Manager::Get();
    saveTo << GameCore::Game::GreatPeople::Get();
    saveTo << GameCore::Quests::Manager::Get();
    saveTo << GameCore::Emergency::Manager::Get();
    saveTo << GameCore::Game::Climate::Manager::Get();
    saveTo << GameCore::Game::RandomEvents::Get();
    saveTo << GameCore::Game::NationalParks::Get();
    saveTo << GameCore::Game::Stats::Get();
    saveTo << GameCore::Game::History::Manager::Get();
    saveTo << GameCore::Game::Eras::Get();
    saveTo << GameCore::Game::Archaeology::Get();
    saveTo << GameCore::ObjectPairing::Manager::Get();
    saveTo << GameCore::Game::DiplomaticRelations::Get();
    saveTo << GameCore::Game::Gossip::Manager::Get();
    saveTo << GameCore::Game::NameManager::Get();
    saveTo << GameCore::Congress::Manager::Get();
    saveTo << GameCore::Game::Fallout::Manager::Get();
    saveTo << GameCore::Game::SecretSocietyManager::Get();
    saveTo << GameCore::Game::HeroesManager::Get();
    saveTo << GameCore::Game::Economic::Manager::Get();
    saveTo << GameCore::Game::Culture::Get();
    saveTo << GameCore::Game::Techs::Get();
    readFrom.m_kProperties.get().Serialize(saveTo, Data::VariantSerializationOptions::SaveKeyNamesIndividually);
    saveTo << readFrom.m_gamePaused;
    saveTo << *readFrom.m_GameEffects;
    GameCore::Diplomacy::Deal::Manager::Write(saveTo);
    GameCore::Reporting::Notification::Manager::Edit().Write(saveTo);
    saveTo << readFrom.GetGameSummary();
    saveTo << readFrom.GetVictoryManager();
    return saveTo;
}

// Linux XP2 RVA 0x2d7aaa0
IStream& operator>>(IStream& loadFrom, GameCore::Game::Instance& writeTo) {
    int iVersion;
    writeTo.Reset();
    loadFrom >> iVersion;
    if (iVersion >= 14)
        GameCore::Rules::Manager::Get().Read(loadFrom);
    GameCore::Game::Processor::Read(loadFrom);
    loadFrom >> writeTo.m_iCurrentTurn;
    loadFrom >> writeTo.m_iMaxTurns;
    GameCore::PlayerTypes ePlayer;
    loadFrom >> ePlayer;
    writeTo.GetPlayerManager().InitializeLocalPlayer(ePlayer);
    loadFrom >> writeTo.m_kKeyedParameters;
    loadFrom >> writeTo.EditMap();
    if (iVersion >= 9)
        loadFrom >> GameCore::Game::Religion::Edit();
    loadFrom >> writeTo.EditPlayerManager();
    writeTo.EditMap().EditPlayerVisibility().RecalculateOutgoingVisibility();
    loadFrom >> writeTo.EditGlobalAi();
    loadFrom >> GameCore::Barbarian::Manager::Edit();

    if (iVersion >= 15) {
        loadFrom >> GameCore::FreeCities::Manager::Edit();
    } else {
        bool bInitializedFreeCities = false;
        GameCore::Player::Instance* pkFreeCityPlayer = nullptr;
        if (GameCore::Player::Manager::GetInstance().GetAliveFreeCities().size() > 0) {
            const auto& freeCityIds = GameCore::Player::Manager::GetInstance().GetAliveFreeCityIDs();
            for (const GameCore::PlayerTypes& freeCityId : freeCityIds) {
                pkFreeCityPlayer = &GameCore::Player::Manager::GetInstance().GetPlayer(freeCityId);
                bInitializedFreeCities = true;
                break;
            }
        }
        if (!bInitializedFreeCities) {
            for (GameCore::Player::Instance* pkLoopPlayer : GameCore::Player::Manager::GetInstance().GetAliveFreeCities()) {
                pkFreeCityPlayer = pkLoopPlayer;
                bInitializedFreeCities = true;
                break;
            }
        }
        if (bInitializedFreeCities) {
            GameCore::Player::Instance& freeCityPlayer = *pkFreeCityPlayer;
            GameCore::FreeCities::Manager::Edit().InitializePlayer(&freeCityPlayer);
        } else {
            GameCore::Configuration::Game::Instance& kConfig = *GameCore::Context::Globals::EditConfiguration();
            GameCore::Configuration::Game::Resolver::FREE_CITIES(kConfig);
            for (GameCore::Configuration::Player::Instance& kPlayerConfig : kConfig.EditPlayers()) {
                if (kPlayerConfig.GetCivilizationLevelTypeID() == GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_FREE_CITIES) {
                    GameCore::Game::Initializer::InitializePlayer(kConfig, kPlayerConfig);
                    kPlayerConfig.SetAlive(true);
                    break;
                }
            }
            GameCore::Player::Manager::GetInstance().InitializeLists();
        }
    }

    loadFrom >> writeTo.EditSyncRandom();
    loadFrom >> GameCore::Trade::Manager::Edit();
    loadFrom >> GameCore::Game::GreatPeople::Edit();
    loadFrom >> GameCore::Quests::Manager::Edit();
    if (iVersion >= 13)
        loadFrom >> GameCore::Emergency::Manager::Edit();
    if (iVersion <= 8)
        loadFrom >> GameCore::Game::Religion::Edit();
    if (iVersion >= 18) {
        loadFrom >> GameCore::Game::Climate::Manager::Edit();
        loadFrom >> GameCore::Game::RandomEvents::Edit();
    }
    if (iVersion >= 8)
        loadFrom >> GameCore::Game::NationalParks::Edit();
    if (iVersion >= 3) {
        loadFrom >> GameCore::Game::Stats::Edit();
        loadFrom >> GameCore::Game::History::Manager::Edit();
    }
    if (iVersion >= 12)
        loadFrom >> GameCore::Game::Eras::Edit();
    if (iVersion >= 4)
        loadFrom >> GameCore::Game::Archaeology::Edit();
    loadFrom >> GameCore::ObjectPairing::Manager::Edit();
    loadFrom >> GameCore::Game::DiplomaticRelations::Edit();
    loadFrom >> GameCore::Game::Gossip::Manager::Edit();
    if (iVersion >= 6)
        loadFrom >> GameCore::Game::NameManager::Edit();
    if (iVersion >= 19)
        loadFrom >> GameCore::Congress::Manager::Edit();
    if (iVersion >= 7)
        loadFrom >> GameCore::Game::Fallout::Manager::Edit();
    if (iVersion >= 20)
        loadFrom >> GameCore::Game::SecretSocietyManager::Edit();
    if (iVersion >= 21)
        loadFrom >> GameCore::Game::HeroesManager::Edit();
    if (iVersion >= 22)
        loadFrom >> GameCore::Game::Economic::Manager::Edit();
    if (iVersion >= 2)
        loadFrom >> GameCore::Game::Culture::Edit();
    if (iVersion >= 19)
        loadFrom >> GameCore::Game::Techs::Edit();

    writeTo.m_kProperties.edit().Unserialize(loadFrom, nullptr);
    if (iVersion <= 16) {
        int dummyInt;
        loadFrom >> dummyInt;
    }
    if (iVersion >= 16)
        loadFrom >> writeTo.m_gamePaused;
    writeTo.GetGlobalAi().WaitForJobs();
    loadFrom >> *writeTo.m_GameEffects;
    if (iVersion >= 5)
        GameCore::Diplomacy::Deal::Manager::Read(loadFrom);
    GameCore::Reporting::Notification::Manager::Edit().Read(loadFrom);
    if (iVersion >= 10)
        loadFrom >> writeTo.EditGameSummary();
    if (iVersion >= 11)
        loadFrom >> writeTo.EditVictoryManager();

    writeTo.InitializeLocalPlayer();
    writeTo.GetMap().GetCityPlots().RestorePlotYieldData();
    writeTo.GetMap().GetCityPlots().RestoreValidDomainData();

    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District>& districts = GameCore::Definitions::GetDistrictDefinitions();
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District_XP2>& districtsXP2 = GameCore::Definitions::GetDistrict_XP2Definitions();
    const int nPlots = GameCore::Context::Globals::GetMap()->GetPlotCount();
    for (int plotIndex = 0; plotIndex < nPlots; ++plotIndex) {
        GameCore::Map::Plot::Instance* pkPlot = GameCore::Context::Globals::EditMap()->EditPlot(plotIndex);
        if (pkPlot == nullptr)
            continue;
        const GameCore::DistrictTypes eDistrict = pkPlot->GetCityAttributes().GetDistrictType();
        if (eDistrict == static_cast<GameCore::DistrictTypes>(-1))
            continue;
        if (!pkPlot->GetCityAttributes().IsDistrictComplete())
            continue;
        const GameCore::Definition::District* pkDistrict = districts.At(static_cast<uint32_t>(eDistrict));
        const GameCore::Definition::District_XP2* pkXP2DistrictInfo = districtsXP2.Find(pkDistrict->GetDistrictTypeHash());
        if (pkXP2DistrictInfo != nullptr && pkXP2DistrictInfo->IsCanal() && pkPlot->HasCityAttributes() && pkPlot->GetCityAttributes().IsDistrictComplete()) {
            pkPlot->EditCityAttributes().SetDomainValid(static_cast<GameCore::DomainMask>(1), true);
            GameCore::Rules::Cities::Get().MarkAdjacentCitiesNavigable(pkPlot);
        }
        const GameCore::BuildingTypes eWonderInTile = pkPlot->GetCityAttributes().GetWonderType();
        if (pkDistrict != nullptr && pkDistrict->IsInternalOnly() && eWonderInTile != static_cast<GameCore::BuildingTypes>(-1)) {
            const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>& buildings = GameCore::Definitions::GetBuildingDefinitions();
            const GameCore::Definition::Building* pkBuilding = buildings.Find(static_cast<uint32_t>(eWonderInTile));
            const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>& buildingsXP2 = GameCore::Definitions::GetBuilding_XP2Definitions();
            const GameCore::Definition::Building_XP2* pkXP2BuildingInfo = buildingsXP2.Find(pkBuilding->GetBuildingTypeHash());
            if (pkXP2BuildingInfo != nullptr && pkXP2BuildingInfo->IsCanalWonder()) {
                pkPlot->EditCityAttributes().SetDomainValid(static_cast<GameCore::DomainMask>(1), true);
                GameCore::Rules::Cities::Get().MarkAdjacentCitiesNavigable(pkPlot);
            }
        }
        if (pkDistrict->IsInternalOnly() && pkPlot->GetCityAttributes().IsWonderComplete()) {
            const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building>& buildings = GameCore::Definitions::GetBuildingDefinitions();
            const GameCore::BuildingTypes wonder = pkPlot->GetCityAttributes().GetWonderType();
            const GameCore::Definition::Building* pkBuilding = buildings.Find(static_cast<uint32_t>(wonder));
            const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Building_XP2>& buildingsXP2 = GameCore::Definitions::GetBuilding_XP2Definitions();
            const GameCore::Definition::Building_XP2* pkXP2BuildingInfo = buildingsXP2.Find(pkBuilding->GetBuildingTypeHash());
            if (pkXP2BuildingInfo != nullptr && pkXP2BuildingInfo->IsBridge() && pkPlot->HasCityAttributes())
                pkPlot->EditCityAttributes().SetDomainValid(static_cast<GameCore::DomainMask>(4), true);
        }
    }

    GameCore::YieldMonitor::EditInstance().Initialize();
    GameCore::Game::Techs::Edit().InitializePostLoad();
    GameCore::Game::Culture::Edit().InitializePostLoad();
    GameCore::Game::HeroesManager::Edit().InitializePostLoad();
    writeTo.EditAnalysisManager().InitializePostLoad();
    for (GameCore::Player::Instance* pkPlayer : writeTo.EditPlayerManager().EditWasEverAlive())
        pkPlayer->InitializePostLoad();
    GameCore::Rules::Manager::Get().InitializePostLoad();
    GameCore::Barbarian::Manager::Edit().InitializePostLoad();
    writeTo.GetVictoryManager().InitializeGlobalDefeats();
    for (GameCore::Player::Instance* pkPlayer : writeTo.EditPlayerManager().EditAlive())
        writeTo.GetVictoryManager().InitializePlayer(pkPlayer);
    for (GameCore::Player::Instance* pkPlayer : writeTo.EditPlayerManager().GetAlive()) {
        if (writeTo.GetGlobalAi().GetLeaderType(pkPlayer) == static_cast<GameCore::LeaderTypes>(-1)) {
            GameCore::Player::Cities& cities = pkPlayer->EditCities();
            for (GameCore::City::Instance& city : cities)
                pkPlayer->EditCities().Destroy(&city, true);
            GameCore::Rules::Players::Get().PlayerDefeated(pkPlayer, pkPlayer->GetID(), static_cast<GameCore::DefeatTypes>(-1));
        }
    }
    writeTo.GetGlobalAi().InitializePostLoad();
    GameCore::Game::Processor::InitializePostLoad();
    return loadFrom;
}

} // namespace Serialization
