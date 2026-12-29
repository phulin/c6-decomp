#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::District { class Instance; }
namespace GameCore::Game { class Instance; }
namespace GameCore { struct ImprovementInitializationParameters; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class CityID; }
namespace GameCore::Player { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Player {

class EventManager {
    GameCore::Player::Instance * m_pPlayer;
    GameCore::Message::Handle m_governmentRevokedHandle;
    GameCore::Message::Handle m_governmentEnactedHandle;
    GameCore::Message::Handle m_playerEraChangedHandle;
    GameCore::Message::Handle m_playerTechResearchedHandle;
    GameCore::Message::Handle m_playerCivicCulturevatedHandle;
    GameCore::Message::Handle m_playerDestroyedHandle;
    GameCore::Message::Handle m_cityLiberatedHandle;
    GameCore::Message::Handle m_districtConstructedHandle;
    GameCore::Message::Handle m_districtPillagedHandle;
    GameCore::Message::Handle m_districtRepairedHandle;
    GameCore::Message::Handle m_districtDestroyedHandle;
    GameCore::Message::Handle m_buildingConstructedHandle;
    GameCore::Message::Handle m_buildingDestroyedHandle;
    GameCore::Message::Handle m_projectAdvancedHandle;
    GameCore::Message::Handle m_playerResourcesChangedHandle;
    GameCore::Message::Handle m_improvementConstructedHandle;
    GameCore::Message::Handle m_improvementPillagedHandle;
    GameCore::Message::Handle m_improvementRepairedHandle;
    GameCore::Message::Handle m_improvementDestroyedHandle;
    GameCore::Message::Handle m_improvementDestroyedByUnitHandle;
    GameCore::Message::Handle m_resourceTradedHandle;
    GameCore::Message::Handle m_tradePostToBeCreatedHandle;
    GameCore::Message::Handle m_tradeRouteStartedHandle;
    GameCore::Message::Handle m_playersMetHandle;
    GameCore::Message::Handle m_warDeclaredHandle;
    GameCore::Message::Handle m_peaceDeclaredHandle;
    GameCore::Message::Handle m_featurePlacedHandle;
    GameCore::Message::Handle m_featureRemovedHandle;
    GameCore::Message::Handle m_nationalParkConstructedHandle;
    GameCore::Message::Handle m_greatPersonCreatedHandle;
    GameCore::Message::Handle m_cityBuiltHandle;
public:
    // XP2 declaration 0x2afff60
    EventManager(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2b003d0
    ~EventManager();
    // XP2 declaration 0x2b00560
    void InitializeListeners(GameCore::Game::Instance * game);
    // XP2 declaration 0x2b00540
    void Initialize(GameCore::Player::Instance * pPlayer);
    // XP2 declaration 0x2b01e20
    void Uninitialize();
    // XP2 declaration 0x2b00550
    void Reset();
private:
    // XP2 declaration 0x2b015f0
    void OnGovernmentEnacted(GameCore::Player::Instance * player, GameCore::GovernmentTypes newGovernment);
    // XP2 declaration 0x2b01620
    void OnGovernmentRetracted(GameCore::Player::Instance * player, GameCore::GovernmentTypes oldGovernment);
    // XP2 declaration 0x2b01650
    void OnPlayerEraChanged(GameCore::Player::Instance * player, GameCore::EraTypes era);
    // XP2 declaration 0x2b016b0
    void OnPlayerTechResearched(GameCore::Player::Instance * player, GameCore::TechTypes tech);
    // XP2 declaration 0x2b016f0
    void OnPlayerCivicCulturevated(GameCore::Player::Instance * player, GameCore::CivicTypes civic);
    // XP2 declaration 0x2b017e0
    void OnPlayerDestroyed(GameCore::Player::Instance * player);
    // XP2 declaration 0x2b01800
    void OnCityLiberated(GameCore::PlayerTypes liberator, const GameCore::City::Instance * pCity);
    // XP2 declaration 0x2b01830
    void OnDistrictConstructed(GameCore::District::Instance * pDistrict, bool bOriginalConstruction);
    // XP2 declaration 0x2b01870
    void OnDistrictPillaged(const GameCore::District::Instance * pDistrict);
    // XP2 declaration 0x2b01890
    void OnDistrictRepaired(const GameCore::District::Instance * pDistrict);
    // XP2 declaration 0x2b018b0
    void OnDistrictDestroyed(const GameCore::District::Instance * pDistrict);
    // XP2 declaration 0x2b018d0
    void OnBuildingConstructed(GameCore::City::Instance * pCity, GameCore::BuildingTypes eBuilding, int iPlotIndex, bool bOriginalConstruction);
    // XP2 declaration 0x2b01980
    void OnBuildingDestroyed(GameCore::City::Instance * pCity, GameCore::BuildingTypes eBuilding, int iPlotIndex, bool bOriginalConstruction);
    // XP2 declaration 0x2b019e0
    void OnProjectAdvanced(GameCore::ProjectTypes eProject, GameCore::IDType cityId);
    // XP2 declaration 0x2b01a10
    void OnCityBuilt(GameCore::City::Instance * pCity, bool bFirstInstance);
    // XP2 declaration 0x2b01a50
    void OnPlayerResourcesChanged(GameCore::Player::Instance * player, GameCore::ResourceTypes resource, GameCore::ResourceOwnershipTypes ownershipType, int amountChange);
    // XP2 declaration 0x2b01a90
    void OnImprovementConstructed(GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementInitializationParameters & params);
    // XP2 declaration 0x2b01ac0
    void OnImprovementPillaged(GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes improvement);
    // XP2 declaration 0x2b01af0
    void OnImprovementRepaired(GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes improvement);
    // XP2 declaration 0x2b01b20
    void OnImprovementDestroyed(GameCore::Map::Plot::Instance * plot, GameCore::PlayerTypes ePreviousOwner, GameCore::ImprovementTypes improvement, bool wasPillaged);
    // XP2 declaration 0x2b01b60
    void OnImprovementDestroyedByUnit(GameCore::ImprovementTypes impType, const GameCore::Unit::Instance * pUnit);
    // XP2 declaration 0x2b01b90
    void OnResourceTraded(GameCore::ResourceTypes resource, const GameCore::Player::CityID & fromCity, const GameCore::Player::CityID & toCity);
    // XP2 declaration 0x2b01bc0
    void OnTradePostToBeCreated(GameCore::City::Instance * pCity, GameCore::Player::Instance & player);
    // XP2 declaration 0x2b01bf0
    void OnTradeRouteStarted(GameCore::Player::CityID origin, GameCore::Player::CityID destination);
    // XP2 declaration 0x2b01c50
    void OnPlayersMet(GameCore::Player::Instance * firstPlayer, GameCore::Player::Instance * secondPlayer);
    // XP2 declaration 0x2b01c90
    void OnWarDeclared(GameCore::Player::Instance * declarer, GameCore::Player::Instance * receiver, GameCore::WarTypes eWarType, bool bIsJointWar);
    // XP2 declaration 0x2b01cf0
    void OnPeaceDeclared(GameCore::Player::Instance * declarer, GameCore::Player::Instance * receiver);
    // XP2 declaration 0x2b01d20
    void OnFeatureRemoved(GameCore::Map::Plot::Instance * plot, GameCore::FeatureTypes feature);
    // XP2 declaration 0x2b01d50
    void OnNationalParkConstructed(GameCore::PlayerTypes player, GameCore::PlotCoord location);
    // XP2 declaration 0x2b01d90
    void OnFeaturePlaced(GameCore::Map::Plot::Instance * plot, GameCore::FeatureTypes feature);
    // XP2 declaration 0x2b01de0
    void OnGreatPersonCreated(GameCore::Unit::Instance * greatPerson, GameCore::GreatPersonIndividualTypes individualType, GameCore::YieldTypes ePatronageYield, int iPatronagePercent);
};

} // namespace GameCore::Player
