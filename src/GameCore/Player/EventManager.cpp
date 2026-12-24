#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/RandomAgendaForCivic.hpp"
#include "GameCore/Definition/Visibility.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initializer.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2b00540
void EventManager::Initialize(GameCore::Player::Instance * value) { this->m_pPlayer = value; }

// Linux XP2 RVA 0x2b00550
void EventManager::Reset() {}

// Linux XP2 RVA 0x2afff60
EventManager::EventManager(GameCore::Player::Instance * pPlayer) : m_pPlayer(pPlayer) {}

// Linux XP2 RVA 0x2b003d0
EventManager::~EventManager() {}

// Linux XP2 RVA 0x2b00560
void EventManager::InitializeListeners(GameCore::Game::Instance * game) {
    if (!game) return;

    m_governmentEnactedHandle = game->GetSignals().OnGovernmentEnacted.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnGovernmentEnacted));
    m_governmentRevokedHandle = game->GetSignals().OnGovernmentRetracted.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnGovernmentRetracted));
    m_playerEraChangedHandle = m_pPlayer->GetSignals().OnPlayerEraChanged.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnPlayerEraChanged));
    m_playerTechResearchedHandle = game->GetSignals().OnTechnologyResearched.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnPlayerTechResearched));
    m_playerCivicCulturevatedHandle = game->GetSignals().OnCivicCulturevated.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnPlayerCivicCulturevated));
    m_playerDestroyedHandle = game->GetSignals().OnPlayerDestroyed.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnPlayerDestroyed));
    m_cityLiberatedHandle = game->GetSignals().OnCityLiberated.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnCityLiberated));
    m_districtConstructedHandle = game->GetSignals().OnDistrictConstructed.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnDistrictConstructed));
    m_districtPillagedHandle = game->GetSignals().OnDistrictPillaged.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnDistrictPillaged));
    m_districtRepairedHandle = game->GetSignals().OnDistrictRepaired.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnDistrictRepaired));
    m_districtDestroyedHandle = game->GetSignals().OnDistrictDestroyed.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnDistrictDestroyed));
    m_buildingConstructedHandle = game->GetSignals().OnBuildingConstructed.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnBuildingConstructed));
    m_buildingDestroyedHandle = game->GetSignals().OnBuildingDestroyed.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnBuildingDestroyed));
    m_projectAdvancedHandle = m_pPlayer->GetSignals().OnProjectAdvancedInCity.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnProjectAdvanced));
    m_cityBuiltHandle = game->GetSignals().OnCityBuilt.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnCityBuilt));
    m_playerResourcesChangedHandle = game->GetSignals().OnPlayerResourcesChanged.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnPlayerResourcesChanged));
    m_improvementConstructedHandle = game->GetSignals().OnImprovementConstructed.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnImprovementConstructed));
    m_improvementPillagedHandle = game->GetSignals().OnImprovementPillaged.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnImprovementPillaged));
    m_improvementRepairedHandle = game->GetSignals().OnImprovementRepaired.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnImprovementRepaired));
    m_improvementDestroyedHandle = game->GetSignals().OnImprovementDestroyed.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnImprovementDestroyed));
    m_improvementDestroyedByUnitHandle = game->GetSignals().OnImprovementDestroyedByUnit.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnImprovementDestroyedByUnit));
    m_resourceTradedHandle = game->GetSignals().OnResourceTraded.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnResourceTraded));
    m_tradePostToBeCreatedHandle = game->GetSignals().TradePostToBeCreated.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnTradePostToBeCreated));
    m_tradeRouteStartedHandle = game->GetSignals().OnTradeRouteStarted.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnTradeRouteStarted));
    m_playersMetHandle = game->GetSignals().OnPlayersMet.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnPlayersMet));
    m_warDeclaredHandle = game->GetSignals().OnWarDeclared.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnWarDeclared));
    m_peaceDeclaredHandle = game->GetSignals().OnPeaceDeclared.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnPeaceDeclared));
    m_featureRemovedHandle = game->GetSignals().OnFeatureRemoved.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnFeatureRemoved));
    m_nationalParkConstructedHandle = game->GetSignals().OnNationalParkConstructed.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnNationalParkConstructed));
    m_featurePlacedHandle = game->GetSignals().OnFeaturePlaced.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnFeaturePlaced));
    m_greatPersonCreatedHandle = game->GetSignals().OnGreatPersonCreated.Subscribe(
        GameCore::Message::Slot(this, &EventManager::OnGreatPersonCreated));
}

// Linux XP2 RVA 0x2b015f0
void EventManager::OnGovernmentEnacted(GameCore::Player::Instance * player, GameCore::GovernmentTypes newGovernment) {
    m_pPlayer->EditInfluence().OnGovernmentEnacted(player, newGovernment);
}

// Linux XP2 RVA 0x2b01620
void EventManager::OnGovernmentRetracted(GameCore::Player::Instance * player, GameCore::GovernmentTypes oldGovernment) {
    m_pPlayer->EditInfluence().OnGovernmentRetracted(player, oldGovernment);
}

// Linux XP2 RVA 0x2b01650
void EventManager::OnPlayerEraChanged(GameCore::Player::Instance * player, GameCore::EraTypes era) {
    m_pPlayer->EditTechs().OnPlayerEraChanged(player, era);
    m_pPlayer->EditCulture().OnPlayerEraChanged(player, era);
    m_pPlayer->EditTrade().OnPlayerEraChanged(player, era);
}

// Linux XP2 RVA 0x2b016b0
void EventManager::OnPlayerTechResearched(GameCore::Player::Instance * player, GameCore::TechTypes tech) {
    m_pPlayer->EditTechs().OnPlayerTechResearched(player, tech);
    m_pPlayer->EditResources().OnPlayerTechResearched(player, tech);
}

// Linux XP2 RVA 0x2b016f0
void EventManager::OnPlayerCivicCulturevated(GameCore::Player::Instance * player, GameCore::CivicTypes civic) {
    m_pPlayer->EditCulture().OnPlayerCivicCulturevated(player, civic);
    m_pPlayer->EditResources().OnPlayerCivicCulturevated(player, civic);
    if (m_pPlayer != player) return;

    const auto & civicDef = GameCore::Definitions::GetCivicDefinitions().At(static_cast<uint32_t>(civic));
    const auto & randomAgendaDefinitions = GameCore::Definitions::GetRandomAgendaForCivicDefinitions();
    for (const auto & randomCivicAgenda : randomAgendaDefinitions) {
        if (randomCivicAgenda->GetCivicReference()->GetCollectionIndex() != static_cast<uint32_t>(civic)) continue;
        const int numRandomAgendas = randomCivicAgenda->GetNumAgendas();
        const auto & agendaTags = randomCivicAgenda->GetAgendaTagCollection();
        const auto * visibility = randomCivicAgenda->GetVisibilityReference();
        GameCore::Game::Initializer::InitializePlayerRandomAgendas(
            numRandomAgendas, agendaTags, static_cast<GameCore::DiplomaticVisibilityTypes>(visibility->GetCollectionIndex()), player->GetID());
    }
}

// Linux XP2 RVA 0x2b017e0
void EventManager::OnPlayerDestroyed(GameCore::Player::Instance * player) {
    m_pPlayer->EditInfluence().OnPlayerDestroyed(player);
}

// Linux XP2 RVA 0x2b01800
void EventManager::OnCityLiberated(GameCore::PlayerTypes liberator, const GameCore::City::Instance * pCity) {
    m_pPlayer->EditInfluence().OnCityLiberated(liberator, pCity);
}

// Linux XP2 RVA 0x2b01830
void EventManager::OnDistrictConstructed(GameCore::District::Instance * pDistrict, bool bOriginalConstruction) {
    m_pPlayer->EditResources().OnDistrictConstructed(pDistrict);
    m_pPlayer->EditDistricts().OnDistrictConstructed(pDistrict, bOriginalConstruction);
}

// Linux XP2 RVA 0x2b01870
void EventManager::OnDistrictPillaged(const GameCore::District::Instance * pDistrict) {
    m_pPlayer->EditResources().OnDistrictPillaged(pDistrict);
}

// Linux XP2 RVA 0x2b01890
void EventManager::OnDistrictRepaired(const GameCore::District::Instance * pDistrict) {
    m_pPlayer->EditResources().OnDistrictRepaired(pDistrict);
}

// Linux XP2 RVA 0x2b018b0
void EventManager::OnDistrictDestroyed(const GameCore::District::Instance * pDistrict) {
    m_pPlayer->EditResources().OnDistrictDestroyed(pDistrict);
}

// Linux XP2 RVA 0x2b018d0
void EventManager::OnBuildingConstructed(GameCore::City::Instance * pCity, GameCore::BuildingTypes eBuilding, int iPlotIndex, bool bOriginalConstruction) {
    m_pPlayer->EditResources().OnBuildingConstructed(pCity, eBuilding, iPlotIndex, bOriginalConstruction);
    m_pPlayer->EditCulture().OnPlayerCreatesBuilding(pCity, eBuilding, iPlotIndex, bOriginalConstruction);
    m_pPlayer->EditDistricts().OnBuildingConstructed(pCity, eBuilding, iPlotIndex, bOriginalConstruction);
    m_pPlayer->EditTechs().OnBuildingConstructed(pCity, eBuilding, iPlotIndex, bOriginalConstruction);
    m_pPlayer->EditCulture().OnBuildingConstructed(pCity, eBuilding, iPlotIndex, bOriginalConstruction);
}

// Linux XP2 RVA 0x2b01980
void EventManager::OnBuildingDestroyed(GameCore::City::Instance * pCity, GameCore::BuildingTypes eBuilding, int iPlotIndex, bool bOriginalConstruction) {
    m_pPlayer->EditResources().OnBuildingDestroyed(pCity, eBuilding, iPlotIndex, bOriginalConstruction);
    m_pPlayer->EditCulture().OnPlayerBuildingDestroyed(pCity, eBuilding, iPlotIndex, bOriginalConstruction);
}

// Linux XP2 RVA 0x2b019e0
void EventManager::OnProjectAdvanced(GameCore::ProjectTypes eProject, GameCore::IDType cityId) {
    m_pPlayer->EditGreatPeoplePoints().OnProjectAdvanced(eProject, cityId);
}

// Linux XP2 RVA 0x2b01a10
void EventManager::OnCityBuilt(GameCore::City::Instance * pCity, bool bFirstInstance) {
    if (pCity->GetOwner() != m_pPlayer->GetID()) return;
    GameCore::Player::Governors::Edit(m_pPlayer).HandleGovernorTitleMessaging();
}

// Linux XP2 RVA 0x2b01a50
void EventManager::OnPlayerResourcesChanged(GameCore::Player::Instance * player, GameCore::ResourceTypes resource, GameCore::ResourceOwnershipTypes ownershipType, int amountChange) {
    m_pPlayer->EditInfluence().OnPlayerResourcesChanged(player, resource, ownershipType, amountChange);
}

// Linux XP2 RVA 0x2b01a90
void EventManager::OnImprovementConstructed(GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementInitializationParameters & params) {
    m_pPlayer->EditResources().OnImprovementConstructed(plot, params);
}

// Linux XP2 RVA 0x2b01ac0
void EventManager::OnImprovementPillaged(GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes improvement) {
    m_pPlayer->EditResources().OnImprovementPillaged(plot, improvement);
}

// Linux XP2 RVA 0x2b01af0
void EventManager::OnImprovementRepaired(GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes improvement) {
    m_pPlayer->EditResources().OnImprovementRepaired(plot, improvement);
}

// Linux XP2 RVA 0x2b01b20
void EventManager::OnImprovementDestroyed(GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes ePreviousOwner, GameCore::ImprovementTypes improvement, bool wasPillaged) {
    m_pPlayer->EditResources().OnImprovementDestroyed(plot, ePreviousOwner, improvement, wasPillaged);
}

// Linux XP2 RVA 0x2b01b60
void EventManager::OnImprovementDestroyedByUnit(GameCore::ImprovementTypes impType, const GameCore::Unit::Instance * pUnit) {
    m_pPlayer->EditStats().OnPlayerClearedBanditCamp(impType, pUnit);
}

// Linux XP2 RVA 0x2b01b90
void EventManager::OnResourceTraded(GameCore::ResourceTypes resource, const GameCore::Player::CityID & fromCity, const GameCore::Player::CityID & toCity) {
    m_pPlayer->EditResources().OnResourceTraded(resource, fromCity, toCity);
}

// Linux XP2 RVA 0x2b01bc0
void EventManager::OnTradePostToBeCreated(GameCore::City::Instance * pCity, GameCore::Player::Instance & player) {
    m_pPlayer->EditTrade().OnTradePostToBeCreated(pCity, player);
}

// Linux XP2 RVA 0x2b01bf0
void EventManager::OnTradeRouteStarted(GameCore::Player::CityID origin, GameCore::Player::CityID destination) {
    m_pPlayer->EditInfluence().OnTradeRouteStarted(origin, destination);
}

// Linux XP2 RVA 0x2b01c50
void EventManager::OnPlayersMet(GameCore::Player::Instance * firstPlayer, GameCore::Player::Instance * secondPlayer) {
    m_pPlayer->EditInfluence().OnPlayersMet(firstPlayer, secondPlayer);
    m_pPlayer->EditTrade().OnPlayersMet(firstPlayer, secondPlayer);
}

// Linux XP2 RVA 0x2b01c90
void EventManager::OnWarDeclared(GameCore::Player::Instance * declarer, GameCore::Player::Instance * receiver, GameCore::WarTypes eWarType, bool bIsJointWar) {
    m_pPlayer->EditDiplomacy().OnWarDeclared(declarer, receiver, eWarType, bIsJointWar);
    m_pPlayer->EditInfluence().OnWarDeclared(declarer, receiver, eWarType);
}

// Linux XP2 RVA 0x2b01cf0
void EventManager::OnPeaceDeclared(GameCore::Player::Instance * declarer, GameCore::Player::Instance * receiver) {
    m_pPlayer->EditInfluence().OnPeaceDeclared(declarer, receiver);
}

// Linux XP2 RVA 0x2b01d20
void EventManager::OnFeatureRemoved(GameCore::Map::Plot::Instance * plot, GameCore::FeatureTypes feature) {
    m_pPlayer->EditStats().OnPlayerRemovedPlotFeature(plot, feature);
}

// Linux XP2 RVA 0x2b01d50
void EventManager::OnNationalParkConstructed(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    m_pPlayer->EditStats().OnNationalParkConstructed(player, location);
}

// Linux XP2 RVA 0x2b01d90
void EventManager::OnFeaturePlaced(GameCore::Map::Plot::Instance * plot, GameCore::FeatureTypes feature) {
    m_pPlayer->EditStats().OnPlayerPlacedFeature(plot, feature);
    if (feature == static_cast<GameCore::FeatureTypes>(0x0a220944))
        m_pPlayer->EditStats().OnPlayerPlacedForest(plot, feature);
}

// Linux XP2 RVA 0x2b01de0
void EventManager::OnGreatPersonCreated(GameCore::Unit::Instance * greatPerson, GameCore::GreatPersonIndividualTypes individualType, GameCore::YieldTypes ePatronageYield, int iPatronagePercent) {
    m_pPlayer->EditGreatPeoplePoints().OnGreatPersonCreated(greatPerson, individualType, ePatronageYield, iPatronagePercent);
}

// Linux XP2 RVA 0x2b01e20
void EventManager::Uninitialize() {
    if (!GameCore::Context::Globals::EditGame()) return;

    m_governmentEnactedHandle.Unsubscribe();
    m_governmentRevokedHandle.Unsubscribe();
    m_playerEraChangedHandle.Unsubscribe();
    m_playerTechResearchedHandle.Unsubscribe();
    m_playerCivicCulturevatedHandle.Unsubscribe();
    m_playerDestroyedHandle.Unsubscribe();
    m_cityLiberatedHandle.Unsubscribe();
    m_districtConstructedHandle.Unsubscribe();
    m_districtPillagedHandle.Unsubscribe();
    m_districtRepairedHandle.Unsubscribe();
    m_districtDestroyedHandle.Unsubscribe();
    m_buildingConstructedHandle.Unsubscribe();
    m_buildingDestroyedHandle.Unsubscribe();
    m_projectAdvancedHandle.Unsubscribe();
    m_cityBuiltHandle.Unsubscribe();
    m_playerResourcesChangedHandle.Unsubscribe();
    m_improvementConstructedHandle.Unsubscribe();
    m_improvementPillagedHandle.Unsubscribe();
    m_improvementRepairedHandle.Unsubscribe();
    m_improvementDestroyedHandle.Unsubscribe();
    m_improvementDestroyedByUnitHandle.Unsubscribe();
    m_resourceTradedHandle.Unsubscribe();
    m_tradePostToBeCreatedHandle.Unsubscribe();
    m_tradeRouteStartedHandle.Unsubscribe();
    m_playersMetHandle.Unsubscribe();
    m_warDeclaredHandle.Unsubscribe();
    m_peaceDeclaredHandle.Unsubscribe();
    m_featureRemovedHandle.Unsubscribe();
    m_nationalParkConstructedHandle.Unsubscribe();
    m_featurePlacedHandle.Unsubscribe();
    m_greatPersonCreatedHandle.Unsubscribe();
}

} // namespace GameCore::Player
