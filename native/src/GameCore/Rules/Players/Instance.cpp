#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "Data/TypedVariant.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Manager.hpp"
#include "GameCore/Map/Territory/Container.hpp"
#include "GameCore/Map/Territory/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/List.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2bf1410
void GameCore::Rules::Players::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Players {

// Linux XP2 RVA 0x2bf13b0
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Players

// Linux XP2 RVA 0x2bf13f0
void GameCore::Rules::Players::Instance::Write(::Serialization::OStream &) {}

namespace GameCore::Rules::Players {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bf12f0
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Player.cpp",
            55, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bf1370
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bf1380
bool Instance::IsKindOf(uint type) const {
    if (type == 0xe6f44243) return true;
    if (!type) return true;
    return false;
}

// Linux XP2 RVA 0x2bf13a0
bool Instance::IsFinalKindOf(uint type) const { return type == 0xe6f44243; }

// Linux XP2 RVA 0x2bf13e0
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bf1400
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bf1420
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2bf2020
uint Instance::GetID() const { return 0xe6f44243; }

} // namespace GameCore::Rules::Players

// Linux XP2 RVA 0x2bf1450
void GameCore::Rules::Players::Instance::CityDestroyed(Player::Instance*, const City::Instance*) {
    WorldBuilder::Manager::GetInstance().IsActive();
}

// Linux XP2 RVA 0x2bf1460
void GameCore::Rules::Players::Instance::CityLiberated(
    GameCore::Player::Instance* pkPlayer, const GameCore::City::Instance* pkCity, int iReason) {
    if (!pkPlayer || !pkCity) return;
    if (pkPlayer->GetID() != pkCity->GetOwner()) return;
    if (pkPlayer->IsAlive()) return;
    if (!pkPlayer->WasEverAlive()) return;

    pkPlayer->SetAlive(true);
    if (auto* city = GameCore::City::CManager::EditCity(pkCity->GetComponentID())) {
        pkPlayer->EditCities().AddPalace(city);
        city->EditBuildQueue().CheckProduction();
    }

    GameCore::Reporting::Event::Type event(0xad6c0a71, iReason);
    GameCore::Reporting::Value value(0xf06a2af2, static_cast<int32>(pkPlayer->GetID()));
    GameCore::Reporting::Event::Send(event, value);
}

namespace GameCore::Rules::Players {

// Linux XP2 RVA 0x2bf1580
bool Instance::CanSetOriginalCapital(const GameCore::Player::Instance* pkPlayer,
                                     const GameCore::City::Instance*) {
    if (!pkPlayer) return false;
    return pkPlayer->GetCities().GetOriginalCapitalCity() == nullptr;
}

// Linux XP2 RVA 0x2bf15b0
void Instance::PlayerDefeated(GameCore::Player::Instance* pkPlayer, GameCore::PlayerTypes player,
                              GameCore::DefeatTypes) {
    if (pkPlayer->GetID() != player) return;

    pkPlayer->SetAlive(false);
    {
        GameCore::Player::Units& units = pkPlayer->EditUnits();
        auto unit = units.begin();
        const auto unitEnd = units.end();
        while (unit != unitEnd) {
            GameCore::Unit::Instance* current = &*unit;
            pkPlayer->EditUnits().DelayedDestroy(current);
            ++unit;
        }
    }

    const auto* parameters = GameCore::Context::Globals::GetParameters();
    if (!parameters->COMBAT_CITIES_OCCUPIED_FOREVER()) {
        const GameCore::Player::List& players = GameCore::Player::Manager::GetInstance().GetAliveMajors();
        auto playerIt = players.begin();
        const auto playerEnd = players.end();
        while (playerIt != playerEnd) {
            GameCore::Player::Instance* major = *playerIt;
            GameCore::Player::Cities& cities = major->EditCities();
            auto city = cities.Begin();
            while (city != cities.End()) {
                if (city->IsOccupied(true) && city->GetOwnerBeforeOccupation() == player) {
                    city->SetOccupied(false);
                    GameCore::City::Instance* liberated = cities.Find(city->GetID());
                    if (liberated) {
                        GameCore::Context::Globals::GetGame()->GetSignals().OnCityCeded.Dispatch(
                            player, liberated);
                    }
                }
                ++city;
            }
            ++playerIt;
        }
    }

    pkPlayer->EditEspionage().ReturnAllCapturedSpies();
    GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerDestroyed.Dispatch(pkPlayer);
    GameCore::Player::Processor::SetTurnComplete(
        *pkPlayer, true,
        static_cast<GameCore::Events::TurnRequest::RequestSubTypes>(0xb6fa1284));
    if (pkPlayer->IsTurnActive()) GameCore::Game::GetInstance().Update();
}

// Linux XP2 RVA 0x2bf1820
bool Instance::CanRaze(const GameCore::City::Instance* pkCity, GameCore::PlayerTypes conqueror) {
    if (GameCore::Context::Globals::GetParameters()->COMBAT_RAZE_ANY_CITY()) return true;

    const GameCore::PlayerTypes original = pkCity->GetOriginalOwner();
    const GameCore::PlayerTypes previous = pkCity->GetOwnerBeforeOccupation();
    if (conqueror == static_cast<GameCore::PlayerTypes>(-1)) conqueror = pkCity->GetOwner();
    if (pkCity->IsOriginalCapital() && GameCore::Context::Globals::GetPlayer(original).IsMajor()) return false;
    if (original == conqueror || previous == conqueror) return false;

    const GameCore::Player::Instance* owner = &GameCore::Context::Globals::GetPlayer(pkCity->GetOwner());
    if (owner->GetDiplomacy().HasAllied(original)) return false;
    return !owner->GetDiplomacy().HasAllied(previous);
}

// Linux XP2 RVA 0x2bf18f0
Localization::String Instance::GetWarmongerLevel(int iWarmongerPoints) {
    Localization::String result;
    const auto& eras = GameCore::Definitions::GetEraDefinitions();
    for (const GameCore::Definition::Era* current : eras) {
        if (current->GetWarmongerPoints() >= iWarmongerPoints) {
            return current->GetWarmongerLevelDescription();
        }
        result = current->GetWarmongerLevelDescription();
    }
    return result;
}

// Linux XP2 RVA 0x2bf19d0
bool Instance::IsAllowedToWorkFallout(GameCore::PlayerTypes ePlayer, int iPlotIndex) {
    const auto& fallout = GameCore::Game::Fallout::Manager::GetInstance();
    if (!fallout.GetFalloutPreventsWork(iPlotIndex)) return true;

    const GameCore::Player::Instance* player = GameCore::Player::Manager::GetInstance().GetValidPlayer(ePlayer);
    if (!player) return false;

    if (!player->GetDynamicProperties().GetVariant(0x231d1d4e) &&
        player->GetDynamicProperties().GetVariant(0xb88c66f5)) {
        const GameCore::Map::Plot::Instance* plot = GameCore::Context::Globals::GetMap()->GetPlot(iPlotIndex);
        if (plot) plot->GetImprovementType();
    }
    return true;
}

// Linux XP2 RVA 0x2bf1a80
void Instance::OnPlotVisibilityChanged(const GameCore::Map::Plot::Instance* pkPlot,
                                       const GameCore::Player::Instance* pkPlayer,
                                       GameCore::Player::ComponentID kRevealedBy,
                                       GameCore::PlayerTypes, bool) {
    if (!pkPlayer || !pkPlayer->IsMajor()) return;

    const int player = static_cast<int>(pkPlayer->GetID());
    const GameCore::CivilizationTypes civilization = pkPlayer->GetCivilizationType();
    const int plotIndex = pkPlot->GetIndex();
    GameCore::Unit::Instance* unit = nullptr;
    if (kRevealedBy.GetType() == GameCore::Player::ComponentID::UNIT) {
        unit = GameCore::Unit::CManager::EditUnit(kRevealedBy);
    }

    if (GameCore::Map::Feature::Manager::Get().IsVolcano(plotIndex)) {
        const GameCore::CivilizationTypes discoverer = pkPlayer->GetCivilizationType();
        GameCore::Map::Feature::Manager::Edit().DiscoverVolcano(plotIndex, discoverer);
        if (unit) {
            GameCore::Context::Globals::GetGame()->GetSignals().OnUnitDiscoveredVolcano.Dispatch(unit, plotIndex);
        }
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x7d35ca0c), pkPlot->GetLocation(), player);
    }

    const auto* feature = GameCore::Definitions::GetFeatureDefinitions().Find(
        GameCore::Utilities::MakeHash("FEATURE_FLOODPLAINS_GRASSLAND"));
    if (feature) {
        const int featureIndex = feature->GetCollectionIndex();
        if (static_cast<int>(pkPlot->GetFeatureType()) == featureIndex) {
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0xee846031), pkPlot->GetLocation(), player);
        }
    }

    feature = GameCore::Definitions::GetFeatureDefinitions().Find(
        GameCore::Utilities::MakeHash("FEATURE_FLOODPLAINS_PLAINS"));
    if (feature) {
        const int featureIndex = feature->GetCollectionIndex();
        if (static_cast<int>(pkPlot->GetFeatureType()) == featureIndex) {
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0xee846031), pkPlot->GetLocation(), player);
        }
    }

    feature = GameCore::Definitions::GetFeatureDefinitions().Find(
        GameCore::Utilities::MakeHash("FEATURE_FLOODPLAINS"));
    if (feature) {
        const int featureIndex = feature->GetCollectionIndex();
        if (static_cast<int>(pkPlot->GetFeatureType()) == featureIndex) {
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0xee846031), pkPlot->GetLocation(), player);
        }
    }

    if (pkPlot->GetFeatureType() == static_cast<GameCore::FeatureTypes>(0x52b57726)) {
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0xee846031), pkPlot->GetLocation(), player);
    }

    feature = GameCore::Definitions::GetFeatureDefinitions().Find(
        GameCore::Utilities::MakeHash("FEATURE_GEOTHERMAL_FISSURE"));
    if (feature) {
        const int featureIndex = feature->GetCollectionIndex();
        if (static_cast<int>(pkPlot->GetFeatureType()) == featureIndex) {
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x8bed8ec4), pkPlot->GetLocation(), player);
        }
    }

    if (pkPlot->IsRiver()) {
        GameCore::Map::River::Manager::Edit().DiscoverRiver(plotIndex, civilization);
    }

    GameCore::Map::Territory::Instance* territory =
        GameCore::Map::Territory::Container::Edit().EditAtPlot(pkPlot->GetLocation());
    if (territory && territory->GetName().IsEmpty()) {
        GameCore::Map::Terrain::Manager::Edit().DiscoverTerritory(territory, plotIndex, civilization);
    }
}

// Linux XP2 RVA 0x2bf1de0
void Instance::PlayerIntroduced(GameCore::PlayerTypes ePlayer, GameCore::PlayerIntroductionTypes eReason) {
    if (ePlayer != static_cast<GameCore::PlayerTypes>(-1)) {
        {
            GameCore::Reporting::Event::Type event(0xa4b6c9d5, static_cast<uint>(eReason));
            GameCore::Reporting::Value value(0xf06a2af2, static_cast<int32>(ePlayer));
            GameCore::Reporting::Event::Send(event, value);
        }
        const GameCore::Player::Instance* player =
            GameCore::Player::Manager::GetInstance().GetValidPlayer(ePlayer);
        if (player) {
            GameCore::Context::Globals::GetGame()->GetSignals().OnPlayerIntroduced.Dispatch(player, eReason);
        }
    }
}

} // namespace GameCore::Rules::Players
