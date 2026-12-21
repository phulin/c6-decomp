#include "GameCore/Player/Manager.hpp"
#include "GameEffects/Objects/Team.hpp"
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
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IModifierObjectInterface.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlayerHasImprovement.hpp"

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23efd60
GameCore::Game::Instance * Team::EditGame() { return GameCore::Context::Globals::EditGame(); }

// Linux XP2 RVA 0x23efd80
const GameCore::Game::Instance * Team::GetGame() const { return GameCore::Context::Globals::GetGame(); }

} // namespace GameEffects::Objects

// Linux XP2 RVA 0x23efc40
bool GameEffects::Objects::Team::IsTemporary() const { return false; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x23efc50
GameCore::Player::Instance * Team::EditPlayer() {
    return GameCore::Context::Globals::GetPlayerManager().EditValidPlayer(GetPlayerId());
}

// Linux XP2 RVA 0x23efc90
const GameCore::Player::Instance * Team::GetPlayer() const {
    return GameCore::Context::Globals::GetPlayerManager().GetValidPlayer(GetPlayerId());
}

// Linux XP2 RVA 0x23efdc0
const GameCore::Player::List * Team::GetTeamPlayers() const {
    const auto id = GetTeam();
    return id == GameCore::TeamTypes(-1) ? nullptr : GameCore::Context::Globals::GetPlayerManager().GetTeamPlayers(id);
}

} // namespace GameEffects::Objects
