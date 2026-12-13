#include "c6/initialization.hpp"
#include "c6/game_components.hpp"
#include "c6/discovery.hpp"
#include "c6/city_transfer.hpp"
#include "c6/congress.hpp"
#include "c6/eras.hpp"
#include "c6/stats.hpp"
#include "c6/upkeep.hpp"
#include "c6/player_yields.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace c6 {

// Linux XP2 RVA 0x2003cb0
bool PlayerTurn::IsAlive() const noexcept {
    return alive;
}

// The influence-map component belongs to the external AI provider.
// Linux XP2 RVA 0x2b31a80
void PlayerTurnManager::UpdateInfluenceMap() {
    effects.Run(ActivationStep::update_influence_map);
}

} // namespace c6

namespace c6::plot_yield {

// The simulator uses the dense yield collection with unique type hashes.
// XP2 also keeps a separate hash-sorted index.
// Linux XP2 RVA 0x1ff7290
const Yield* FindYield(const Definitions& defs, Hash key) {
    if (key < defs.yields.size()) return &defs.yields[key];
    const auto it = std::ranges::find(defs.yields, key, &Yield::hash);
    return it == defs.yields.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x2b35520
Index FindYieldIndex(const Definitions& defs, Hash key) {
    const auto* row = FindYield(defs, key);
    return row ? static_cast<Index>(row - defs.yields.data()) : -1;
}

} // namespace c6::plot_yield

namespace c6::initialization {

// Linux XP2 RVA 0x1fcc140
Id Player::GetID() const noexcept { return id; }

// Linux XP2 RVA 0x2b315a0
Hash Player::GetLevel(const Configuration& config) const noexcept {
    return config.GetPlayerConfiguration(GetID()).level;
}

// Linux XP2 RVA 0x2b315b0
bool Player::IsFreeCities(const Configuration& config) const noexcept {
    return GetLevel(config) == free_cities;
}

// Linux XP2 RVA 0x2b31610
Id Player::GetMinorCivBonus(const Configuration& config, const MinorCivBonuses& definitions) const {
    const auto key = config.GetPlayerConfiguration(GetID()).leader;
    if (key == none) return -1;
    const auto leader = key < config.leaders.size()
        ? std::ranges::find(config.leaders, static_cast<Id>(key), &std::pair<const Hash, Id>::second)
        : config.leaders.find(key);
    if (leader == config.leaders.end()) return -1;
    const auto xp2 = definitions.leader_bonus.find(leader->first);
    if (xp2 == definitions.leader_bonus.end()) return -1;
    const auto bonus = definitions.indices.find(xp2->second);
    return bonus == definitions.indices.end() ? -1 : bonus->second;
}

// Linux XP2 RVA 0x2be2330
bool Player::HasCombatAdjacency() const noexcept { return military_combat_adjacency; }

// Linux XP2 RVA 0x2b31d70
bool Player::HasFoundAnyNewContinent() const noexcept {
    return std::ranges::count(found_continents, true) > 1;
}

// Linux XP2 RVA 0x21de240
const std::vector<Id>& Player::GetAgendas() const noexcept { return agendas; }

// Linux XP2 RVA 0x2b31a00
Id Player::GetVisibilityForAgenda(Id agenda) const {
    for (std::size_t i = 0; i < agendas.size(); ++i)
        if (agendas[i] == agenda) return agenda_visibility.at(i);
    return -1;
}

// Linux XP2 RVA 0x2b31ef0
const visibility::Instance& Player::GetVisibility(const visibility::Manager& manager) const {
    return manager.GetVisibility(GetID());
}

// Linux XP2 RVA 0x2b31f00
visibility::Instance& Player::EditVisibility(visibility::Manager& manager) {
    return manager.EditVisibility(GetID());
}

// Linux XP2 RVA 0x2421a10
const plot_yield::PropertyMap& Player::GetDynamicProperties() const { return properties; }

// Linux XP2 RVA 0x2421870
plot_yield::PropertyMap& Player::EditDynamicProperties() { return properties; }

// Linux XP2 RVA 0x2b32de0
std::shared_ptr<modifiers::ModifierObject> Player::GetModifierObject() const {
    return modifier;
}

// Linux XP2 RVA 0x2b2f450
void Player::SetModifierObject(std::shared_ptr<modifiers::ModifierObject> object) const {
    modifier = std::move(object);
}

namespace {
// These adapters only borrow existing storage. A roster can be installed
// before upkeep is attached, and the host may rebind upkeep between turns.
PlayerUpkeep* upkeep(city_transfer::Roster* roster) {
    return roster ? roster->manager.upkeep : nullptr;
}

found_city::Player* city_manager(city_transfer::Roster* roster) {
    if (!roster) return nullptr;
    auto& cities = roster->player.world.cities.players;
    const auto it = cities.find(roster->player.owner);
    return it == cities.end() ? nullptr : &it->second;
}

trade::Player* trade_manager(PlayerUpkeep* active) {
    if (!active || !active->trade) return nullptr;
    auto& players = active->trade->manager.players;
    const auto it = players.find(active->trade->player);
    return it == players.end() ? nullptr : &it->second;
}
} // namespace

// Linux XP2 RVA 0x1fccc20
const found_city::Player* Player::GetCities() const { return city_manager(roster); }

// Linux XP2 RVA 0x20a8cb0
found_city::Player* Player::EditCities() { return city_manager(roster); }

// Linux XP2 RVA 0x1fccc70
const GrantPlayer* Player::GetUnits() const { return roster ? &roster->grants : nullptr; }

// Linux XP2 RVA 0x1fe4d90
GrantPlayer* Player::EditUnits() { return roster ? &roster->grants : nullptr; }

// Linux XP2 RVA 0x27ffd10
const Player::Formations* Player::GetFormations() const {
    return roster ? &roster->manager.player.formations : nullptr;
}

// Linux XP2 RVA 0x26b0d20
Player::Formations* Player::EditFormations() {
    return roster ? &roster->manager.player.formations : nullptr;
}

// Linux XP2 RVA 0x1fcccd0
const PlayerDistrictProduction* Player::GetDistricts() const { return districts; }

// Linux XP2 RVA 0x24243d0
PlayerDistrictProduction* Player::EditDistricts() { return districts; }

// Linux XP2 RVA 0x20e0980
const ImprovementCapture* Player::GetImprovements() const {
    return roster ? roster->manager.improvements : nullptr;
}

// Linux XP2 RVA 0x2b34bd0
ImprovementCapture* Player::EditImprovements() {
    return roster ? roster->manager.improvements : nullptr;
}

// Linux XP2 RVA 0x299e450
PlayerTurnManager* Player::EditTurnManager() { return roster ? &roster->manager : nullptr; }

// Linux XP2 RVA 0x2036930
const eras::PlayerEras* Player::GetEras() const { return roster ? roster->manager.player_eras : nullptr; }

// Linux XP2 RVA 0x263d8e0
eras::PlayerEras* Player::EditEras() { return roster ? roster->manager.player_eras : nullptr; }

// Linux XP2 RVA 0x2b31770
Id Player::GetEra() const {
    // PlayerEras references this same field when the turn manager is installed.
    const auto* component = GetEras();
    return component ? component->GetEra() : era;
}

// Linux XP2 RVA 0x1fcd0f0
const trade::Player* Player::GetTrade() const { return trade_manager(upkeep(roster)); }

// Linux XP2 RVA 0x24204c0
trade::Player* Player::EditTrade() { return trade_manager(upkeep(roster)); }

// Linux XP2 RVA 0x1fcd110
const research::PlayerTechs* Player::GetTechs() const {
    if (auto* active = upkeep(roster)) return &active->techs;
    return roster ? &roster->grants.techs : nullptr;
}

// Linux XP2 RVA 0x2189e70
research::PlayerTechs* Player::EditTechs() {
    if (auto* active = upkeep(roster)) return &active->techs;
    return roster ? &roster->grants.techs : nullptr;
}

// Linux XP2 RVA 0x1fcd190
const PlayerResources* Player::GetResources() const {
    auto* active = upkeep(roster);
    return active ? &active->resources : nullptr;
}

// Linux XP2 RVA 0x2421650
PlayerResources* Player::EditResources() {
    auto* active = upkeep(roster);
    return active ? &active->resources : nullptr;
}

// Linux XP2 RVA 0x1fe27b0
const stats::Stats* Player::GetStats() const {
    if (auto* active = upkeep(roster); active && active->stats) return active->stats;
    return roster ? roster->grants.statistics : nullptr;
}

// Linux XP2 RVA 0x2423e20
stats::Stats* Player::EditStats() {
    if (auto* active = upkeep(roster); active && active->stats) return active->stats;
    return roster ? roster->grants.statistics : nullptr;
}

// Linux XP2 RVA 0x1fe28b0
const civics::PlayerCulture* Player::GetCulture() const {
    if (auto* active = upkeep(roster)) return &active->culture;
    return roster ? &roster->grants.culture : nullptr;
}

// Linux XP2 RVA 0x2037910
civics::PlayerCulture* Player::EditCulture() {
    if (auto* active = upkeep(roster)) return &active->culture;
    return roster ? &roster->grants.culture : nullptr;
}

// Linux XP2 RVA 0x1fe51f0
const religion::PlayerReligion* Player::GetReligion() const {
    if (auto* active = upkeep(roster); active && active->faith) return &active->faith->player;
    return roster ? &roster->grants.religion : nullptr;
}

// Linux XP2 RVA 0x241f780
religion::PlayerReligion* Player::EditReligion() {
    if (auto* active = upkeep(roster); active && active->faith) return &active->faith->player;
    return roster ? &roster->grants.religion : nullptr;
}

// Linux XP2 RVA 0x1fe5670
const diplomacy::PlayerDiplomacy* Player::GetDiplomacy() const {
    auto* active = upkeep(roster);
    return active ? active->diplomacy : nullptr;
}

// Linux XP2 RVA 0x206da80
diplomacy::PlayerDiplomacy* Player::EditDiplomacy() {
    auto* active = upkeep(roster);
    return active ? active->diplomacy : nullptr;
}

// Linux XP2 RVA 0x206f260
const PlayerEspionage* Player::GetEspionage() const {
    auto* active = upkeep(roster);
    return active ? active->espionage : nullptr;
}

// Linux XP2 RVA 0x24215d0
PlayerEspionage* Player::EditEspionage() {
    auto* active = upkeep(roster);
    return active ? active->espionage : nullptr;
}

// Linux XP2 RVA 0x206f340
const Treasury* Player::GetTreasury() const {
    if (auto* active = upkeep(roster)) return &active->treasury;
    return roster ? &roster->grants.treasury : nullptr;
}

// Linux XP2 RVA 0x24212e0
Treasury* Player::EditTreasury() {
    if (auto* active = upkeep(roster)) return &active->treasury;
    return roster ? &roster->grants.treasury : nullptr;
}

// Linux XP2 RVA 0x208ec20
const influence::PlayerInfluence* Player::GetInfluence() const {
    auto* active = upkeep(roster);
    return active ? &active->influence : nullptr;
}

// Linux XP2 RVA 0x208ec80
influence::PlayerInfluence* Player::EditInfluence() {
    auto* active = upkeep(roster);
    return active ? &active->influence : nullptr;
}

// Linux XP2 RVA 0x20a1090
const great_people::GreatPeoplePoints* Player::GetGreatPeoplePoints() const {
    auto* active = upkeep(roster);
    return active && active->great_people ? &active->great_people->points : nullptr;
}

// Linux XP2 RVA 0x2421350
great_people::GreatPeoplePoints* Player::EditGreatPeoplePoints() {
    auto* active = upkeep(roster);
    return active && active->great_people ? &active->great_people->points : nullptr;
}

// Linux XP2 RVA 0x2b34bc0
quests::PlayerQuests* Player::EditQuests() {
    auto* active = upkeep(roster);
    return active ? active->quests : nullptr;
}

// Linux XP2 RVA 0x2907230
score::Scoring* Player::EditScoring() {
    auto* active = upkeep(roster);
    return active ? active->scoring : nullptr;
}

// Linux XP2 RVA 0x2b32e10
Id Player::GetFavor(const congress::Manager& manager) const {
    return stats::GetDiplomaticFavor(manager.players.at(GetID()));
}

namespace {
bool player_yield(Id index, const plot_yield::YieldTypes& types) {
    return index == types.culture || index == types.gold || index == types.science || index == types.faith;
}

PlayerUpkeep& yield_sources(city_transfer::Roster* roster) {
    auto* active = upkeep(roster);
    if (!active) throw std::logic_error("missing player yield sources");
    return *active;
}
} // namespace

// Linux XP2 RVA 0x2b31be0
Id Player::GetYieldRate(Hash key, const plot_yield::Definitions& defs) const {
    const auto index = plot_yield::FindYieldIndex(defs, key);
    if (!player_yield(index, defs.types)) return 0;
    const auto& active = yield_sources(roster);
    if (index == defs.types.culture) return GetCulture()->GetCultureYield(active.culture_turn.yield);
    if (index == defs.types.gold) return GetTreasury()->GetGoldYield(active.gold);
    if (index == defs.types.science) return GetTechs()->GetScienceYield(active.science);
    const auto& faith = active.faith.value();
    return GetReligion()->GetFaithYield(faith.game, faith.inputs);
}

// Linux XP2 RVA 0x2b31c90
void Player::ChangeYieldRate(Id yield, Id delta, const plot_yield::YieldTypes& types) {
    // The change path takes an index directly, without a definition lookup.
    if (!player_yield(yield, types)) return;
    auto& active = yield_sources(roster);
    const Id amount = static_cast<Id>(static_cast<Hash>(delta) << 8);
    if (yield == types.culture) {
        EditCulture()->ChangeCultureRateChange(amount, active.culture_turn.report);
    } else if (yield == types.gold) {
        EditTreasury()->ChangeGoldRateChange(amount);
    } else if (yield == types.science) {
        EditTechs()->ChangeScienceRateChange(amount, active.research_effects.report);
    } else {
        EditReligion()->ChangeFaithRateChange(amount, active.faith.value().effects);
    }
}

PlayerTurn& Initializer::turn_state(Id id) {
    return id == scratch_id ? scratch_turn : processor.players.at(id);
}

const PlayerTurn& Initializer::turn_state(Id id) const {
    return id == scratch_id ? scratch_turn : processor.players.at(id);
}

// The valid bit represents an occupied pointer slot, independent of life state.
// Linux XP2 RVA 0x1fcc1b0
Player* Initializer::GetPlayer(Id id) {
    if (!turn_state(id).valid) return nullptr;
    return id == scratch_id ? &scratch_player : &players[id];
}

// Linux XP2 RVA 0x256d6a0
const Player* Initializer::GetPlayer(Id id) const {
    if (!turn_state(id).valid) return nullptr;
    return id == scratch_id ? &scratch_player : &players[id];
}

// Linux XP2 RVA 0x263d8b0
PlayerParameters::PlayerParameters()
    : id(-1), difficulty(-1), alive(true), scratch(false), observer(false), candidate(false),
      serialization(false) {}

// Linux XP2 RVA 0x2b335b0
StartingValues::StartingValues() : location(PlotCoord::Default()) {}

// Linux XP2 RVA 0x2b2c8e0
void StartingValues::Initialize() { Uninitialize(); }

// Linux XP2 RVA 0x2b2c8f0
void StartingValues::Uninitialize() { location.SetInvalid(); }

// Linux XP2 RVA 0x2103f10
PlotCoord StartingValues::GetLocation() const noexcept { return location; }

// Linux XP2 RVA 0x2103f00
const StartingValues& Player::GetStartingValues() const noexcept { return *this; }

// Linux XP2 RVA 0x263d8d0
StartingValues& Player::EditStartingValues() noexcept { return *this; }

// Linux XP2 RVA 0x2020890
bool Player::IsParticipant() const noexcept { return ever_alive; }

// Linux XP2 RVA 0x2b30480
bool Player::IsInitialized() const noexcept { return initialized; }

// Linux XP2 RVA 0x21e3b30
bool Player::IsObserver() const noexcept { return observer; }

// Linux XP2 RVA 0x2b30a70
void Player::SharedClears(PlayerTurn& turn) {
    turn.alive = ever_alive = scratch = observer = false;
    score = 0;
    turn.active = false;
    turn.simultaneous = true;
    circumnavigated = military_combat_adjacency = false;
    turn.blocking_state = 0;
    difficulty = move_capital_district = -1;
    modifiers = {};
}

namespace {
PlayerParameters new_player(Id id, Id difficulty) {
    PlayerParameters result;
    result.id = id;
    result.difficulty = difficulty;
    result.scratch = id == Initializer::scratch_id;
    return result;
}

constexpr PlayerSignal player_signals[] = {
    PlayerSignal::city_destroyed, PlayerSignal::city_liberated, PlayerSignal::city_loyalty_changed,
    PlayerSignal::player_defeated, PlayerSignal::levy_military, PlayerSignal::golden_age_changed,
    PlayerSignal::city_founded_new_continent, PlayerSignal::district_constructed,
    PlayerSignal::great_person_created
};

using Kind = PlayerManagerKind;
constexpr Kind startup_order[] = {
    Kind::resources, Kind::stats, Kind::techs, Kind::treasury, Kind::eras, Kind::turns,
    Kind::events, Kind::bonuses, Kind::espionage, Kind::culture, Kind::diplomacy, Kind::religion,
    Kind::districts, Kind::cities, Kind::names, Kind::units, Kind::formations, Kind::goody_hut,
    Kind::trade, Kind::great_people_points, Kind::influence, Kind::quests, Kind::wmds, Kind::heroes
};

// This order is independent of registration order. XP2 visits events twice
// and does not call the Congress component during this pass.
constexpr Kind shutdown_order[] = {
    Kind::formations, Kind::cities, Kind::names, Kind::districts, Kind::units, Kind::diplomacy,
    Kind::culture, Kind::religion, Kind::resources, Kind::stats, Kind::techs, Kind::treasury,
    Kind::eras, Kind::turns, Kind::events, Kind::goody_hut, Kind::trade, Kind::great_people_points,
    Kind::influence, Kind::quests, Kind::wmds, Kind::heroes, Kind::improvements, Kind::governors,
    Kind::cultural_identity, Kind::bonuses, Kind::espionage, Kind::events
};

components::Component* attached_component(components::Game* game, Id id, Kind kind) {
    auto* manager = game ? game->ActiveManager() : nullptr;
    if (!manager) return nullptr;
    auto& player = manager->roster.at(id);
    switch (kind) {
    case Kind::bonuses: return player.EditComponentByIndex(0);
    case Kind::governors: return player.EditComponentByIndex(1);
    case Kind::congress: return player.EditComponentByIndex(2);
    case Kind::ai_governors: return player.EditAIComponentByIndex(0);
    default: return nullptr;
    }
}
} // namespace

Player* Initializer::ManagerInitializePlayer(Id id, Id difficulty) {
    return ManagerInitializePlayer(new_player(id, difficulty));
}

bool Initializer::InitializePlayerInstance(Id id, Id difficulty) {
    return InitializePlayerInstance(new_player(id, difficulty));
}

// Linux XP2 RVA 0x2b2f4c0
bool Initializer::InitializePlayerInstance(const PlayerParameters& params) {
    const Id id = params.id;
    auto& player = id == scratch_id ? scratch_player : players.at(id);
    if (player.IsInitialized()) return true;
    player.in_use = true;
    player.id = id;
    player.difficulty = params.difficulty;
    player.scratch = params.scratch;
    player.observer = params.observer;
    auto& turn = turn_state(id);
    turn.human = GetConfiguration(id).IsHuman();
    turn.major = GetConfiguration(id).IsMajor();
    if (!params.scratch && !params.observer) {
        if (!params.serialization && !params.candidate) InitializeAliveState(id, params.alive);
        player.ever_alive = true;
    }
    player.archive_id = player.IsParticipant() && !player.IsScratch()
        ? NotificationTarget{static_cast<std::int16_t>(id), 0x12, 0}.GetBits() : none;
    auto counts = player_lifecycle.definitions;
    if (visibility && visibility->discovery) {
        const auto& discovery = *visibility->discovery;
        counts.units = static_cast<Hash>(discovery.units.types.size());
        counts.features = static_cast<Hash>(discovery.tiles.defs.features.size());
        counts.continents = discovery.continent_count;
        counts.terrain = static_cast<Hash>(discovery.tiles.defs.terrains.size());
    }
    player.encountered_units.assign(counts.units, false);
    player.revealed_features.assign(counts.features, false);
    player.found_continents.assign(counts.continents, false);
    player.has_signals = true;
    auto initialize = [&](Kind kind) {
        if (auto* component = attached_component(components, id, kind))
            component->InitializePlayer(id);
        else if (player_lifecycle.initialize)
            player_lifecycle.initialize(kind, params);
    };
    if (!player_lifecycle.initialize) effects.Run(Step::player_instance_managers, id);
    for (auto kind : startup_order) initialize(kind);
    if (!params.scratch) {
        for (auto kind : {Kind::improvements, Kind::governors, Kind::cultural_identity, Kind::congress})
            initialize(kind);
    }
    player.terrain_work_impassable.assign(counts.terrain, 0);
    player.random_event_no_unit_damage.assign(counts.random_events, 0);
    player.opposing_damage.assign(counts.random_events, 0);
    const auto agendas = counts.random_agendas + counts.historical_agendas;
    player.agendas.assign(agendas, -1);
    player.agenda_visibility.assign(agendas, -1);
    player.allowed_projects.assign(counts.projects, 0);
    player.chop_behaviors.clear();
    player.additional_pillage.clear();
    player.co2_reductions.fill(0);
    player.hut_replacements.assign(counts.improvements, -1);
    if (player_lifecycle.signal)
        for (auto signal : player_signals) player_lifecycle.signal(signal, id, true);
    player.EditStartingValues().Initialize();
    player.initialized = true;
    return true;
}

// Linux XP2 RVA 0x2b305f0
void Initializer::UninitializePlayerInstance(Id id) {
    auto& player = id == scratch_id ? scratch_player : players.at(id);
    if (!player.IsInitialized()) return;
    player.initialized = false;
    if (player_lifecycle.signal)
        for (auto signal : player_signals) player_lifecycle.signal(signal, id, false);
    player.archive_id = none;
    player.SharedClears(turn_state(id));
    auto uninitialize = [&](Kind kind) {
        if (auto* component = attached_component(components, id, kind))
            component->Uninitialize();
        else if (player_lifecycle.uninitialize)
            player_lifecycle.uninitialize(kind, id);
    };
    if (!player_lifecycle.uninitialize) effects.Run(Step::uninitialize_player, id);
    // The external strategy provider owns AI state, except this registered component.
    uninitialize(Kind::ai_governors);
    player.encountered_units.clear();
    player.revealed_features.clear();
    player.found_continents.clear();
    for (auto kind : shutdown_order) uninitialize(kind);
    player.allowed_improvements.clear();
    std::ranges::fill(player.hut_replacements, -1);
    player.avoided_events.clear();
    player.foreign_continent_units.clear();
    player.naval_districts.clear();
    std::ranges::fill(player.allowed_projects, 0);
    player.chop_behaviors.clear();
    player.additional_pillage.clear();
    player.agendas.clear();
    player.agenda_visibility.clear();
    player.has_signals = false;
    player.EditStartingValues().Uninitialize();
}

// Linux XP2 RVA 0x2103ff0
bool Player::WasEverAlive() const noexcept {
    return ever_alive;
}

// Linux XP2 RVA 0x21e3b40
bool Player::IsScratch() const noexcept {
    return scratch;
}

// Linux XP2 RVA 0x28e4ea0
const Slot& Configuration::GetPlayerConfiguration(Hash index) const noexcept {
    return index < slots.size() ? slots[index] : fallback;
}

// Linux XP2 RVA 0x28ebce0
Id Slot::GetTeam() const noexcept {
    return team; // Decoded signed variant, -1 for an absent key.
}

// Linux XP2 RVA 0x2b315e0
const Slot& Initializer::GetConfiguration(Id id) const noexcept {
    return config.GetPlayerConfiguration(static_cast<Hash>(id));
}

// Linux XP2 RVA 0x2b31af0
Id Initializer::GetTeam(Id id) const noexcept {
    return GetConfiguration(id).GetTeam();
}

// Linux XP2 RVA 0x206d900
const std::vector<Id>& Initializer::GetAlive() const noexcept {
    return lists.alive;
}

// Linux XP2 RVA 0x206deb0
const std::vector<Id>& Initializer::GetAliveMajors() const noexcept {
    return lists.majors;
}

// Linux XP2 RVA 0x206e200
Hash Initializer::GetAliveMajorsCount() const noexcept {
    return static_cast<Hash>(lists.majors.size());
}

// Linux XP2 RVA 0x2b529e0
Player* Initializer::GetScratchPlayer(bool refresh) {
    if (!GetPlayer(scratch_id) || refresh) ManagerInitializePlayer(scratch_id, -1);
    return GetPlayer(scratch_id);
}

// Linux XP2 RVA 0x2b52a40
void Initializer::ReleaseScratchPlayer() {
    if (GetPlayer(scratch_id)) UninitializePlayer(scratch_id);
}

// Linux XP2 RVA 0x2b51910
void Initializer::DeallocateInstance(Id id, Player* instance) {
    if (id == -1 || !instance) return;
    const auto it = std::ranges::find(allocation, id);
    if (it != allocation.end()) {
        *it = -1;
        if (auto* manager = components ? components->ActiveManager() : nullptr) {
            manager->roster.at(id).Clear();
            if (id < scratch_id) --manager->allocated;
        }
    }
    *instance = {};
    turn_state(id) = {};
}

// Linux XP2 RVA 0x2b51ec0
void Initializer::UninitializePlayer(Id id) {
    if (id == -1) return;
    auto* instance = GetPlayer(id);
    if (!instance) return;
    UninitializePlayerInstance(id);
    DeallocateInstance(id, instance);
    InitializeLists();
    effects.Run(Step::player_removed, id);
}

// Linux XP2 RVA 0x2b51840
void Initializer::UninitializePlayerManager() {
    if (!manager_initialized) return;
    manager_initialized = false;
    for (Id id : allocation) {
        if (id == -1) continue;
        auto* instance = GetPlayer(id);
        if (!instance) continue;
        UninitializePlayerInstance(id);
        DeallocateInstance(id, instance);
    }
    allocation.clear();
    processor.local_player = local_observer = -1;
    ClearLists();
}

} // namespace c6::initialization
