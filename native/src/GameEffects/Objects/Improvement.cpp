#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/Objects/Improvement.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlayerHasImprovement.hpp"

// Linux XP2 RVA 0x23ed0b0
bool GameEffects::Objects::Improvement::IsFixedLocation() const {
    return true;
}

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ed1b0
GameCore::Game::Instance * Improvement::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23ed1d0
const GameCore::Game::Instance * Improvement::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23ecdf0
bool GameEffects::Objects::Improvement::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23ecc10
const GameCore::City::Instance * Improvement::GetCity() const {
    const auto city = GetCityComponentId();
    const auto* player = GetPlayer();
    return player ? player->GetCities().Find(city.GetID()) : nullptr;
}

// Linux XP2 RVA 0x23ecf00
GameCore::ImprovementTypes Improvement::GetImprovement() const {
    return m_Improvement.eImprovement;
}

// Linux XP2 RVA 0x23ecf20
GameCore::City::Instance * Improvement::EditCity() {
    const auto city = GetCityComponentId();
    const auto* player = GetPlayer();
    return player ? player->GetCities().Find(city.GetID()) : nullptr;
}

// Linux XP2 RVA 0x23ecf70
GameCore::Player::ComponentID Improvement::GetCityComponentId() const {
    return m_Improvement.CityId;
}

// Linux XP2 RVA 0x23ecf90
const GameCore::Player::Instance * Improvement::GetPlayer() const {
    return GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(GetPlayerId());
}

// Linux XP2 RVA 0x23ed0d0
GameCore::Player::Instance * Improvement::EditPlayer() {
    return GameCore::Context::Globals::GetPlayerManager().EditValidPlayer(GetPlayerId());
}

// Linux XP2 RVA 0x23ed170
const GameCore::Player::List * Improvement::GetTeamPlayers() const {
    const auto id = GetTeam();
    return id == GameCore::TeamTypes(-1) ? nullptr : GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(id);
}

} // namespace GameEffects::Objects
