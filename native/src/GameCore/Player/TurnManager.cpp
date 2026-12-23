#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Manager.hpp"
#include "GameCore/City/Commands/Command.hpp"
#include "GameCore/City/Commands/Destroy.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Commands/Request.hpp"
#include "GameCore/City/TurnManager.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Diplomacy/Deal/Instance.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Climate/ClimateData.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Eras.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Formations.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Heroes.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Quests.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Scoring.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Rules/Improvements/Functions.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/Rules/Placement/Functions.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "RecycledIDContainer.inl"
#include "Types/Vector.inl"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Message/Signal.inl"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "GameCore/Player/TurnManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"

// Linux XP2 RVA 0x2ba0b40
void GameCore::Player::TurnManager::Uninitialize() {
}

// Linux XP2 RVA 0x2ba0b50
void GameCore::Player::TurnManager::Reset() {
}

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
            cityIt = kPlayerCities.Begin();
            for (; cityIt != kPlayerCities.End(); cityIt++) {
                GameCore::City::Instance* pCity = kPlayerCities.Find(cityIt->GetID());
                if (pCity) {
                    pCity->EditTurnManager().DoTurnActivate();
                    if (pCity->GetCulturalIdentity().GetTransferPlayer() != GameCore::PlayerTypes::NO_PLAYER) {
                        unsigned int cityId = pCity->GetID();
                        transferCities.push_back(static_cast<unsigned int&&>(cityId));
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
        unitIt = kPlayerUnits.Begin();
        for (; unitIt != kPlayerUnits.End(); unitIt++) {
            GameCore::Unit::Instance* pUnit = kPlayerUnits.Find(unitIt->GetID());
            GameCore::Unit::Manager::Edit().RestoreMovement(pUnit);
            GameCore::Unit::Manager::Edit().RestoreAttacksRemaining(pUnit);
            GameCore::Unit::Operations::Manager::Edit().TurnStartCheck(pUnit);
            pUnit->EditExperience().CheckPromoteNotification();
            pUnit->SetProcessedTurn(false);
        }
        GameCore::Player::Formations& kFormation = m_pPlayer->EditFormations();
        RecycledIDContainer<GameCore::Formation::Instance, 8, 16>::iterator itrFormationEnd = kFormation.End();
        RecycledIDContainer<GameCore::Formation::Instance, 8, 16>::iterator itrFormation = kFormation.Begin();
        for (; itrFormation != itrFormationEnd; ++itrFormation) {
            (*itrFormation).RestoreMovement();
        }
    }
    GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerTurnInitializationComplete.Dispatch(m_pPlayer);
    GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerNewTurnPhaseStarted.Dispatch(m_pPlayer);
    m_pPlayer->UpdateInfluenceMap();
    m_pPlayer->GetAiControlManager().DoTurnActivate(true);
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2ba0b20
TurnManager::~TurnManager() = default;

} // namespace GameCore::Player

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
    GameCore::Reporting::Notification::Type type(0xf44f1408);
    GameCore::Reporting::Notification::Send(ePreviousOwner, type, pCity->GetLocation(), szMessage, szSummary);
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
        GameCore::Reporting::Notification::Type rebelledType(0x291bf084);
        GameCore::Reporting::Notification::Send(eNewOwner, rebelledType, pCity->GetLocation());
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
    const eastl::fixed_vector<GameCore::Player::Instance*, 64, true, eastl::allocator>& aliveMajors =
        GameCore::Context::Globals::GetPlayerManager().GetAliveMajors();
    for (GameCore::Player::Instance* const& majorCiv : aliveMajors) {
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
            GameCore::Reporting::Notification::Type notificationType(0x01084acd);
            GameCore::Player::CityID cityID = pCity->GetComponentID();
            GameCore::Reporting::Notification::Send(majorCiv->GetID(), notificationType, cityID,
                                                     pCity->GetLocation(), szMessage, szSummary);
        } else if (kFromPlayer.IsFreeCities()) {
            GameCore::Reporting::Notification::Manager::Edit().Update(majorCiv->GetID());
            Localization::String szMessage = Localization::Lookup(
                "LOC_NOTIFICATION_FREE_CITY_BECAME_FOREIGN_CITY_MESSAGE");
            Localization::String szSummary = Localization::Lookup(
                "LOC_NOTIFICATION_FREE_CITY_BECAME_FOREIGN_CITY_SUMMARY");
            szSummary << GameCore::Context::Globals::GetConfiguration()->GetPlayerConfiguration(
                             static_cast<unsigned int>(eNewOwner)).GetCivilizationShortDescription();
            szSummary << pCity->GetName();
            GameCore::Reporting::Notification::Type notificationType(0x01084acd);
            GameCore::Player::CityID cityID = pCity->GetComponentID();
            GameCore::Reporting::Notification::Send(majorCiv->GetID(), notificationType, cityID,
                                                     pCity->GetLocation(), szMessage, szSummary);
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
