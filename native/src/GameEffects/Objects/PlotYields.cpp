#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/Objects/PlotYields.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Appeal/Instance.hpp"
#include "GameCore/Rules/Placement/ExpelOptions.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/Validation.hpp"

// Linux XP2 RVA 0x23ee460
bool GameEffects::Objects::PlotYields::IsFixedLocation() const {
    return true;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ee250
GameCore::Game::Instance * PlotYields::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23ee270
const GameCore::Game::Instance * PlotYields::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23ee240
bool GameEffects::Objects::PlotYields::IsTemporary() const { return true; }

// Linux XP2 RVA 0x23ee290
GameEffects::PlotYieldData & GameEffects::Objects::PlotYields::EditPlotYields() { return m_PlotYields; }

// Linux XP2 RVA 0x23ee2b0
const GameEffects::PlotYieldData & GameEffects::Objects::PlotYields::GetPlotYields() const { return m_PlotYields; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ee320
GameCore::Player::Instance * PlotYields::EditPlayer() {
    const auto owner = GetPlayerId();
    if (owner == GameCore::PlayerTypes(-1)) return nullptr;
    return GameCore::Context::Globals::GetPlayerManager().EditValidPlayer(owner);
}

// Linux XP2 RVA 0x23ee3b0
const GameCore::Player::Instance * PlotYields::GetPlayer() const {
    const auto owner = GetPlayerId();
    if (owner == GameCore::PlayerTypes(-1)) return nullptr;
    return GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(owner);
}

// Linux XP2 RVA 0x23ee480
GameCore::City::Instance * PlotYields::EditCity() {
    const auto city = GetCityComponentId();
    if (!city.IsValid()) return nullptr;
    const auto& player = GameCore::Context::Globals::GetPlayer(city.GetOwner());
    return player.GetCities().Find(city.GetID());
}

// Linux XP2 RVA 0x23ee4e0
GameCore::Player::ComponentID PlotYields::GetCityComponentId() const {
    const auto* plot = m_PlotYields.GetPlot();
    return plot ? plot->GetCityAttributes().GetOwningCity() : GameCore::Player::CityID{};
}

// Linux XP2 RVA 0x23ee550
const GameCore::City::Instance * PlotYields::GetCity() const {
    const auto city = GetCityComponentId();
    if (!city.IsValid()) return nullptr;
    const auto& player = GameCore::Context::Globals::GetPlayer(city.GetOwner());
    return player.GetCities().Find(city.GetID());
}

// Linux XP2 RVA 0x23ee610
const GameCore::Player::List * PlotYields::GetTeamPlayers() const {
    const auto team = GetTeam();
    return team == GameCore::TeamTypes(-1) ? nullptr : GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(team);
}

} // namespace GameEffects::Objects
