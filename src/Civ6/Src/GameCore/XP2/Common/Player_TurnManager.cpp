#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_Destroy.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_TurnManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Formations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Quests.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Scoring.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Rules/Improvements/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"
#include "Reconstruction/inc/GameCore/Rules/Placement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_TurnManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDeal.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_MakeDemand.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_DiplomacyDeal.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_DiplomacySession.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

// Linux XP2 RVA 0x2ba0b60
void GameCore::Player::TurnManager::DoTurnActivate(bool bFirstTime) {
    if (bFirstTime) {
        GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerTurnStarted.Dispatch(m_pPlayer);
        m_pPlayer->EditScoring().CalculateScore(false);
        if (!m_pPlayer->IsBarbarian()) {
            m_pPlayer->EditTechs().DoResearch();
            m_pPlayer->EditTreasury().DoTaxForGold();
            GameCore::Diplomacy::Deal::Manager::DoTurn(m_pPlayer->GetID());
            m_pPlayer->EditCulture().DoCulture();
            m_pPlayer->EditReligion().DoReligion();
            m_pPlayer->EditGreatPeoplePoints().DoTurn();
            m_pPlayer->EditInfluence().DoTurn();
            m_pPlayer->EditQuests().DoTurn();
            m_pPlayer->EditDiplomacy().DoTurn();
            m_pPlayer->EditCities().DoTurnActivate();
            m_pPlayer->EditHeroes().DoTurn();
            GameCore::Player::Congress::Edit(m_pPlayer->GetID()).DoTurn();
            m_pPlayer->EditEspionage().DoTurn();
            GameCore::Game::Climate::Manager::Edit().ResetPlayerTurnResourceConsumption(m_pPlayer->GetID());
            m_pPlayer->EditResources().DoTurnActivate();
            m_pPlayer->EditUnits().DoTurnActivate();
            GameCore::Player::Governors::Edit(m_pPlayer).DoTurn();
            m_pPlayer->EditTrade().DoTurnActivate();
            m_pPlayer->EditStats().DoTurnActivate();
            m_pPlayer->EditStats().LogStats();
        }
        m_pPlayer->EditEras().DoTurnActivate();
        GameCore::Rules::Placement::GetInstance().ExecuteForcedUnitRebase(m_pPlayer);
        GameCore::Rules::Improvements::Get().ExecuteImprovementCaptures(m_pPlayer);
        {
            GameCore::Player::Cities& kPlayerCities = m_pPlayer->EditCities();
            RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator cityIt;
            ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1u, 0u> > transferCities(
                kPlayerCities.GetList().Size());
            for (cityIt = kPlayerCities.Begin(); cityIt != kPlayerCities.End(); cityIt++) {
                GameCore::City::Instance* pCity = kPlayerCities.Find(cityIt->GetID());
                if (pCity) {
                    pCity->EditTurnManager().DoTurnActivate();
                    if (pCity->GetCulturalIdentity().GetTransferPlayer() != GameCore::PlayerTypes::NO_PLAYER) {
                        transferCities.push_back(pCity->GetID());
                    }
                }
            }
            for (const unsigned int& kCityId : transferCities) {
                GameCore::City::Instance* pkCity = kPlayerCities.Find(kCityId);
                if (pkCity && pkCity->GetOwner() != GameCore::PlayerTypes::NO_PLAYER) {
                    GameCore::PlayerTypes eToPlayer = pkCity->GetCulturalIdentity().GetTransferPlayer();
                    TransferCityByCulturalIdentity(pkCity, eToPlayer);
                }
            }
        }
        if (!m_pPlayer->IsBarbarian()) {
            GameCore::Player::Resources& kPlayerResources = m_pPlayer->EditResources();
            kPlayerResources.DoTurnResourceMaintenance();
            kPlayerResources.CheckNotifications();
            m_pPlayer->EditTrade().CheckCapacityNotification();
        }
        GameCore::Player::Units& kPlayerUnits = m_pPlayer->EditUnits();
        RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator unitIt;
        for (unitIt = kPlayerUnits.Begin(); unitIt != kPlayerUnits.End(); unitIt++) {
            GameCore::Unit::Instance* pUnit = kPlayerUnits.Find(unitIt->GetID());
            GameCore::Unit::Manager::Edit().RestoreMovement(pUnit);
            GameCore::Unit::Manager::Edit().RestoreAttacksRemaining(pUnit);
            GameCore::Unit::Operations::Manager::Edit().TurnStartCheck(pUnit);
            pUnit->EditExperience().CheckPromoteNotification();
            pUnit->SetProcessedTurn(false);
        }
        GameCore::Player::Formations& kFormation = m_pPlayer->EditFormations();
        RecycledIDContainer<GameCore::Formation::Instance, 8, 16>::iterator itrFormationEnd = kFormation.End();
        for (auto itrFormation = kFormation.Begin(); itrFormation != itrFormationEnd; ++itrFormation) {
            (*itrFormation).RestoreMovement();
        }
        GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerTurnInitializationComplete.Dispatch(m_pPlayer);
    }
    GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerNewTurnPhaseStarted.Dispatch(m_pPlayer);
    m_pPlayer->UpdateInfluenceMap();
    m_pPlayer->GetAiControlManager().DoTurnActivate(true);
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba0b10
TurnManager::TurnManager(GameCore::Player::Instance * pPlayer)
    : m_pPlayer(pPlayer) {}

// Linux XP2 RVA 0x2ba0b30
void TurnManager::Initialize(GameCore::Player::Instance * pPlayer) {
    m_pPlayer = pPlayer;
}

// Linux XP2 RVA 0x2ba10b0
void TurnManager::TransferCityByCulturalIdentity(GameCore::City::Instance * pCity,
                                                   GameCore::PlayerTypes eNewOwner) {
    if (!pCity) return;
    GameCore::PlayerTypes ePreviousOwner = pCity->GetOwner();
    if (eNewOwner == GameCore::PlayerTypes::NO_PLAYER) return;
    if (ePreviousOwner == GameCore::PlayerTypes::NO_PLAYER) return;

    bool bWasOccupied = pCity->IsOccupied(true);
    GameCore::PlayerTypes eOwnerBeforeOccupation = pCity->GetOwnerBeforeOccupation();
    Localization::String szMessage = Localization::Lookup("LOC_NOTIFICATION_CITY_BECAME_FREE_CITY_MESSAGE");
    Localization::String szSummary = Localization::Lookup("LOC_NOTIFICATION_CITY_BECAME_FREE_CITY_SUMMARY");
    szSummary << pCity->GetName();
    GameCore::Context::Globals::GetGame()->GetSignals().OnCityLoyaltyChangedPreTransfer.Dispatch(
        m_pPlayer->GetID(), pCity);
    GameCore::Reporting::Notification::Send(
        ePreviousOwner, 0xf44f1408, pCity->GetLocation(),
        szMessage, szSummary);
    pCity = GameCore::City::Manager::Transfer(pCity, eNewOwner,
                                               GameCore::CityTransferTypes::BY_CULTURAL_IDENTITY);
    pCity->SetJustRebelledFrom(ePreviousOwner);
    if (bWasOccupied && eOwnerBeforeOccupation != GameCore::PlayerTypes::NO_PLAYER) {
        GameCore::Player::Instance& kFromPlayer = GameCore::Context::Globals::GetPlayer(ePreviousOwner);
        kFromPlayer.EditDiplomacy().CheckIfOccupyingCities(eOwnerBeforeOccupation);
    }
    GameCore::Context::Globals::GetGame()->GetSignals().OnCityLoyaltyChanged.Dispatch(m_pPlayer->GetID(), pCity);

    GameCore::Player::Instance& kToPlayer = GameCore::Context::Globals::EditPlayer(eNewOwner);
    if (kToPlayer.IsHuman()) {
        GameCore::Reporting::Notification::Send(
            eNewOwner, 0x291bf084, pCity->GetLocation());
    } else {
        GameCore::City::Commands::Request aiCityDispositionCommand;
        GameCore::AI::CityDisposition aiDispositionChoice =
            kToPlayer.GetDiplomaticAI().DisposeOfRebelledCity(pCity);
        if (aiDispositionChoice != GameCore::AI::CityDisposition::OCCUPY) {
            if (aiDispositionChoice == GameCore::AI::CityDisposition::REJECT) {
                GameCore::City::Commands::Destroy::MakeRequest(
                    static_cast<GameCore::City::Commands::Destroy::DirectiveTypes>(4), &aiCityDispositionCommand);
            }
        } else {
            GameCore::City::Commands::Destroy::MakeRequest(
                GameCore::City::Commands::Destroy::DirectiveTypes::KEEP, &aiCityDispositionCommand);
        }
        if (GameCore::City::Commands::Manager::Edit().CanStart(
                pCity, &pCity->GetDistrict(), aiCityDispositionCommand, false, nullptr)) {
            GameCore::PlotCoord kLocation = pCity->GetLocation();
            GameCore::City::Commands::Manager::Edit().Start(pCity, &pCity->EditDistrict(), aiCityDispositionCommand);
            pCity = GameCore::City::CManager::EditCityAt(kLocation);
        }
    }

    GameCore::Player::Instance& kFromPlayer = GameCore::Context::Globals::EditPlayer(ePreviousOwner);
    for (GameCore::Player::Instance* const& majorCiv :
         GameCore::Context::Globals::GetPlayerManager().GetAliveMajors()) {
        if (majorCiv->GetID() == ePreviousOwner || majorCiv->GetID() == eNewOwner) continue;
        const GameCore::Map::Player::Visibility::Instance& kPlayerVis =
            GameCore::Context::Globals::GetPlayerVisibility(majorCiv->GetID());
        if (!kPlayerVis.IsRevealed(pCity->GetLocation())) continue;

        GameCore::Player::Instance& kToPlayer = GameCore::Context::Globals::GetPlayer(eNewOwner);
        if (kToPlayer.IsFreeCities()) {
            GameCore::Reporting::Notification::Manager::Edit().Update(majorCiv->GetID());
            Localization::String szMessage = Localization::Lookup(
                "LOC_NOTIFICATION_FOREIGN_CITY_BECAME_FREE_CITY_MESSAGE");
            Localization::String szSummary = Localization::Lookup(
                "LOC_NOTIFICATION_FOREIGN_CITY_BECAME_FREE_CITY_SUMMARY");
            szSummary << GameCore::Context::Globals::GetConfiguration()->GetPlayerConfiguration(
                             static_cast<unsigned int>(ePreviousOwner)).GetCivilizationShortDescription();
            szSummary << pCity->GetName();
            GameCore::Reporting::Notification::Send(
                majorCiv->GetID(), 0x01084acd,
                pCity->GetComponentID(), pCity->GetLocation(), szMessage, szSummary);
        } else if (kFromPlayer.IsFreeCities()) {
            GameCore::Reporting::Notification::Manager::Edit().Update(majorCiv->GetID());
            Localization::String szMessage = Localization::Lookup(
                "LOC_NOTIFICATION_FREE_CITY_BECAME_FOREIGN_CITY_MESSAGE");
            Localization::String szSummary = Localization::Lookup(
                "LOC_NOTIFICATION_FREE_CITY_BECAME_FOREIGN_CITY_SUMMARY");
            szSummary << GameCore::Context::Globals::GetConfiguration()->GetPlayerConfiguration(
                             static_cast<unsigned int>(eNewOwner)).GetCivilizationShortDescription();
            szSummary << pCity->GetName();
            GameCore::Reporting::Notification::Send(
                majorCiv->GetID(), 0x01084acd,
                pCity->GetComponentID(), pCity->GetLocation(), szMessage, szSummary);
        }
    }
}

// Linux XP2 RVA 0x2ba1750
void TurnManager::DoBeginTurn() {
    m_pPlayer->GetAiControlManager().BeginTurn();
}

// Linux XP2 RVA 0x2ba16c0
void TurnManager::DoTurn() {
    if (!m_pPlayer->IsHuman()) m_pPlayer->GetAiControlManager().DoTurn();
}

// Linux XP2 RVA 0x2ba16f0
void TurnManager::DoTurnDeactivate() {
    if (m_pPlayer->IsMajor()) m_pPlayer->EditDiplomacy().RecordVisibilityLevels();
    m_pPlayer->GetAiControlManager().DoTurnDeactivate(true);
    m_pPlayer->EditCities().DoTurnDeactivate();
    m_pPlayer->EditResources().DoTurnDeactivate();
}

// Linux XP2 RVA 0x2ba1770
void TurnManager::DoEndTurn() {
    m_pPlayer->EditUnits().DoEndTurn();
    m_pPlayer->EditCities().DoEndTurn();
    m_pPlayer->EditCulture().DoEndTurn();
}

// Linux XP2 RVA 0x2ba17b0
void TurnManager::DoSetTurnComplete(GameCore::Events::TurnRequest::RequestSubTypes eRequestType) {
    m_pPlayer->EditCities().DoSetTurnComplete(eRequestType);
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2ba0b40
void GameCore::Player::TurnManager::Uninitialize() {
}

// Linux XP2 RVA 0x2ba0b50
void GameCore::Player::TurnManager::Reset() {
}
