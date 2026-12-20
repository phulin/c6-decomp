#include "GameCore/Game/Instance/ComponentEntry.hpp"
#include "Simulation/SyncRandomVariable.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/YieldMonitor/Instance.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "Simulation/Components/Context.hpp"

#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"

#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameEffects/Collections/AllCapitalCities.hpp"
#include "GameEffects/Collections/AllCapturedCities.hpp"
#include "GameEffects/Collections/AllTeams.hpp"
#include "GameEffects/Collections/MajorOpposingTeams.hpp"
#include "GameEffects/Collections/OwnerPlayer.hpp"
#include "GameEffects/Collections/OwnerUnit.hpp"
#include "GameEffects/Collections/PlayerCapturedCities.hpp"
#include "GameEffects/Collections/TeamCapitalCities.hpp"
#include "GameEffects/Collections/TeamCapturedCities.hpp"
#include "GameEffects/Collections/TeamCities.hpp"
#include "GameEffects/Collections/TeamDistricts.hpp"
#include "GameEffects/Collections/TeamUnits.hpp"
#include "GameEffects/Collections/Trade.hpp"
#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Requirements/Plot.hpp"
#include "Serialization/GameStream.hpp"
#include "Serialization/ObjectStream.hpp"
#include "Serialization/PlayerManagerStream.hpp"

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

// All reference members borrow the same live map and its game. Keep the pool
// across Reset, but release subscriptions with each effects instance.
struct EffectWorld {
    GameCore::Map::Instance* map;
    Modifiers::Events::Objects objects;
    Modifiers::Collections::Roster roster;
    UnitOperations::Improvements improvements;
    GameCore::City::CManager cities;
    std::optional<Modifiers::Collections::DiplomaticRoster> groups;
    std::optional<Modifiers::Collections::TradeRoster> routes;
    Modifiers::Events::ObjectStream stream;
    std::optional<Requirements::PlotConditions> conditions;

    EffectWorld(GameCore::Map::Instance&, Components::Game&);
    void Register(Modifiers::ModifierRegistry&);
};

EffectWorld::EffectWorld(GameCore::Map::Instance& map, Components::Game& owner)
    : map(&map), objects{map.build.game, map.build.yields, [&owner](GameCore::Player::ComponentID key) {
          auto* player = key.IsValid() ? owner.state->game.EditValidPlayer(int(key.GetOwner())) : nullptr;
          auto* districts = player ? player->EditDistricts() : nullptr;
          auto* work = districts && districts->sites ? districts->sites->EditDistrict(key) : nullptr;
          return work ? work->native : nullptr;
      }},
      improvements{map.build}, cities{map}, stream{objects} {
    roster.team_objects = &objects;
    stream.improvements = &improvements;
    stream.cities = &cities;
    stream.governors = [&owner, this](Id id) -> GameCore::Player::Governors* {
        auto* manager = owner.ActiveManager();
        if (!manager || !objects.FindPlayer(id)) return nullptr;
        return GameCore::Player::Governors::Edit(*manager, id);
    };
    auto* congress = GameCore::Congress::Manager::Edit(owner);
    if (!congress) return;
    stream.emergency_store = &congress->emergencies;
    auto* relations = GameCore::Game::DiplomaticRelations::Get(owner);
    auto* trade = GameCore::Trade::Manager::Edit(owner);
    if (relations && trade) {
        groups.emplace(roster, congress->emergencies, *relations);
        routes.emplace(*groups, *trade);
        Modifiers::Events::BindRouteObjects(objects, *routes, *trade);
        stream.routes = &*routes;
    }
}

void EffectWorld::Register(Modifiers::ModifierRegistry& registry) {
    // These collections already use team_objects for direct game traversal
    // and game signals. Collections that need projected views stay unbound.
    using namespace GameEffects::Collections;
    for (const auto* name : {AllCapitalCities::GetTypeName(), TeamCapitalCities::GetTypeName(),
                            TeamCities::GetTypeName(), TeamDistricts::GetTypeName(), TeamUnits::GetTypeName(),
                            OwnerPlayer::GetTypeName(), OwnerUnit::GetTypeName(), AllTeams::GetTypeName(),
                            MajorOpposingTeams::GetTypeName(), AllCapturedCities::GetTypeName(),
                            TeamCapturedCities::GetTypeName(), PlayerCapturedCities::GetTypeName()}) {
        auto factory = roster.Factory(GameCore::Utilities::MakeHash(name), name);
        registry.collections.push_back(std::make_shared<Modifiers::CollectionFactory>(std::move(factory).value()));
    }
}

void GameState::DestroyEffects() {
    game.game_effects = nullptr;
    effects.reset();
    if (!effect_world || !effect_world->conditions) return;
    effect_world->conditions.reset();
    // ClearObjects drops the pool's weak indices. A primary factory consults
    // the actor's strong cache first, including when the actor survives Reset.
    for (auto& player : game.players) player.SetModifierObject({});
    game.scratch_player.SetModifierObject({});
    auto& placement = effect_world->objects.world;
    for (auto& [id, owner] : placement.players)
        for (auto& city : owner.cities.Native()) city.SetModifierObject({});
    for (auto& [id, owner] : placement.grants.players)
        for (auto& unit : owner.units.Native()) unit.SetModifierObject({});
}

void GameState::ReleaseEffectWorld(const GameCore::Map::Instance* map) {
    if (!effect_world || effect_world->map != map) return;
    DestroyEffects();
    effect_objects = nullptr;
    effect_world.reset();
}

void GameState::CreateEffects() {
    if (effect_world && effect_world->map != game.map_instance)
        ReleaseEffectWorld(effect_world->map);
    if (auto* map = game.map_instance) {
        using GameCore::Context::Globals;
        if (&map->grid != &map->build.yields.map ||
            (Globals::GetGame() == game.components && Globals::GetMap() != map))
            throw std::invalid_argument("GameEffects requires the active game grid");
        if (&map->build.game.grants.game != &game || (game.grants && game.grants != &map->build.game.grants))
            throw std::invalid_argument("GameEffects map and player grants must belong to the game");
        if (!effect_world) effect_world = std::make_unique<EffectWorld>(*map, *game.components);
        if (effect_objects && effect_objects != &effect_world->objects)
            throw std::invalid_argument("GameEffects requires the active map's object pool");
        effect_objects = &effect_world->objects;
    }
    Modifiers::EffectBindings bindings;
    bindings.objects = effect_objects;
    if (effect_world) {
        effect_world->Register(bindings.modifiers);
        // Movement subscriptions must be rebuilt after every signal replacement.
        auto& conditions = effect_world->conditions.emplace(game.map_instance->GetTerrainBuilder(), Appeal::PlotQueries{});
        if (&conditions.GetSignals() != &game.GetSignals())
            throw std::logic_error("plot requirements must use the active signals");
        bindings.plot_conditions = &conditions;
    }
    if (!effect_objects && !effect_pool) effect_pool = std::make_unique<GameEffects::ObjectPool>();
    effects = std::make_unique<GameEffects::Instance>(
        effect_objects ? effect_objects->pool : *effect_pool, std::move(bindings));
    if (effect_world) {
        auto* units = effects->units();
        units->lifetime = GameCore::Unit::Manager::Edit(*game.components);
        units->yields = &effect_world->objects.plots.defs;
        units->health = health;
    }
    game.game_effects = &effects->GetModifierSystem();
}

const Modifiers::Events::ObjectStream* GameState::ObjectStream(const PlayerManagerStream* players) const {
    if (!effects || !effect_world || effect_world->map != game.map_instance) return nullptr;
    auto& stream = effect_world->stream;
    // Catalog replacement is legal during the lifetime of the game.
    const auto* context = dynamic_cast<const GameCore::Context::Instance*>(&game.components->GetParent());
    const auto* defs = context ? context->GetDefinitions() : nullptr;
    stream.alliances = defs ? &defs->GetAllianceDefinitions() : nullptr;
    stream.beliefs = defs ? &defs->GetBeliefDefinitions() : nullptr;
    stream.religions = defs ? &defs->GetReligionDefinitions() : nullptr;
    stream.emergencies = defs ? &defs->GetEmergencyAllianceDefinitions() : nullptr;
    stream.units.rows = players ? players->codec.units : std::span<const Hash>{};
    stream.districts = players ? players->codec.districts : CityOperations::ProductionHashes{};
    return &stream;
}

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
    live->build.game.BindPlotYields(live->build.yields);
    m_pkMap = std::move(live);
    game.map_instance = m_pkMap.get();
    return *m_pkMap;
}

// Linux XP2 RVA 0x2660a70
Game::~Game() {
    // An interrupted InitializeGame may never reach GameStream::Uninitialize.
    if (state) state->DestroyEffects();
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
