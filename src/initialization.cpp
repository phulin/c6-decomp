#include "c6/initialization.hpp"
#include "c6/pillage.hpp"
#include "c6/player_events.hpp"
#include "c6/game_instance.hpp"
#include "c6/map_generation.hpp"
#include "c6/map_instance.hpp"
#include "c6/city_commands.hpp"
#include "c6/production.hpp"
#include "c6/unit_commands.hpp"
#include "c6/messages.hpp"
#include "c6/unit_operations.hpp"
#include "c6/calendar.hpp"
#include "c6/capabilities.hpp"
#include "c6/victory.hpp"
#include "c6/discovery.hpp"
#include "c6/contact.hpp"
#include "c6/diplomacy_messages.hpp"
#include "c6/starting_grants.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace c6::initialization {
namespace {

template<class Row>
Id find_index(const std::vector<Row>& rows, Hash key) {
    if (key < rows.size()) return static_cast<Id>(key);
    const auto found = std::ranges::find(rows, key, &Row::type);
    return found == rows.end() ? -1 : static_cast<Id>(found - rows.begin());
}

Id find_index(const std::map<Hash, Id>& rows, Hash key) {
    if (key < rows.size()) return static_cast<Id>(key);
    const auto found = rows.find(key);
    return found == rows.end() ? -1 : found->second;
}

bool missing(Hash key) {
    return key == 0 || key == none;
}

} // namespace

// Linux XP2 RVA 0x28ec1a0
bool Slot::IsParticipant() const noexcept {
    return status == 1 || status == 3;
}

// Linux XP2 RVA 0x28ec1c0
bool Slot::IsPossibleParticipant() const noexcept {
    return status == 0 || status == 1 || status == 3 || status == 5;
}

// Linux XP2 RVA 0x28ec1e0
bool Slot::IsAvailable() const noexcept {
    return status == 0 || status == 5;
}

// Linux XP2 RVA 0x28ec220
bool Slot::IsObserver() const noexcept {
    return status == 4;
}

// Linux XP2 RVA 0x28ec200
bool Slot::IsInUse() const noexcept {
    return IsPossibleParticipant() || IsObserver();
}

// Linux XP2 RVA 0x28ec350
bool Slot::IsMinor() const noexcept {
    return level == religion::minor_level;
}

// Linux XP2 RVA 0x28ec230
bool Slot::IsHuman() const noexcept {
    return status == 3;
}

// Linux XP2 RVA 0x28eb9c0
bool Slot::IsMajor() const noexcept {
    return level == major;
}

// XP2 indexes the inline vector directly. The address for index 64
// coincides with the separately initialized configuration fallback.
// Linux XP2 RVA 0x29fbd20
Slot& Configuration::EditPlayerConfiguration(Hash index) {
    if (index == slots.size()) return fallback;
    return slots.at(index);
}

// Linux XP2 RVA 0x28e4e80
bool Configuration::IsWorldBuilderEditor() const noexcept {
    return world_builder;
}

// Linux XP2 RVA 0x28e5420
void Configuration::UpdatePlayerLists() {
    participants.clear();
    for (Id id = 0; id < static_cast<Id>(slots.size()); ++id) {
        if (slots[id].IsParticipant()) participants.push_back(id);
    }
}

// Linux XP2 RVA 0x28e4fa0
Id Configuration::GetFirstAvailablePlayer() const noexcept {
    for (Id id = 0; id < static_cast<Id>(slots.size()); ++id) {
        if (slots[id].IsAvailable()) return id;
    }
    return -1;
}

// Linux XP2 RVA 0x28e5010
Id Configuration::GetFirstNotInUsePlayer() const noexcept {
    for (Id id = 0; id < static_cast<Id>(slots.size()); ++id) {
        if (!slots[id].IsInUse()) return id;
    }
    return -1;
}

// Linux XP2 RVA 0x29f8530
Id Configuration::FindMatchingPlayer(const Slot& source) const {
    for (Id id : participants) {
        const Slot& slot = slots.at(id);
        if (slot.level == source.level && slot.civilization == source.civilization &&
            slot.leader == source.leader) return id;
    }
    return -1;
}

// Linux XP2 RVA 0x28e48b0
bool Configuration::IsNetworkMultiplayer() const noexcept {
    return game_mode == 0xe75806e8 || game_mode == 0x0138409a ||
           game_mode == 0x07cd5e0a || game_mode == 0x453f23e2;
}

// Linux XP2 RVA 0x28e4870
Hash Configuration::GetTurnPhaseType() const noexcept {
    return IsNetworkMultiplayer() ? network_phase_type : TurnPhase::local;
}

// Linux XP2 RVA 0x28e4cf0
bool Configuration::IsAnyMultiplayer() const noexcept {
    return game_mode != 0xe9685ee7;
}

// Linux XP2 RVA 0x28e4d70
bool Configuration::IsHotseat() const noexcept {
    return game_mode == 0x0c67cee3;
}

// Linux XP2 RVA 0x2b2c630
Id StartEra::GetDistrictProductionRate() const { return district_production_rate; }

// Linux XP2 RVA 0x2b2bf10
Id Initializer::GetDistrictProductionRate(const Configuration& config) {
    const Hash key = config.start_era;
    if (key >= config.eras.size() && !IsHash(key)) return 1;
    const Id index = find_index(config.eras, key);
    const Id row = find_index(config.start_eras, static_cast<Hash>(index));
    return row == -1 ? 1 : config.start_eras[row].GetDistrictProductionRate();
}

// Linux XP2 RVA 0x28e49c0
void Configuration::SetStartEra(Hash type) {
    const Id index = find_index(start_eras, type);
    if (index != -1) start_era = start_eras[index].type;
}

// Linux XP2 RVA 0x29f56d0
void Configuration::ValidateConfiguration() {
    if (start_era != none && find_index(start_eras, start_era) == -1) {
        SetStartEra(start_eras.empty() ? none : start_eras.front().type);
    }
}

// Linux XP2 RVA 0x29f55d0
Id Configuration::GetStartYear() const {
    if (start_year) return *start_year;
    if (start_era != none) {
        for (const auto& row : start_eras) {
            if (row.type == start_era) return row.year;
        }
    }
    return -4000;
}

// Linux XP2 RVA 0x29f5680
Id Configuration::GetStartTurn() const {
    const Id year = GetStartYear();
    if (turn_from_date) return turn_from_date(calendar, year, 0, speed, start_era);
    return c6::GetTurnFromDate(*this, year, 0);
}

// Linux XP2 RVA 0x2661420
Id Configuration::CalculateMaxTurn() const noexcept {
    if (turn_limit == none || turn_limit == 0x809925de) return 0;
    if (turn_limit == 0x026a0850) return max_turns > 0 ? max_turns : 500;
    std::uint32_t total = 0;
    if (!speed_turns.empty()) {
        for (const auto& turns : speed_turns) total += turns.value_or(0);
    } else if (const Id index = find_index(game_speeds, speed); index != -1) {
        for (const auto& row : game_speeds[index].increments) total += row.turns;
    }
    return static_cast<Id>(total) > 0 ? static_cast<Id>(total) : 500;
}

// Linux XP2 RVA 0x290caf0
void Initializer::InitializeSyncRandomSeed(Random* stream, Id seed) noexcept {
    if (stream) stream->Initialize(static_cast<Hash>(seed));
}

// Linux XP2 RVA 0x2cb53a0
Hash Initializer::GetRandomSeed() const noexcept {
    return gameplay.GetSeed();
}

// Linux XP2 RVA 0x2cb5400
void Initializer::SetRandomSeed(Hash seed) noexcept {
    EditGameplay(*this).Reseed(seed);
}

// Linux XP2 RVA 0x1fe5240
std::uint16_t Initializer::GetRandNum(std::uint16_t bound) noexcept {
    return EditGameplay(*this).Get(bound);
}

// Linux XP2 RVA 0x29fb730
void Initializer::SetCurrentGameTurn(Id turn) noexcept {
    processor.turn = turn;
}

// Linux XP2 RVA 0x1fe4810
Id Initializer::GetCurrentGameTurn() const noexcept {
    return processor.turn;
}

// Linux XP2 RVA 0x2661d50
Id Initializer::GetGameStartTurn() const {
    return config.GetStartTurn();
}

// Linux XP2 RVA 0x2661d60
Id Initializer::GetGameEndTurn() const {
    const Id start = GetGameStartTurn();
    if (config.turn_limit == none || config.turn_limit == 0x809925de) return 0;
    const Id offset = config.turn_limit == 0xdef9f0af ? 1 : start;
    return static_cast<Id>(static_cast<std::uint32_t>(max_turns) + offset);
}

// Linux XP2 RVA 0x2b5a7b0
void Initializer::InitializePlayerProcessor() {
    processor.human_first_activated = false;
    processor.active_count = 0;
    processor.processing_automation = -1;
    for (auto& player : processor.players) {
        player.needs_activation_event = true;
        player.first_activation = true;
        player.needs_activation = true;
        player.automation_processed = false;
        player.turn_complete = false;
        player.game_turn_complete = false;
        player.phase_updates = player.turn_updates = player.ai_updates = 0;
    }
}

// Linux XP2 RVA 0x2a54810
void Initializer::InitializePhaseProcessor() {
    processor.phase = -1;
    processor.phase_time_limit = 0;
    std::fill(processor.segments.disabled.begin(), processor.segments.disabled.end(), false);
    processor.last_valid_phase = -1;
    if (config.phase_definitions)
        processor.InitializeTurnPhaseData(*config.phase_definitions, config.GetTurnPhaseType());
    effects.Run(Step::turn_phase_data);
}

// Linux XP2 RVA 0x2824790
void Initializer::InitializeAutoplay() {
    processor.autoplay.turns = -1;
    autoplay_resume_as = -1;
    processor.autoplay.active = false;
    processor.autoplay.pending_change = false;
    processor.autoplay.pending_state = false;
    processor.autoplay.end_turn_signaled = false;
}

// Linux XP2 RVA 0x2a0b240
void Initializer::InitializeProcessor() {
    InitializePlayerProcessor();
    InitializePhaseProcessor();
    for (Id id = 0; id < 64; ++id) {
        processor.last_initial_ai[id] = -1;
        processor.turn_order[id] = id;
        processor.slot_status[id] = config.slots[id].status;
    }
    processor.advance_turn = false;
    processor.turn_complete = false;
    processor.last_ai_turn = -1;
    processor.new_game = true;
    InitializeAutoplay();
}

// Linux XP2 RVA 0x26614e0
void Initializer::InitializeBaseComponents() {
    for (Hash i = 0; i < (components ? components->GetComponentCount() : effects.ComponentCount()); ++i) {
        if (components) components->EditComponentByIndex(i)->Initialize();
        else effects.Run(Step::initialize_component, static_cast<Id>(i));
    }
}

// Linux XP2 RVA 0x2d77d80
void Initializer::InitializeComponents() {
    InitializeBaseComponents();
    effects.Run(Step::register_xp2_commands);
    if (city_commands) city_commands->RegisterXP2();
    if (city_operations) {
        CityBuildOperation::RegisterBase(*city_operations);
        CityBuildOperation::RegisterXP2(*city_operations);
    }
    if (operations) {
        if (operation_worlds) operations->RegisterXP2(*operation_worlds);
        else operations->RegisterXP2();
    }
    if (commands) commands->RegisterXP2Upgrade();
}

// Linux XP2 RVA 0x2661530
bool Initializer::IsInitialized() const noexcept { return initialized; }

// Linux XP2 RVA 0x2661150
bool Initializer::InitializeGame() {
    if (IsInitialized()) return true;
    initializing = true;
    game_state_locks = 0;
    EditGameplay(*this).Lock();
    auto* state = OwnedState(*this);
    // Standalone initializers have no preceding game constructor.
    if (!state) processor.auto_player_game = true;
    // A host exception can leave the subscription from an interrupted pass.
    if (state && state->map_initialized.signal) state->map_initialized.Unsubscribe();
    if (state || !signals) signals = make_signals();
    effects.Run(Step::create_signals);
    if (state) {
        state->effects = std::make_unique<modifiers::ModifierSystem>();
        game_effects = state->effects.get();
    } else effects.Run(Step::create_game_effects);
    effects.Run(Step::global_parameters);
    if (capability_manager) capability_manager->Initialize(config);
    else effects.Run(Step::capabilities);
    if (components) {
        components->rules.Initialize();
        auto* rules = dynamic_cast<diplomacy::DiplomacyRules*>(components->rules.GetRules(MakeHash("DIPLOMACY")));
        auto* relations = diplomacy::DiplomaticRelations::Edit(*components);
        if (relations && rules) relations->rules = rules;
        if (auto* world = diplomacy_setup && game_attached ? diplomacy_setup->turns.world : nullptr) {
            if (rules) world->congress.diplomacy_rules = rules;
            if (relations) world->relations = relations;
        }
    } else effects.Run(Step::rules);
    processor.turn = 1;
    max_turns = config.CalculateMaxTurn();
    InitializePlayerManager();
    if (state)
        state->map_initialized = GetSignals().map_initialized.Subscribe(
            [state](map::Instance* map) { state->OnMapInitialized(map); });
    else effects.Run(Step::subscribe_map_initialized);
    effects.Run(Step::formation_movement);
    effects.Run(Step::trade_movement);
    effects.Run(Step::uninitialize_global_ai);
    if (effects.AIActive()) effects.Run(Step::initialize_global_ai);
    if (map_instance) map_instance->Initialize();
    else effects.Run(Step::initialize_map_manager);
    InitializeProcessor();
    if (messages) messages->Initialize();
    else effects.Run(Step::messages);
    if (auto* setup = diplomacy_setup)
        setup->sessions.Initialize(setup->registry, setup->rows, game_attached ? &setup->turns : nullptr);
    else effects.Run(Step::diplomacy);
    effects.Run(Step::deals);
    effects.Run(Step::operations);
    effects.Run(Step::combat);
    if (victory) victory->Initialize();
    else effects.Run(Step::victory_manager);
    effects.Run(Step::game_summary);
    effects.Run(Step::subscribe_lua);
    InitializeComponents();
    EditGameplay(*this).Unlock();
    initialized = true;
    initializing = false;
    return true;
}

// Linux XP2 RVA 0x29f5750
void Initializer::InitializeGameInstance() {
    InitializeGame();
    config.ValidateConfiguration();
    SetCurrentGameTurn(config.GetStartTurn());
    auto* reset = boosts ? boosts : grants ? grants->boost_manager : nullptr;
    if (reset) {
        reset->Reset();
        if (grants) grants->boost_manager = reset;
    } else effects.Run(Step::reset_boosts);
    if (EditGameplay(*this).GetSeed() == 0) EditGameplay(*this).Reset(config.sync_seed);
    for (Hash i = 0; i < (components ? components->GetComponentCount() : effects.ComponentCount()); ++i) {
        if (graphs && i == graphs->culture_index)
            graphs->culture.InitializeNewGame(gameplay, game_attached);
        else if (graphs && i == graphs->techs_index)
            graphs->techs.InitializeNewGame(gameplay, game_attached);
        else if (components) components->EditComponentByIndex(i)->InitializeNewGame();
        else effects.Run(Step::game_component, static_cast<Id>(i));
    }
    effects.Run(Step::analysis);
    if (effects.AIActive()) effects.Run(Step::ai_analyzers);
}

// Linux XP2 RVA 0x2b51770
bool Initializer::InitializePlayerManager() {
    if (manager_initialized) return true;
    allocation.clear();
    player_to_index.fill(-1);
    player_to_id.fill(-1);
    if (auto* manager = components ? components->ActiveManager() : nullptr) manager->roster = {};
    PlayerCount() = 0;
    players = {};
    scratch_player = {};
    scratch_turn = {};
    for (auto& turn : processor.players) {
        turn.valid = turn.alive = turn.human = turn.major = turn.active = false;
    }
    processor.local_player = local_observer = -1;
    processor.hotseat = config.IsHotseat();
    processor.any_multiplayer = config.IsAnyMultiplayer();
    processor.alive_order.clear();
    manager_initialized = true;
    return true;
}

// Linux XP2 RVA 0x2b30080
void Initializer::InitializeAliveState(Id id, bool alive) {
    processor.players.at(id).alive = alive;
    config.slots.at(id).alive = alive;
    effects.Run(Step::alive_configuration, id);
}

// Linux XP2 RVA 0x2b519d0
Player* Initializer::AllocateInstance(Id id) {
    if (auto* instance = GetPlayer(id)) return instance;
    auto* instance = id == scratch_id ? &scratch_player : &players.at(id);
    instance->Construct(*this, id);
    const auto hole = std::ranges::find(allocation, -1);
    const Id index = static_cast<Id>(hole - allocation.begin());
    if (hole == allocation.end()) allocation.push_back(id);
    else *hole = id;
    turn_state(id).valid = true;
    player_to_index.at(id) = index;
    player_to_id.at(id) = id;
    if (id < scratch_id) ++PlayerCount();
    if (auto* manager = components ? components->ActiveManager() : nullptr) {
        auto& attached = manager->roster.at(id);
        if (!attached.GetComponentCount()) {
            for (const auto& row : manager->entries) attached.AddComponent(row.create());
        }
        if (!attached.GetAIComponentCount()) {
            for (const auto& row : manager->ai_entries) attached.AddAIComponent(row.create());
        }
    } else {
        effects.Run(Step::create_player_components, id);
    }
    return instance;
}

// Linux XP2 RVA 0x2b51180
Player* Initializer::ManagerInitializePlayer(const PlayerParameters& parameters) {
    const Id id = parameters.id;
    if (!IsPlayerManagerInitialized()) return nullptr;
    auto* player = AllocateInstance(id);
    if (player) {
        InitializePlayerInstance(parameters);
        InitializeLists();
        if (visibility) visibility->InitializePlayer(id);
        else effects.Run(Step::visibility_player, id);
        effects.Run(Step::player_report, id);
    }
    return player;
}

// Linux XP2 RVA 0x2b51830
bool Initializer::IsPlayerManagerInitialized() const noexcept {
    return manager_initialized;
}

// The manager uses the allocation map, including players who have died.
static bool allocated(const Initializer& game, Id id) {
    return static_cast<Hash>(id) <= Initializer::scratch_id && game.GetPlayer(id);
}

// Linux XP2 RVA 0x2b527c0
bool Initializer::IsBarbarian(Id id) const {
    return allocated(*this, id) && GetConfiguration(id).level == barbarian;
}

// Linux XP2 RVA 0x2b52800
bool Initializer::IsFreeCities(Id id) const {
    return allocated(*this, id) && GetPlayer(id)->IsFreeCities(config);
}

// Linux XP2 RVA 0x2b52840
bool Initializer::IsMajor(Id id) const {
    return allocated(*this, id) && GetConfiguration(id).IsMajor();
}

// Linux XP2 RVA 0x2b52880
bool Initializer::IsMinor(Id id) const {
    return allocated(*this, id) && GetConfiguration(id).IsMinor();
}

// Linux XP2 RVA 0x2b528c0
bool Initializer::IsHuman(Id id) const {
    return allocated(*this, id) && GetConfiguration(id).IsHuman();
}

// Linux XP2 RVA 0x2b51f30
std::vector<Id>& Initializer::EditTeamPlayers(Id team) {
    return lists.teams[team];
}

// Linux XP2 RVA 0x2b52940
const std::vector<Id>* Initializer::GetTeamPlayers(Id team) const {
    const auto& teams = GetTeamPlayersMap();
    const auto it = teams.find(team);
    return it == teams.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x2b529b0
Id Initializer::GetListTeamID(const std::vector<Id>* members) const {
    return !members || members->empty() ? -1 : GetTeam(members->front());
}

// Linux XP2 RVA 0x2b51570
void Initializer::ClearLists() {
    lists = {};
    processor.alive_order.clear();
}

// Linux XP2 RVA 0x2b51c10
void Initializer::InitializeLists() {
    ClearLists();
    for (std::size_t i = 0; i < allocation.size() && i < 64; ++i) {
        const Id id = allocation[i];
        if (id == -1) continue;
        const auto& slot = GetConfiguration(id);
        if (turn_state(id).IsAlive()) {
            lists.alive.push_back(id);
            if (slot.IsMajor()) lists.majors.push_back(id);
            else if (slot.level == barbarian) lists.barbarians.push_back(id);
            else if (slot.level == free_cities) lists.free.push_back(id);
            else lists.minors.push_back(id);
        }
        if (!(id == scratch_id ? scratch_player : players[id]).WasEverAlive()) continue;
        lists.ever_alive.push_back(id);
        if (slot.IsMajor()) {
            lists.ever_majors.push_back(id);
            if (const Id team = GetTeam(id); team != -1) EditTeamPlayers(team).push_back(id);
        } else if (slot.level != barbarian && slot.level != free_cities) {
            lists.ever_minors.push_back(id);
        }
    }
    processor.alive_order = GetAliveIDs();
}

// Linux XP2 RVA 0x2b52d60
void Initializer::SetLocalPlayer(Id id) {
    processor.local_player = id;
    local_observer = id == -1 ? 1000 : id;
}

// Linux XP2 RVA 0x2661930
void Initializer::InitializeLocalPlayer() {
    if (config.world_builder) {
        SetLocalPlayer(-1);
        local_observer = 1000;
    } else if (!config.IsHotseat()) {
        const Id id = effects.EngineLocalPlayer();
        SetLocalPlayer(allocated(*this, id) ? id : -1);
    } else {
        Id local = 1000;
        for (Id id : GetAlive()) {
            if (IsHuman(id) && turn_state(id).IsTurnActive()) {
                local = id;
                break;
            }
        }
        if (local == 1000) {
            for (Id id : GetAlive()) {
                if (IsHuman(id)) {
                    local = id;
                    break;
                }
            }
        }
        SetLocalPlayer(local);
    }
}

// Linux XP2 RVA 0x2aee770
void Initializer::SetEra(Id id, Hash era) {
    auto& player = players.at(id);
    const Id next = find_index(config.eras, era);
    if (next == player.era) return;
    const Id previous = std::exchange(player.era, next);
    if (auto* events = player.EditEvents()) events->era_changed.Emit(id, next);
    effects.Run(Step::player_era_signal, id, next);
    if (game_attached) {
        GetSignals().player_era_changed.Emit(id, previous, next);
        effects.Run(Step::game_era_signal, id, previous);
    }
    for (Id city : player.city_order) effects.Run(Step::city_era_report, id, city);
    effects.Run(Step::player_era_report, id, next);
}

// Linux XP2 RVA 0x2aee920
void Initializer::SetStartingEra(Id id, Hash era) {
    const Id index = era > 0x7ff ? find_index(config.eras, era) : static_cast<Id>(era);
    SetEra(id, static_cast<Hash>(index));
}

// Linux XP2 RVA 0x29f6f20
void Initializer::InitializePlayer(Id id) {
    const auto& slot = config.slots.at(id);
    if (!slot.IsParticipant() || missing(slot.civilization)) return;
    if (missing(slot.leader) && slot.IsMajor()) return;
    Id difficulty = find_index(config.difficulties, slot.handicap);
    if (difficulty == -1) difficulty = find_index(config.difficulties, config.handicap);
    ManagerInitializePlayer(id, difficulty);
    if (!players[id].initialized) return;
    players[id].InitializeListeners(effects);
    SetStartingEra(id, missing(slot.era) ? config.start_era : slot.era);
    effects.Run(Step::player_ai, id);
    players[id].InitializeCivilization();
    if (config.world_builder) return;
    if (slot.level == barbarian) effects.Run(Step::barbarian_player, id);
    else if (slot.level == free_cities) effects.Run(Step::free_cities_player, id);
}

// Linux XP2 RVA 0x29f6bb0
void Initializer::InitializePlayers() {
    for (Id id = 0; id < 64; ++id) {
        if (config.slots[id].IsParticipant()) InitializePlayer(id);
    }
    effects.Run(Step::wait_ai_jobs);
    for (Id id = 0; id < 64; ++id) {
        if (config.slots[id].IsParticipant() && processor.players[id].valid) {
            effects.Run(Step::player_signal, id);
        }
    }
    InitializeLists();
    InitializeLocalPlayer();
}

// Linux XP2 RVA 0x29f5830
void Initializer::InitializeAISystems() {
    effects.Run(Step::global_ai_systems);
    for (Id id : lists.alive) effects.Run(Step::ai_post_load, id);
    for (Id id : lists.barbarians) {
        for (Id other : lists.ever_alive) {
            const auto level = config.slots[other].level;
            if (level != barbarian && level != free_cities) effects.Run(Step::war, id, other);
        }
    }
    for (Id id : lists.free) {
        for (Id other : lists.ever_majors) {
            if (config.slots[other].level != free_cities) effects.Run(Step::war, id, other);
        }
    }
}

// Linux XP2 RVA 0x29f6d10
void Initializer::InitializePlayerHistoricalAgendas() {
    for (Id id : lists.majors) {
        const Id agenda = effects.HistoricalAgenda(id);
        if (agenda != -1) effects.Run(Step::historical_agenda, id, agenda);
    }
}

// Linux XP2 RVA 0x29f70f0
void Initializer::InitializePlayerRandomAgendasForEra(Id era) {
    for (const auto& row : config.random_agendas) {
        if (row.era == era) effects.SelectRandomAgendas(row, -1);
    }
}

// Linux XP2 RVA 0x29f6d70
void Initializer::InitializePlayerRandomAgendas() {
    const Id start = find_index(config.eras, config.start_era);
    if (start < 0) throw std::invalid_argument("missing start era for random agendas");
    const Id chronology = config.eras[start].chronology;
    for (std::size_t i = 0; i < config.eras.size(); ++i) {
        if (config.eras[i].chronology <= chronology) {
            InitializePlayerRandomAgendasForEra(static_cast<Id>(i));
        }
    }
}

// Linux XP2 RVA 0x2d13500
bool StartPosInfo::operator==(const StartPosInfo& other) const noexcept {
    return type == other.type && index == other.index;
}

// Linux XP2 RVA 0x29fb750
const std::map<Id, StartPosInfo>& StartPositions::GetStartPositions() const {
    return game.starts.positions;
}

// Linux XP2 RVA 0x29fbe20
StartPosInfo StartPositions::Info(StartType type) {
    return {type, -1};
}

// Linux XP2 RVA 0x29fb850
StartPosInfo StartPositions::RandomMajor() {
    return Info(StartType::random_major);
}

// Linux XP2 RVA 0x29fb870
StartPosInfo StartPositions::RandomMinor() {
    return Info(StartType::random_minor);
}

// Linux XP2 RVA 0x2b35b50
StartPosInfo StartPositions::PlayerInfo(Id player) {
    return {StartType::player, player};
}

static Id start_index(const std::map<Hash, Id>& types, Hash key) {
    if (key >= types.size() && key <= 0x7ff) return -1;
    return find_index(types, key);
}

// Linux XP2 RVA 0x2d0f800
StartPosInfo StartPositions::Info(Leader leader) const {
    return {StartType::leader, start_index(game.config.leaders, leader.type)};
}

// Linux XP2 RVA 0x2d0f820
StartPosInfo StartPositions::Info(Civilization civ) const {
    return {StartType::civilization, start_index(game.config.civilizations, civ.type)};
}

// Linux XP2 RVA 0x29fb770
Id StartPositions::GetStartPositionCount(Leader leader) const {
    return game.starts.GetStartPositionCount(Info(leader));
}

// Linux XP2 RVA 0x29fb7a0
Id StartPositions::GetStartPositionByIndex(Id index, Leader leader) const {
    return game.starts.GetStartPositionByIndex(index, Info(leader));
}

// Linux XP2 RVA 0x29fb7e0
Id StartPositions::GetStartPositionCount(Civilization civ) const {
    return game.starts.GetStartPositionCount(Info(civ));
}

// Linux XP2 RVA 0x29fb810
Id StartPositions::GetStartPositionByIndex(Id index, Civilization civ) const {
    return game.starts.GetStartPositionByIndex(index, Info(civ));
}

// Linux XP2 RVA 0x2b32f20
void StartPositions::SetStartPosition(Id plot, Id player) {
    game.SetStartPosition(plot, PlayerInfo(player));
}

// Linux XP2 RVA 0x2d670f0
void StartPositions::SetStartPosition(Id plot, Leader leader) {
    game.SetStartPosition(plot, Info(leader));
}

// Linux XP2 RVA 0x2d67130
void StartPositions::SetStartPosition(Id plot, Civilization civ) {
    game.SetStartPosition(plot, Info(civ));
}

// Linux XP2 RVA 0x2d0f390
Id StartPositioner::GetStartPosition(StartPosInfo info) const {
    for (const auto& [plot, value] : positions) {
        if (value == info) return plot;
    }
    return -1;
}

// Linux XP2 RVA 0x2d0f610
Id StartPositioner::GetStartPositionCount(StartPosInfo info) const {
    Id count = 0;
    for (const auto& entry : positions) {
        if (entry.second == info) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2d0f6a0
Id StartPositioner::GetStartPositionByIndex(Id index, StartPosInfo info) const {
    for (const auto& [plot, value] : positions) {
        if (value != info) continue;
        if (index <= 0) return plot;
        --index;
    }
    return -1;
}

// Linux XP2 RVA 0x2d0f4e0
void Initializer::SetPlotStartPositionState(Id plot, bool starting) {
    if (!map || !map->GetPlot(plot)) return;
    if (starting) starts.starting_plots.insert(plot);
    else starts.starting_plots.erase(plot);
    effects.Run(Step::plot_start_state, plot, starting);
}

// Linux XP2 RVA 0x2d0f1d0
void Initializer::SetPlayerStartPositionConfig(Id id, Id plot) {
    if (id < 0 || id > scratch_id) return;
    const auto position = map && map->IsPlot(plot) ? map->GetPlotXY(plot) : invalid;
    config.EditPlayerConfiguration(id).position = position;
    if (GetPlayer(id)) SetLocation(id, position);
    effects.Run(Step::position_configuration, id);
}

// Linux XP2 RVA 0x2d132f0
void Initializer::ClearPlayerStartPositionConfig(Id id) {
    SetPlayerStartPositionConfig(id, -1);
}

// Linux XP2 RVA 0x2d0f430
void Initializer::ClearStartPosition(Id plot) {
    const auto found = starts.positions.find(plot);
    if (found == starts.positions.end()) return;
    const StartPosInfo previous = found->second;
    starts.positions.erase(found);
    SetPlotStartPositionState(plot, false);
    if (previous.type == StartType::player) ClearPlayerStartPositionConfig(previous.index);
}

// Linux XP2 RVA 0x2d0f2e0
void Initializer::SetStartPosition(Id plot, StartPosInfo info) {
    if (info.type == StartType::empty) {
        ClearStartPosition(plot);
        return;
    }
    if (info.type != StartType::random_major && info.type != StartType::random_minor) {
        const Id previous = starts.GetStartPosition(info);
        if (previous == plot) return;
        if (previous != -1) ClearStartPosition(previous);
    }
    auto& entry = starts.positions[plot];
    if (entry.type == StartType::player) ClearPlayerStartPositionConfig(entry.index);
    entry = info;
    SetPlotStartPositionState(plot, true);
    if (info.type == StartType::player) SetPlayerStartPositionConfig(info.index, plot);
}

// Linux XP2 RVA 0x2b2c810
void Initializer::SetLocation(Id id, PlotCoord location) {
    auto& player = id == scratch_id ? scratch_player : players.at(id);
    const auto configured = config.GetPlayerConfiguration(id).position;
    if (configured != location) {
        if (!map) throw std::logic_error("setting a start position requires a map");
        if (location.IsValid()) {
            StartPositions{*this}.SetStartPosition(map->GetPlotIndex(location), id);
        } else if (configured.IsValid()) {
            ClearStartPosition(map->GetPlotIndex(configured));
        }
    }
    player.EditStartingValues().location = location;
}

// Linux XP2 RVA 0x29f62d0
void Initializer::PlaceOnSameTeam(Id first, Id second) {
    if (visibility && visibility->discovery && visibility->discovery->contacts) {
        auto& contacts = *visibility->discovery->contacts;
        auto& relations = contacts.relations;
        relations.SetPermanentAlliance(first, second, GetCurrentGameTurn());
        relations.SetPermanentAlliance(second, first, GetCurrentGameTurn());
        relations.player(first).RecheckVisibilityOn(second, contacts);
        relations.player(second).RecheckVisibilityOn(first, contacts);
        return;
    }
    effects.Run(Step::permanent_alliance, first, second);
    effects.Run(Step::permanent_alliance, second, first);
    effects.Run(Step::recheck_visibility, first, second);
    effects.Run(Step::recheck_visibility, second, first);
}

// Linux XP2 RVA 0x29f60c0
void Initializer::InitializeTeams() {
    std::vector<std::pair<Id, Id>> pairs;
    for (Id first : lists.alive) {
        const Id team = GetTeam(first);
        if (team == -1) continue;
        for (Id second : lists.alive) {
            if (first < second && GetTeam(second) == team) {
                pairs.emplace_back(first, second);
            }
        }
    }
    for (const auto& [first, second] : pairs) PlaceOnSameTeam(first, second);
}

// Linux XP2 RVA 0x29f5aa0
bool Initializer::InitializePlayersFromStartPositions(bool allow_assignment) {
    if (config.world_builder) return true;
    if (!map) throw std::logic_error("starting positions require a generated map");
    const auto settler_type = static_cast<Id>(MakeHash("UNIT_SETTLER"));
    const StartPositions positions{*this};
    const bool initially_empty = positions.GetStartPositions().empty();
    bool missing_plot = false;
    const auto choose = [&](const auto& source, auto info) {
        const Id count = source.GetStartPositionCount(info);
        if (!count) return Id{-1};
        const Id index = count == 1 ? 0 : GetRandNum(static_cast<std::uint16_t>(count));
        return source.GetStartPositionByIndex(index, info);
    };
    for (Id id : lists.alive) {
        const auto& slot = config.slots[id];
        const auto& player = players[id];
        if (slot.level == barbarian || player.location.IsValid()) continue;
        if (player.capital) {
            SetLocation(id, *player.capital);
        } else if (grants && !grants->State(id).units.empty()) {
            const auto& state = grants->State(id);
            // XP2 passes a raw hash to a predicate comparing numeric type IDs.
            const auto* match = state.Find(settler_type);
            if (!match) match = &state.units.begin()->second;
            SetLocation(id, match->operations.location);
        } else if (player.settler || player.first_unit) {
            SetLocation(id, player.settler ? *player.settler : *player.first_unit);
        } else if (slot.position.IsValid() && map->GetPlot(slot.position)) {
            SetLocation(id, slot.position);
        } else {
            Id plot = choose(positions, StartPositions::Leader{slot.leader});
            if (plot == -1) {
                plot = choose(positions, StartPositions::Civilization{slot.civilization});
            }
            if (plot == -1) {
                if (slot.level == free_cities) continue;
                plot = choose(starts, slot.IsMajor() ? positions.RandomMajor() : positions.RandomMinor());
            }
            if (map->IsPlot(plot)) SetLocation(id, map->GetPlotXY(plot));
            else missing_plot = true;
        }
    }
    bool success = true;
    if (missing_plot && allow_assignment && initially_empty) {
        if (map_scripts) {
            Generator generator(*this, "SetDefaultAssignedStartingPlots.lua");
            success = generator.AssignStartingPositions();
        } else {
            effects.Run(Step::create_generator);
            success = effects.AssignStartingPositions();
            effects.Run(Step::destroy_generator);
        }
    }
    for (Id id : lists.alive) {
        const Hash level = config.slots[id].level;
        if (level != barbarian && level != free_cities && !players[id].location.IsValid()) {
            success = false;
        }
    }
    if (!success) return false;
    for (Id id : lists.alive) {
        const Hash level = config.slots[id].level;
        if (level != barbarian && level != free_cities) {
            if (grants) grants->InitializeStartingState(id);
            else effects.Run(Step::starting_state, id);
        } else {
            const Id era = players[id].era;
            if (era != -1 && config.eras.at(era).chronology >= 2) {
                if (grants) {
                    grants->SetAllTechsByPreviousEra(id, era);
                    grants->SetAllCivicsByPreviousEra(id, era);
                } else {
                    effects.Run(Step::previous_techs, id, era);
                    effects.Run(Step::previous_civics, id, era);
                }
            }
        }
    }
    effects.Run(Step::ai_start_positions);
    InitializeTeams();
    return true;
}

// Linux XP2 RVA 0x29f5a20
void Initializer::InitializeVictoryConditions() {
    if (victory) victory->InitializeGlobalDefeats();
    else effects.Run(Step::global_defeats);
    for (Id id : lists.alive) {
        if (victory) victory->InitializeRosterPlayer(id);
        else effects.Run(Step::player_victory, id);
    }
}

// Linux XP2 RVA 0x29fb890
MapParameters::MapParameters(Id width, Id height, Id top, Id bottom, bool wrap_x, bool wrap_y, Hash size)
    : width(width), height(height), top_latitude(top), bottom_latitude(bottom),
      wrap_x(wrap_x), wrap_y(wrap_y), size(size) {}

// Linux XP2 RVA 0x29fb8c0
bool Initializer::DisableVisibilityUpdateMessages(bool disabled) noexcept {
    return std::exchange(visibility_disabled, disabled);
}

// Linux XP2 RVA 0x29f6df0
bool Initializer::IsGenerating() const noexcept {
    return generating;
}

static Script classify_path(std::string_view path) {
    const auto dot = path.rfind('.');
    if (dot == std::string_view::npos) return Script::other;
    std::string extension(path.substr(dot));
    for (char& c : extension) {
        if (c >= 'A' && c <= 'Z') c += 'a' - 'A';
    }
    if (extension == ".lua") return Script::lua;
    if (extension == ".civ6map") return Script::world_builder_map;
    return Script::other;
}

// Linux XP2 RVA 0x29f5390
bool Initializer::ResolveScriptPath(std::string& path) const {
    if (!map_files || !map_files->script) return false;
    path = *map_files->script;
    if (map_files->resolve) {
        if (auto resolved = map_files->resolve(path)) path = *resolved;
    }
    return true;
}

// Linux XP2 RVA 0x29f5480
bool Initializer::OpenWorldBuilderMap() {
    if (!map_files) return false;
    if (map_files->database_open && map_files->database_open()) return true;
    std::string path;
    return ResolveScriptPath(path) && classify_path(path) == Script::world_builder_map &&
           map_files->open && map_files->open(path);
}

// Linux XP2 RVA 0x29f55c0
void Initializer::CloseWorldBuilderMap() {
    effects.Run(Step::close_world_builder_map);
}

// Linux XP2 RVA 0x29f8300
bool Initializer::ResolveScriptedValues() {
    if (!OpenWorldBuilderMap() || !map_files->database_open || !map_files->database_open()) return true;
    Configuration source;
    map_files->read_players(source);
    auto remaining = static_cast<std::uint32_t>(config.city_state_count);
    for (Id id : source.participants) {
        if (!remaining) continue;
        const Slot& slot = source.slots.at(id);
        if (!slot.IsMinor()) continue;
        Id destination = config.FindMatchingPlayer(slot);
        --remaining;
        if (destination == -1) destination = config.GetFirstAvailablePlayer();
        if (destination == -1) destination = config.GetFirstNotInUsePlayer();
        if (destination != -1) map_files->copy_values(config.slots.at(destination), slot);
    }
    config.UpdatePlayerLists();
    return true;
}

// Linux XP2 RVA 0x29f8640
bool Initializer::ResolveRandomLeaders(const RandomResolution& resolution) {
    const auto pool = resolution.all_leaders();
    bool success = true;
    for (Id id : config.participants) {
        success &= resolution.resolve_leader(id, config, pool);
    }
    return success;
}

// Linux XP2 RVA 0x29f8600
bool Initializer::ResolveRandomValues(const RandomResolution& resolution) {
    if (config.world_builder) return true;
    const bool leaders = ResolveRandomLeaders(resolution);
    const bool states = resolution.city_states(config);
    return leaders && states;
}

// Linux XP2 RVA 0x29f6380
bool Initializer::InitializeNewGame() {
    generating = true;
    if (config.world_builder) config.map_world_builder = true;
    InitializeGameInstance();
    InitializePlayers();
    if (!config.world_builder) {
        InitializeAISystems();
        InitializePlayerHistoricalAgendas();
        InitializePlayerRandomAgendas();
    }
    parameters.emplace(0, 0, 90, -90, true, false, none);
    const bool previous = DisableVisibilityUpdateMessages(true);
    bool success = false;
    std::string path;
    const Script script = map_files
        ? (ResolveScriptPath(path) ? classify_path(path) : Script::missing)
        : effects.ResolveScriptPath();
    if (script == Script::lua) {
        std::optional<Generator> generator;
        if (map_scripts) generator.emplace(*this, path);
        else effects.Run(Step::create_generator);
        if (config.world_builder) parameters->wrap_x = config.map_wrap;
        if (generator) generator->GetMapInitData(*parameters, config.map_size);
        else effects.Run(Step::map_init_data);
        Generator::GetRandom(*this).Reset(config.map_seed);
        if (map_instance) {
            map_instance->Initialize(*parameters);
        } else {
            effects.Run(Step::initialize_map);
            if (grants && map) {
                // Map::Instance::Initialize(parameters) sets up the surface before generation.
                grants->occupants.Initialize(map->GetGridWidth(), map->GetGridHeight());
                grants->occupants.AddLayer(0, *map);
            }
            if (visibility) {
                if (!map) throw std::logic_error("visibility requires a map before generation");
                visibility->Initialize(map->GetGridWidth(), map->GetGridHeight(), map->IsWrapX(), map->IsWrapY());
            }
        }
        DisableVisibilityUpdateMessages(true);
        const bool generated = generator ? generator->GenerateRandomMap() : effects.GenerateRandomMap();
        if (!generated) {
            effects.ReportError(Error::generate_map, 0x5c1317d7);
        } else {
            effects.Run(Step::map_generated, 0x1386bf43);
            success = InitializePlayersFromStartPositions(false);
            if (!success) effects.ReportError(Error::initialize_players, 0x5c1317d7);
        }
        if (!generator) effects.Run(Step::destroy_generator);
    } else if (script == Script::world_builder_map) {
        if (!OpenWorldBuilderMap()) {
            if (map_files && map_files->report_open_error) {
                map_files->report_open_error(path, 0xc6e8b941, 0x45f5245b);
            }
        } else {
            effects.Run(Step::resolve_player_remapping);
            effects.Run(Step::read_required_configuration);
            effects.Run(Step::read_game_state);
            effects.Run(Step::map_generated, 0x19a71e52);
            DisableVisibilityUpdateMessages(true);
            success = InitializePlayersFromStartPositions(true);
            if (success) {
                path.replace(path.rfind('.'), std::string::npos, ".lua");
                map_files->load_state(path);
            } else {
                effects.ReportError(Error::initialize_players, 0x5c1317d7);
            }
        }
    }
    if (success) {
        effects.Run(Step::load_gameplay_scripts);
        if (!config.world_builder) InitializeVictoryConditions();
        if (!config.world_builder) {
            effects.Run(Step::new_game_lua);
            effects.Run(Step::new_game_signal);
        }
    }
    CloseWorldBuilderMap();
    DisableVisibilityUpdateMessages(previous);
    generating = false;
    return success;
}

} // namespace c6::initialization
