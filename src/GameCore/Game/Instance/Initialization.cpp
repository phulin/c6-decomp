#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"

#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"

#include <algorithm>
#include <utility>

namespace Simulation::Initialization {

// Linux XP2 RVA 0x26614d0
void GameState::OnMapInitialized(GameCore::Map::Instance*) {}

namespace {
bool& RegisterGameFields(GameState& state) {
    auto& archive = state.archive;
    archive.variables.reserve(6);
    archive.Register("m_iCurrentTurn", &state.processor.turn);
    archive.Register("m_iMaxTurns", &state.game.max_turns);
    archive.Register("m_kSyncRandom", &state.gameplay);
    archive.Register("m_kKeyedParameters", &state.keyed_parameters);
    archive.Register("m_kProperties", &state.game.properties);
    archive.Register("m_gamePaused", &state.pause.paused);
    // This is the complete registration set for the lifetime of the game.
    return archive.variables[2].dirty;
}
} // namespace

GameState::GameState(Components::Game& owner, GameCore::Configuration::Game::Instance& config, GameCore::Random& map_random, Effects& host)
    : gameplay(owner.gameplay),
      game{.config = config, .processor = processor, .gameplay = gameplay, .map_random = map_random,
           .effects = host, .capability_manager = &GameCore::Game::Capabilities::Manager::Edit(&owner.EditParent()),
           .components = &owner, .signals = {}},
      archive(&owner, "Game::Instance", owner.EditParent().sync),
      gameplay_changed(RegisterGameFields(*this)) {}

GameState::~GameState() = default;

GameState* OwnedState(Initializer& game) {
    auto* state = Components::Game::IsInstanced(game) ? Components::Game::Edit(game).state.get() : nullptr;
    return state && &state->game == &game ? state : nullptr;
}

GameCore::Random& EditGameplay(Initializer& game) noexcept {
    auto* state = OwnedState(game);
    return SyncRandomVariable{game.gameplay, state ? &state->gameplay_changed : nullptr}.edit();
}

} // namespace Simulation::Initialization

namespace Simulation::Components {

Game::Game(Context& context, Resolve resolver) : parent(context), resolve(std::move(resolver)) {
    components = this;
    GameCore::Rules::Manager::Create(*this);
}

// Linux XP2 RVA 0x2660670
Game::Game(Context& context, Resolve resolver, GameCore::Configuration::Game::Instance& config,
           GameCore::Random& map_random, Initialization::Effects& host)
    : parent(context), resolve(std::move(resolver)),
      state(std::make_unique<Initialization::GameState>(*this, config, map_random, host)) {
    components = this;
    GameCore::Rules::Manager::Create(*this);
    gameplay_dirty = &state->gameplay_changed;
    state->processor.auto_player_game = true;
    Initialization::EditGameplay(state->game).SetSynchronous(true);
    state->archive.SetID(GameCore::Player::ComponentID{GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME}.GetBits());
}

}

namespace GameCore::XP2::Game {

// Linux XP2 RVA 0x2d76b70
Instance::Instance(Simulation::Components::Context& context, Simulation::Components::Resolve resolver, GameCore::Configuration::Game::Instance& config,
                 GameCore::Random& map_random, Simulation::Initialization::Effects& host)
    : Simulation::Components::Game(context, std::move(resolver), config, map_random, host) {}

} // namespace GameCore::XP2::Game

namespace Simulation::Components {

GameCore::Map::Instance& Game::BindMap(GameCore::Map::IInstance& grid, const Wonders::World& land) {
    if (!state || state->game.map_instance || map)
        throw std::logic_error("bind the game map before creating map components");
    auto& game = state->game;
    game.map = &grid;
    auto live = std::make_unique<GameCore::Map::Instance>(grid, land, parent.sync);
    if (live->GetGame() != this)
        throw std::invalid_argument("map placement belongs to another game");
    m_pkMap = std::move(live);
    game.map_instance = m_pkMap.get();
    return *m_pkMap;
}

// Linux XP2 RVA 0x2660a70
Game::~Game() {
    analysis.reset();
    players.SetInstance(nullptr);
    base_player_manager.reset();
    m_pkMap.reset();
    map.reset();
    global_ai_service.reset();
    victory.reset();
    parameters_service.reset();
    summary.reset();
    delete m_pkGameSummary;
    m_pkGameSummary = nullptr;
    if (state) {
        state->map_initialized.Unsubscribe();
        state->game.signals.reset();
        state->game.game_effects = nullptr;
        state->effects.reset();
    }
    while (!m_kComponentRegistry.empty()) m_kComponentRegistry.pop_back();
    if (state) {
        gameplay_dirty = &gameplay_changed;
        auto& archive = state->archive;
        archive.ReleaseLast(); // pause
        archive.ReleaseLast(); // properties
        state->game.properties.clear();
        archive.ReleaseLast(); // keyed parameters
        state->keyed_parameters.clear();
        archive.Close();
    }
}

} // namespace Simulation::Components

namespace Simulation::Initialization {

WorldEffects::WorldEffects(Initializer& game) : game(game) {}

bool KeyedParameters::empty() const { return scalars.empty() && arrays.empty(); }

void KeyedParameters::clear() {
    scalars.clear();
    arrays.clear();
}

} // namespace Simulation::Initialization
