#include "c6/initialization.hpp"
#include "c6/builder.hpp"
#include "c6/improvement_capture.hpp"
#include "c6/diplomacy_state.hpp"
#include "c6/player_events.hpp"
#include "c6/game_components.hpp"
#include "c6/discovery.hpp"
#include "c6/city_transfer.hpp"
#include "c6/congress.hpp"
#include "c6/eras.hpp"
#include "c6/envoy_orders.hpp"
#include "c6/governors.hpp"
#include "c6/heroes.hpp"
#include "c6/quests.hpp"
#include "c6/stats.hpp"
#include "c6/upkeep.hpp"
#include "c6/player_yields.hpp"
#include "c6/player_districts.hpp"
#include "c6/promotions.hpp"
#include "c6/training.hpp"
#include "c6/message_stream.hpp"
#include "c6/player_stream.hpp"
#include "c6/player_property_stream.hpp"

#include <algorithm>
#include <cmath>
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
plot_yield::PropertyMap& Player::EditDynamicProperties() { return PlayerPropertyStream{*this}.Edit(); }

// Linux XP2 RVA 0x2b32de0
std::shared_ptr<modifiers::ModifierObject> Player::GetModifierObject() const {
    return modifier;
}

// Linux XP2 RVA 0x2b2f450
void Player::SetModifierObject(std::shared_ptr<modifiers::ModifierObject> object) const {
    modifier = std::move(object);
}

// These adapters only borrow existing storage. A roster can be installed
// before upkeep is attached, and the host may rebind upkeep between turns.
PlayerUpkeep* Player::active_upkeep() const {
    return roster ? roster->manager.upkeep : upkeep;
}

namespace {

// A grant state can predate allocation, survive teardown or be installed
// through a city roster. Never create a new one during cleanup.
StartingGrants* grants_for(const Player& player) {
    return player.roster ? &player.roster->player.world.cities.grants : player.game ? player.game->grants : nullptr;
}

GrantPlayer* grant_state(const Player& player) {
    // A roster binds its owner's slot even before player initialization sets the ID.
    if (player.roster) return &player.roster->grants;
    auto* grants = grants_for(player);
    if (!grants) return nullptr;
    auto it = grants->players.find(player.GetID());
    return it == grants->players.end() ? nullptr : &it->second;
}

UnitManager* units_for(Player& player) {
    auto* state = grant_state(player);
    auto* manager = state ? state->unit_manager : nullptr;
    if (manager && &manager->owner != state)
        throw std::invalid_argument("unit manager bound to another roster");
    return manager;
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

// Linux XP2 RVA 0x27e3600
const identity::Player* Player::GetCulturalIdentity() const {
    if (!roster) return nullptr;
    const auto& pressure = roster->player.world.pressure;
    const auto owner = roster->player.owner;
    if (const auto* active = pressure.find(owner)) return active;
    const auto it = std::ranges::find(pressure.inactive, owner, &identity::Player::id);
    return it == pressure.inactive.end() ? nullptr : &*it;
}

// Linux XP2 RVA 0x1fd0e40
ai_cities::CityManager* Player::GetCityManager() { return roster ? roster->city_manager : nullptr; }

// Linux XP2 RVA 0x28eb270
std::string_view Slot::GetCivilizationAdjective() const { return civilization_adjective; }

// Linux XP2 RVA 0x2b31ad0
std::string_view Player::GetCivilizationAdjective(const Configuration& config) const {
    return config.GetPlayerConfiguration(GetID()).GetCivilizationAdjective();
}

// Linux XP2 RVA 0x1fccc20
const found_city::Player* Player::GetCities() const { return city_manager(roster); }

// Linux XP2 RVA 0x20a8cb0
found_city::Player* Player::EditCities() { return city_manager(roster); }

// Linux XP2 RVA 0x1fccc70
const GrantPlayer* Player::GetUnits() const { return roster ? &roster->grants : nullptr; }

// Linux XP2 RVA 0x1fe4d90
GrantPlayer* Player::EditUnits() { return roster ? &roster->grants : nullptr; }

// Linux XP2 RVA 0x2b32be0
void Player::InitializePostLoad() {
    if (!roster) throw std::logic_error("player post-load requires a live roster");
    auto& world = roster->player.world;
    auto& grants = world.cities.grants;
    const auto& post_load = grants.game.player_lifecycle.post_load;
    if (post_load) {
        using enum PlayerPostLoad;
        for (auto step : {targets, behavior_trees, culture, diplomatic, economic, grand_strategic,
                          religious, research, control})
            post_load(step, GetID());
    }
    auto& units = *EditUnits();
    for (auto it = units.Begin(), end = units.End(); it != end; ++it) {
        auto& unit = it->second;
        if (unit.health.IsDead() || !unit.GetLocation().IsValid() || !unit.GetSightPlots().empty()) continue;
        if (!grants.unit_sight) throw std::logic_error("missing post-load unit sight manager");
        grants.unit_sight->PolulateSight(unit, unit.GetLocation());
    }
    auto* cities = EditCities();
    if (!cities) throw std::logic_error("missing post-load city roster");
    for (auto it = cities->Begin(), end = cities->End(); it != end; ++it) {
        auto& city = it->second;
        city.EditBuildings().InitializePostLoad(world.GreatWorks(city), world.culture);
        city.EditCitizens().InitializePostLoad(world.cities.appeal);
    }
}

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
const trade::Player* Player::GetTrade() const { return trade_manager(active_upkeep()); }

// Linux XP2 RVA 0x24204c0
trade::Player* Player::EditTrade() { return trade_manager(active_upkeep()); }

// Linux XP2 RVA 0x1fcd110
const research::PlayerTechs* Player::GetTechs() const {
    if (auto* active = active_upkeep()) return &active->techs;
    auto* state = grant_state(*this);
    return state ? &state->techs : nullptr;
}

// Linux XP2 RVA 0x2189e70
research::PlayerTechs* Player::EditTechs() {
    if (auto* active = active_upkeep()) return &active->techs;
    auto* state = grant_state(*this);
    return state ? &state->techs : nullptr;
}

// Linux XP2 RVA 0x1fcd190
const PlayerResources* Player::GetResources() const {
    auto* active = active_upkeep();
    return active ? &active->resources : nullptr;
}

// Linux XP2 RVA 0x2421650
PlayerResources* Player::EditResources() {
    auto* active = active_upkeep();
    return active ? &active->resources : nullptr;
}

// Linux XP2 RVA 0x1fe27b0
const stats::Stats* Player::GetStats() const {
    if (auto* active = active_upkeep(); active && active->stats) return active->stats;
    return roster ? roster->grants.statistics : nullptr;
}

// Linux XP2 RVA 0x2423e20
stats::Stats* Player::EditStats() {
    if (auto* active = active_upkeep(); active && active->stats) return active->stats;
    return roster ? roster->grants.statistics : nullptr;
}

// Linux XP2 RVA 0x1fe28b0
const civics::PlayerCulture* Player::GetCulture() const {
    if (auto* active = active_upkeep()) return &active->culture;
    auto* state = grant_state(*this);
    return state ? &state->culture : nullptr;
}

// Linux XP2 RVA 0x2037910
civics::PlayerCulture* Player::EditCulture() {
    if (auto* active = active_upkeep()) return &active->culture;
    auto* state = grant_state(*this);
    return state ? &state->culture : nullptr;
}

// Linux XP2 RVA 0x1fe51f0
const religion::PlayerReligion* Player::GetReligion() const {
    if (auto* active = active_upkeep(); active && active->faith) return &active->faith->player;
    return roster ? &roster->grants.religion : nullptr;
}

// Linux XP2 RVA 0x241f780
religion::PlayerReligion* Player::EditReligion() {
    if (auto* active = active_upkeep(); active && active->faith) return &active->faith->player;
    return roster ? &roster->grants.religion : nullptr;
}

// Linux XP2 RVA 0x1fe5670
const diplomacy::PlayerDiplomacy* Player::GetDiplomacy() const {
    auto* active = active_upkeep();
    if (active && active->diplomacy) return active->diplomacy;
    auto* state = game ? game->player_lifecycle.diplomacy : nullptr;
    if (!state) return nullptr;
    if (id == Initializer::scratch_id) return &state->scratch;
    return state->contacts.relations.valid(id) ? &state->contacts.relations.player(id) : nullptr;
}

// Linux XP2 RVA 0x206da80
diplomacy::PlayerDiplomacy* Player::EditDiplomacy() {
    if (auto* active = active_upkeep(); active && active->diplomacy) return active->diplomacy;
    auto* state = game ? game->player_lifecycle.diplomacy : nullptr;
    if (!state) return nullptr;
    if (id == Initializer::scratch_id) return &state->scratch;
    return state->contacts.relations.valid(id) ? &state->contacts.relations.player(id) : nullptr;
}

// Linux XP2 RVA 0x206f260
const PlayerEspionage* Player::GetEspionage() const {
    auto* active = active_upkeep();
    return active ? active->espionage : nullptr;
}

// Linux XP2 RVA 0x24215d0
PlayerEspionage* Player::EditEspionage() {
    auto* active = active_upkeep();
    return active ? active->espionage : nullptr;
}

// Linux XP2 RVA 0x206f340
const Treasury* Player::GetTreasury() const {
    if (auto* active = active_upkeep()) return &active->treasury;
    return roster ? &roster->grants.treasury : nullptr;
}

// Linux XP2 RVA 0x24212e0
Treasury* Player::EditTreasury() {
    if (auto* active = active_upkeep()) return &active->treasury;
    return roster ? &roster->grants.treasury : nullptr;
}

// Linux XP2 RVA 0x208ec20
const influence::PlayerInfluence* Player::GetInfluence() const {
    auto* active = active_upkeep();
    return active ? &active->influence : nullptr;
}

// Linux XP2 RVA 0x208ec80
influence::PlayerInfluence* Player::EditInfluence() {
    auto* active = active_upkeep();
    return active ? &active->influence : nullptr;
}

// Linux XP2 RVA 0x20a1090
const great_people::GreatPeoplePoints* Player::GetGreatPeoplePoints() const {
    auto* active = active_upkeep();
    return active && active->great_people ? &active->great_people->points : nullptr;
}

// Linux XP2 RVA 0x2421350
great_people::GreatPeoplePoints* Player::EditGreatPeoplePoints() {
    auto* active = active_upkeep();
    return active && active->great_people ? &active->great_people->points : nullptr;
}

// Linux XP2 RVA 0x2b50300
const quests::PlayerQuests* Player::GetQuests() const {
    auto* active = active_upkeep();
    return active ? active->quests : nullptr;
}

// Linux XP2 RVA 0x2b34bc0
quests::PlayerQuests* Player::EditQuests() {
    auto* active = active_upkeep();
    return active ? active->quests : nullptr;
}

// Linux XP2 RVA 0x2907230
score::Scoring* Player::EditScoring() {
    auto* active = active_upkeep();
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

PlayerUpkeep& yield_sources(PlayerUpkeep* active) {
    if (!active) throw std::logic_error("missing player yield sources");
    return *active;
}
} // namespace

// Linux XP2 RVA 0x2b31be0
Id Player::GetYieldRate(Hash key, const plot_yield::Definitions& defs) const {
    const auto index = plot_yield::FindYieldIndex(defs, key);
    if (!player_yield(index, defs.types)) return 0;
    const auto& active = yield_sources(active_upkeep());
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
    auto& active = yield_sources(active_upkeep());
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

// Linux XP2 RVA 0x2423430
Player* Initializer::ManagerEditPlayer(Id id) { return GetPlayer(id); }

// Linux XP2 RVA 0x2427d30
Player* Initializer::EditValidPlayer(Id id) {
    return static_cast<Hash>(id) <= scratch_id && GetPlayerToIndex()[id] != -1
        ? ManagerEditPlayer(id) : nullptr;
}

// Linux XP2 RVA 0x2b52d90
Id Initializer::GetFirstTurnActiveHuman() const {
    for (const auto id : GetAliveMajors()) {
        if (IsHuman(id) && turn_state(id).IsTurnActive()) return GetPlayer(id)->GetID();
    }
    return -1;
}

// Linux XP2 RVA 0x2c9aba0
std::ostream& WritePlayerID(std::ostream& out, Id id) {
    return message_stream::Write(out, id);
}

// Linux XP2 RVA 0x2c9abd0
std::istream& ReadPlayerID(std::istream& in, Id& id) {
    return message_stream::Read(in, id);
}

// Linux XP2 RVA 0x20e92e0
Hash PlayerStream::DifficultyHash(Id index) const {
    const auto& rows = config.difficulties;
    if (Hash(index) >= rows.size()) return rows.contains(Hash(index)) ? Hash(index) : none;
    const auto it = std::ranges::find(rows, index, &std::pair<const Hash, Id>::second);
    return it == rows.end() ? none : it->first;
}

// Linux XP2 RVA 0x20e9e80
Id PlayerStream::DifficultyIndex(Hash hash) const {
    if (hash < config.difficulties.size()) return static_cast<Id>(hash);
    auto it = config.difficulties.find(hash);
    return it == config.difficulties.end() ? -1 : it->second;
}

// Linux XP2 RVA 0x2d4f570
std::ostream& PlayerStream::WriteDifficulty(std::ostream& out, Id difficulty) const {
    return message_stream::Write(out, DifficultyHash(difficulty));
}

// Linux XP2 RVA 0x2d4f5a0
std::istream& PlayerStream::ReadDifficulty(std::istream& in, Id& difficulty) const {
    Hash hash;
    message_stream::Read(in, hash);
    difficulty = DifficultyIndex(hash);
    return in;
}

// Linux XP2 RVA 0x2c9af80
std::ostream& PlayerStream::WriteBlocking(std::ostream& out, Id state) {
    return message_stream::Write(out, state);
}

// Linux XP2 RVA 0x2c9afb0
std::istream& PlayerStream::ReadBlocking(std::istream& in, Id& state) {
    return message_stream::Read(in, state);
}

// Prefix of WritePlayer, also available for inspecting partial records.
// Linux XP2 RVA 0x2b4ee00
std::ostream& PlayerStream::WritePrefix(std::ostream& out, const Player& player) const {
    using message_stream::Write;
    if (!player.game) throw std::logic_error("unbound player in archive writer");
    const auto& turn = player.game->turn_state(player.id);
    Write(out, Id{47});
    WritePlayerID(out, player.id);
    Write(out, player.GetLocation());
    Write(out, player.score);
    const auto& m = player.modifiers;
    Write(out, m.pillage_district);
    Write(out, m.pillage_improvement);
    Write(out, m.district_percent);
    Write(out, m.project_percent);
    Write(out, m.wonder_percent);
    for (Id score : m.scenario_scores) Write(out, score);
    Write(out, m.levy_tokens);
    Write(out, m.golden_age_routes);
    Write(out, m.foreign_continent_routes);
    Write(out, m.ignore_strategic_resource_levied);
    Write(out, m.healing_from_dispersal);
    WriteBlocking(out, turn.blocking_state);
    Write(out, turn.alive);
    Write(out, player.ever_alive);
    Write(out, turn.active);
    Write(out, turn.simultaneous);
    Write(out, player.circumnavigated);
    Write(out, player.military_combat_adjacency);
    WriteDifficulty(out, player.difficulty);
    districts.WriteIndexToHash(out, player.move_capital_district);
    projects.WriteIndexToHash(out, player.move_capital_project);
    return Write(out, m.tiles);
}

// Prefix of ReadPlayer. Validate the local version and owner before invoking
// the influence-map hook, which XP2 calls before reading the header.
// Linux XP2 RVA 0x2b4f490
Id PlayerStream::ReadPrefix(std::istream& in, Player& player) const {
    using message_stream::Read;
    if (!player.game) throw std::logic_error("unbound player in archive reader");
    Id version, owner;
    Read(in, version);
    if (version != 47) throw std::invalid_argument("unsupported player version");
    ReadPlayerID(in, owner);
    if (owner != player.id) throw std::invalid_argument("player ID differs from manager entry");
    if (initialize_influence_map) initialize_influence_map(player);
    Read(in, player.location);
    Read(in, player.score);
    auto& m = player.modifiers;
    Read(in, m.pillage_district);
    Read(in, m.pillage_improvement);
    Read(in, m.district_percent);
    Read(in, m.project_percent);
    Read(in, m.wonder_percent);
    for (auto& score : m.scenario_scores) Read(in, score);
    Read(in, m.levy_tokens);
    Read(in, m.golden_age_routes);
    Read(in, m.foreign_continent_routes);
    Read(in, m.ignore_strategic_resource_levied);
    Read(in, m.healing_from_dispersal);
    auto& turn = player.game->turn_state(player.id);
    ReadBlocking(in, turn.blocking_state);
    Read(in, turn.alive);
    Read(in, player.ever_alive);
    Read(in, turn.active);
    Read(in, turn.simultaneous);
    Read(in, player.circumnavigated);
    Read(in, player.military_combat_adjacency);
    ReadDifficulty(in, player.difficulty);
    player.move_capital_district = districts.Read(in);
    player.move_capital_project = projects.Read(in);
    Read(in, m.tiles);
    player.game->InitializeLists();
    return version;
}

// The component registry owns the count when installed. A standalone
// initializer keeps the same counter even without a component registry.
Hash& Initializer::PlayerCount() {
    auto* manager = components ? components->ActiveManager() : nullptr;
    return manager ? manager->allocated : standalone_player_count;
}

const Hash& Initializer::PlayerCount() const {
    const auto* manager = components ? components->ActiveManager() : nullptr;
    return manager ? manager->allocated : standalone_player_count;
}

// Linux XP2 RVA 0x2b51060
std::ostream& Initializer::WritePlayerManager(std::ostream& out, const PlayerWriter& write) const {
    message_stream::Write(out, Id{1});
    message_stream::Write(out, PlayerCount());
    // The writer walks the first count allocation slots, without compacting holes.
    for (Hash i = 0; i < PlayerCount(); ++i) {
        const auto id = allocation.at(i);
        const auto* player = id == -1 ? nullptr : GetPlayer(id);
        if (!player) throw std::logic_error("empty player slot in serialized allocation prefix");
        WritePlayerID(out, player->GetID());
        write(out, *player);
    }
    return out;
}

// Linux XP2 RVA 0x2b510f0
std::istream& Initializer::ReadPlayerManager(std::istream& in, const PlayerReader& read) {
    Id version;
    Hash count;
    message_stream::Read(in, version);
    message_stream::Read(in, count);
    PlayerCount() = 0;
    for (Hash i = 0; i < count; ++i) {
        PlayerParameters params;
        params.serialization = true;
        ReadPlayerID(in, params.id);
        if (static_cast<Hash>(params.id) > scratch_id) throw std::out_of_range("invalid saved player ID");
        auto* player = ManagerInitializePlayer(params);
        if (!player) throw std::logic_error("player manager must be initialized before reading");
        read(in, *player);
    }
    return in;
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
// XP2 deletes these managers explicitly in the same order as construction.
// Registered components have a separate lifetime in the base class.
constexpr Kind manager_order[] = {
    Kind::trade, Kind::units, Kind::cities, Kind::names, Kind::diplomacy, Kind::districts,
    Kind::culture, Kind::espionage, Kind::resources, Kind::scoring, Kind::stats, Kind::techs,
    Kind::religion, Kind::formations, Kind::goody_hut, Kind::eras, Kind::great_people_points,
    Kind::influence, Kind::quests, Kind::improvements, Kind::heroes, Kind::cultural_identity,
    Kind::treasury, Kind::turns, Kind::events
};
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

PlayerDefinitions definition_counts(const Initializer& game) {
    auto* visibility = game.visibility;
    auto counts = game.player_lifecycle.definitions;
    if (visibility && visibility->discovery) {
        const auto& discovery = *visibility->discovery;
        counts.units = static_cast<Hash>(discovery.units.types.size());
        counts.features = static_cast<Hash>(discovery.tiles.defs.features.size());
        counts.continents = discovery.continent_count;
        counts.terrain = static_cast<Hash>(discovery.tiles.defs.terrains.size());
    }
    return counts;
}

void reset_discovery(Player& player) {
    const auto counts = definition_counts(*player.game);
    player.encountered_units.assign(counts.units, false);
    player.revealed_features.assign(counts.features, false);
    player.found_continents.assign(counts.continents, false);
}

void clear_permissions(Player& player) {
    const auto& counts = player.game->player_lifecycle.definitions;
    player.allowed_improvements.clear();
    player.hut_replacements.assign(counts.improvements, -1);
    player.avoided_events.clear();
    player.foreign_continent_units.clear();
    player.naval_districts.clear();
    player.allowed_projects.assign(counts.projects, 0);
    player.chop_behaviors.clear();
}

stats::Stats* stats_for(Player& player) {
    if (auto* stats = player.EditStats()) return stats;
    if (auto* state = grant_state(player)) return state->statistics;
    return nullptr;
}

influence::EnvoyPlayer* envoys_for(Player& player) {
    auto* orders = player.game->signals ? player.game->signals->envoys : nullptr;
    if (!orders) return nullptr;
    auto it = orders->players.find(player.GetID());
    return it == orders->players.end() ? nullptr : &it->second;
}

identity::Player* identity_for(Player& player) {
    if (!player.roster) return nullptr;
    auto& world = player.roster->player.world;
    for (auto* list : {&world.loyalty, &world.inactive}) {
        auto it = std::ranges::find(*list, player.GetID(), &identity::Player::id);
        if (it != list->end()) return &*it;
    }
    return nullptr;
}

movement::Formations* formations_for(Player& player) {
    if (auto* formations = player.EditFormations()) return formations;
    if (auto* state = grant_state(player)) return &state->movement.formations;
    return nullptr;
}

Treasury* treasury_for(Player& player) {
    if (auto* treasury = player.EditTreasury()) return treasury;
    if (auto* state = grant_state(player)) return &state->treasury;
    return nullptr;
}

template<class F>
bool with_techs(Player& player, F visit) {
    if (auto* active = player.active_upkeep()) visit(active->techs, active->tech_rules);
    else if (auto* state = grant_state(player)) visit(state->techs, grants_for(player)->techs);
    else return false;
    return true;
}

template<class F>
bool with_culture(Player& player, F visit) {
    auto* active = player.active_upkeep();
    if (active && active->culture_turn.policies && active->culture_turn.context) {
        const auto& turn = active->culture_turn;
        visit(active->culture, active->civic_rules, *turn.policies, turn.context->rules);
    } else if (auto* state = grant_state(player); state && (!active || &active->culture == &state->culture)) {
        auto* grants = grants_for(player);
        visit(state->culture, grants->civics, state->policies, grants->policies);
    } else return false;
    return true;
}

components::Component* attached_component(components::Game* game, Id id, Kind kind) {
    auto* manager = game ? game->ActiveManager() : nullptr;
    if (!manager) return nullptr;
    auto& player = manager->roster.at(id);
    switch (kind) {
    case Kind::bonuses: return player.EditComponentByIndex(manager->bonuses_index);
    case Kind::governors: return player.EditComponentByIndex(1);
    case Kind::congress: return player.EditComponentByIndex(2);
    case Kind::ai_governors: return player.EditAIComponentByIndex(0);
    default: return nullptr;
    }
}
} // namespace

// The host may attach a roster, district production and upkeep before
// allocation. Only those borrowed views survive placement in a fresh slot.
// Linux XP2 RVA 0x2b2c900
void Player::Construct(Initializer& owner, Id slot) {
    Player fresh;
    fresh.roster = roster;
    fresh.districts = districts;
    fresh.upkeep = upkeep;
    *this = std::move(fresh);
    game = &owner;
    id = slot;
    auto& turn = game->turn_state(id);
    // Activation flags and counters belong to the processor, which may have
    // already restored them from the game stream.
    turn.alive = turn.active = false;
    turn.simultaneous = true;
    turn.blocking_state = 0;
    for (Kind kind : manager_order) {
        if (kind == Kind::events) events = std::make_shared<EventManager>(this);
        else {
            if (game->player_lifecycle.construct) game->player_lifecycle.construct(kind, *this);
            if (kind == Kind::units)
                if (auto* units = units_for(*this)) units->Construct();
        }
    }
}

// The native modifier reference check only logs diagnostics.
// Linux XP2 RVA 0x2b2e9f0
void Player::Destroy() {
    SetModifierObject(nullptr);
    for (Kind kind : manager_order) {
        if (kind == Kind::events) {
            if (events.use_count() > 1) events->Uninitialize(true);
            events.reset();
        } else {
            if (kind == Kind::units) {
                if (auto* units = units_for(*this)) units->Destroy();
                else if (auto* state = grant_state(*this)) state->ReleaseUnitSlots();
            }
            if (game && game->player_lifecycle.destroy) game->player_lifecycle.destroy(kind, *this);
        }
    }
    auto* manager = game && game->components ? game->components->ActiveManager() : nullptr;
    const auto slot = id;
    *this = {};
    if (manager) manager->roster.at(slot).Clear();
}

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
    player.game = this;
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
    reset_discovery(player);
    player.has_signals = true;
    auto initialize = [&](Kind kind) {
        switch (kind) {
        case Kind::stats:
            if (auto* stats = stats_for(player))
                if (auto* state = grant_state(player)) stats->Initialize(*state, params.scratch);
            break;
        case Kind::techs:
            with_techs(player, [&](auto& techs, const auto& rules) { techs.Initialize(rules, player); });
            break;
        case Kind::treasury:
            if (auto* treasury = treasury_for(player)) treasury->Initialize(id, player.IsParticipant());
            break;
        case Kind::eras:
            if (auto* eras = player.EditEras()) eras->Initialize(player);
            break;
        case Kind::events:
            if (!player.events) player.events = std::make_shared<EventManager>(&player);
            player.EditEvents()->Initialize(&player);
            break;
        case Kind::culture:
            with_culture(player, [&](auto& culture, const auto& civics, auto& policies, const auto& rules) {
                culture.Initialize(player, civics, policies, rules);
            });
            break;
        case Kind::diplomacy:
            if (auto* state = player_lifecycle.diplomacy) {
                diplomacy::PlayerDiploInitParameters init;
                init.scratch = params.scratch;
                init.serialization = params.serialization;
                auto& diplomacy = id == scratch_id ? state->scratch : state->contacts.relations.player(id);
                diplomacy.Initialize(id, *state, init);
            }
            break;
        case Kind::units:
            if (auto* units = units_for(player); units && units->rules) {
                const auto& rules = *units->rules;
                units->Initialize(player, rules.traits, rules.era, rules.resources, rules.promotion_classes,
                                  rules.corps, rules.army);
            }
            break;
        case Kind::formations:
            if (auto* formations = formations_for(player)) formations->Initialize(id);
            break;
        case Kind::trade:
            if (auto* trade = player.EditTrade()) trade->Initialize(id, player.IsParticipant(), trade->definitions);
            break;
        case Kind::great_people_points:
            if (auto* points = player.EditGreatPeoplePoints(); points && points->GetPlayer())
                points->Initialize(points->EditPlayer());
            break;
        case Kind::influence:
            if (auto* envoys = envoys_for(player))
                envoys->Initialize(id, static_cast<Hash>(envoys->yield_per_given_token.size()));
            break;
        case Kind::quests:
            if (auto* quests = player.EditQuests(); quests && quests->parent)
                quests->Initialize(*quests->parent, player.IsParticipant());
            break;
        case Kind::improvements:
            if (auto* view = player.EditImprovements(); view && view->improvements)
                view->improvements->Initialize(player);
            break;
        case Kind::cultural_identity:
            if (auto* identity = identity_for(player)) identity->Initialize(player);
            break;
        default: break;
        }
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
    const auto counts = definition_counts(*this);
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
        switch (kind) {
        case Kind::formations:
            if (auto* formations = formations_for(player)) formations->Uninitialize();
            break;
        case Kind::units:
            if (auto* units = units_for(player)) units->Uninitialize();
            else if (!player_lifecycle.uninitialize)
                if (auto* state = grant_state(player)) UnitManager::Clear(*state);
            break;
        case Kind::diplomacy:
            if (auto* state = player_lifecycle.diplomacy)
                (id == scratch_id ? state->scratch : state->contacts.relations.player(id)).Uninitialize();
            break;
        case Kind::culture:
            with_culture(player, [](auto& culture, const auto&, auto&, const auto&) { culture.Uninitialize(); });
            break;
        case Kind::stats:
            if (auto* stats = stats_for(player)) stats->Uninitialize();
            break;
        case Kind::techs:
            with_techs(player, [](auto& techs, const auto&) { techs.Uninitialize(); });
            break;
        case Kind::treasury:
            if (auto* treasury = treasury_for(player)) treasury->Uninitialize();
            break;
        case Kind::eras:
            if (auto* eras = player.EditEras()) eras->Uninitialize();
            break;
        case Kind::events:
            if (auto* manager = player.EditEvents()) manager->Uninitialize(game_attached);
            break;
        case Kind::trade:
            if (auto* trade = player.EditTrade()) trade->Uninitialize();
            break;
        case Kind::great_people_points:
            if (auto* points = player.EditGreatPeoplePoints()) points->Uninitialize();
            break;
        case Kind::influence:
            if (auto* envoys = envoys_for(player)) envoys->Uninitialize();
            break;
        case Kind::quests:
            if (auto* quests = player.EditQuests()) quests->Uninitialize();
            break;
        case Kind::improvements:
            if (auto* view = player.EditImprovements(); view && view->improvements)
                view->improvements->Uninitialize();
            break;
        case Kind::cultural_identity:
            if (auto* identity = identity_for(player)) identity->Uninitialize();
            break;
        default: break;
        }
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
    clear_permissions(player);
    player.additional_pillage.clear();
    player.agendas.clear();
    player.agenda_visibility.clear();
    player.has_signals = false;
    player.EditStartingValues().Uninitialize();
}

// Linux XP2 RVA 0x2b30eb0
void Player::InitializeCivilization() {}

// Linux XP2 RVA 0x2b30ec0
void Player::InitializeListeners(Effects& effects) {
    if (auto* manager = EditEvents()) manager->InitializeListeners(game && game->IsInstanced() ? game : nullptr);
    effects.Run(Step::listeners, GetID());
}

// Reset retains the subscriptions, archive and initialized flag. Managers
// needing external rules or world state use the lifecycle binding in place.
// Linux XP2 RVA 0x2b30ef0
bool Player::Reset() {
    if (!game) throw std::logic_error("reset requires a bound player");
    SharedClears(game->turn_state(GetID()));
    reset_discovery(*this);

    const auto external = [&](Kind kind) {
        if (game->player_lifecycle.reset) game->player_lifecycle.reset(kind, *this);
    };
    if (auto* formations = formations_for(*this)) formations->Reset();
    else external(Kind::formations);
    external(Kind::cities);
    external(Kind::districts);
    if (auto* units = units_for(*this); units && units->rules) {
        const auto& rules = *units->rules;
        units->Reset(rules.traits, rules.era, rules.resources, rules.promotion_classes, rules.corps, rules.army);
    } else if (game->player_lifecycle.reset) external(Kind::units);
    else if (auto* state = grant_state(*this)) UnitManager::Clear(*state);
    diplomacy::PlayerDiploInitParameters params;
    params.scratch = IsScratch(); // Read after SharedClears, including for slot 64.
    if (auto* diplomacy = EditDiplomacy(); diplomacy && diplomacy->state) diplomacy->Reset(params);
    else external(Kind::diplomacy);
    if (!with_culture(*this, [](auto& culture, const auto& civics, auto& policies, const auto& rules) {
        culture.Reset(civics, policies, rules);
    })) external(Kind::culture);
    external(Kind::religion);
    if (auto* bonuses = attached_component(game->components, id, Kind::bonuses)) bonuses->ResetPlayer();
    else external(Kind::bonuses);
    external(Kind::espionage);
    if (auto* resources = EditResources()) resources->Reset();
    else external(Kind::resources);
    if (auto* stats = stats_for(*this)) stats->Reset();
    else external(Kind::stats);
    if (!with_techs(*this, [](auto& techs, const auto& rules) { techs.Reset(rules); }))
        external(Kind::techs);
    if (auto* treasury = treasury_for(*this)) treasury->Reset();
    else external(Kind::treasury);
    if (auto* eras = EditEras()) eras->Reset();
    else {
        era = -1;
        external(Kind::eras);
    }
    if (auto* turns = EditTurnManager()) turns->Reset();
    else external(Kind::turns);
    if (auto* manager = EditEvents()) manager->Reset();
    external(Kind::goody_hut);
    if (auto* trade = EditTrade()) trade->Reset(trade->definitions);
    else external(Kind::trade);
    if (auto* points = EditGreatPeoplePoints()) points->Reset();
    else external(Kind::great_people_points);
    if (auto* envoys = envoys_for(*this))
        envoys->Reset(static_cast<Hash>(envoys->yield_per_given_token.size()));
    else external(Kind::influence);
    if (auto* quests = EditQuests()) quests->Reset();
    else external(Kind::quests);
    auto* grants = grants_for(*this);
    auto* heroes = grants ? grants->hero_manager : nullptr;
    if (heroes && heroes->players.contains(id)) heroes->players.at(id).Reset();
    else external(Kind::heroes);
    if (auto* view = EditImprovements(); view && view->improvements) view->improvements->Reset();
    else external(Kind::improvements);
    if (auto* governors = attached_component(game->components, id, Kind::governors)) governors->ResetPlayer();
    else if (auto* active = active_upkeep(); active && active->governors) active->governors->Reset();
    else external(Kind::governors);
    if (auto* identity = identity_for(*this)) identity->Reset();
    else external(Kind::cultural_identity);

    clear_permissions(*this);
    terrain_work_impassable.assign(definition_counts(*game).terrain, 0);
    return true;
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

// Linux XP2 RVA 0x1fe5640
const std::vector<Id>& Initializer::GetAliveIDs() const noexcept {
    return lists.alive;
}

// Linux XP2 RVA 0x2004210
const std::vector<Id>& Initializer::GetAliveMajorIDs() const noexcept {
    return lists.majors;
}

// Linux XP2 RVA 0x208ea10
const std::vector<Id>& Initializer::GetAliveMinorIDs() const noexcept {
    return lists.minors;
}

// Linux XP2 RVA 0x20dfd50
const std::vector<Id>& Initializer::GetAliveBarbarianIDs() const noexcept {
    return lists.barbarians;
}

// Linux XP2 RVA 0x28205f0
const std::vector<Id>& Initializer::GetAliveFreeCityIDs() const noexcept {
    return lists.free;
}

// Linux XP2 RVA 0x20a0d40
const std::vector<Id>& Initializer::GetAliveMinors() const noexcept {
    return lists.minors;
}

// Linux XP2 RVA 0x20b9e20
const std::vector<Id>& Initializer::GetAliveFreeCities() const noexcept {
    return lists.free;
}

// Linux XP2 RVA 0x20b9e30
const std::vector<Id>& Initializer::GetAliveBarbarians() const noexcept {
    return lists.barbarians;
}

// Linux XP2 RVA 0x20e0680
Hash Initializer::GetAliveMinorsCount() const noexcept {
    return static_cast<Hash>(lists.minors.size());
}

// Linux XP2 RVA 0x2cdbbf0
Hash Initializer::GetAliveBarbariansCount() const noexcept {
    return static_cast<Hash>(lists.barbarians.size());
}

// Linux XP2 RVA 0x24273f0
const std::vector<Id>& Initializer::GetWasEverAlive() const noexcept {
    return lists.ever_alive;
}

// Linux XP2 RVA 0x263d5d0
const std::vector<Id>& Initializer::GetWasEverAliveMajors() const noexcept {
    return lists.ever_majors;
}

// Linux XP2 RVA 0x242d200
const std::vector<Id>& Initializer::GetWasEverAliveMinors() const noexcept {
    return lists.ever_minors;
}

// Linux XP2 RVA 0x26a8ed0
const std::vector<Id>& Initializer::GetWasEverAliveIDs() const noexcept {
    return lists.ever_alive;
}

// Linux XP2 RVA 0x2423740
const std::vector<Id>& Initializer::GetWasEverAliveMajorIDs() const noexcept {
    return lists.ever_majors;
}

// Linux XP2 RVA 0x20b9e00
Hash Initializer::GetWasEverAliveCount() const noexcept {
    return static_cast<Hash>(lists.ever_alive.size());
}

// Linux XP2 RVA 0x2118ef0
Hash Initializer::GetWasEverAliveMajorsCount() const noexcept {
    return static_cast<Hash>(lists.ever_majors.size());
}

// Linux XP2 RVA 0x2425460
Hash Initializer::GetWasEverAliveMinorsCount() const noexcept {
    return static_cast<Hash>(lists.ever_minors.size());
}

// Linux XP2 RVA 0x24274a0
const std::map<Id, std::vector<Id>>& Initializer::GetTeamPlayersMap() const noexcept {
    return lists.teams;
}

// Linux XP2 RVA 0x2004680
const Id* Initializer::GetPlayerToIndex() const noexcept {
    return player_to_index.data();
}

// Linux XP2 RVA 0x27aa4e0
const Id* Initializer::GetPlayerToID() const noexcept {
    return player_to_id.data();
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
    const Id index = player_to_index.at(id);
    if (index >= 0) allocation.at(index) = -1;
    instance->Destroy();
    turn_state(id) = {};
    player_to_index.at(id) = -1;
    player_to_id.at(id) = -1;
    if (id < scratch_id) --PlayerCount();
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

namespace c6::found_city {

// Linux XP2 RVA 0x2a5c5b0
const initialization::Player& Player::GetPlayer() const {
    if (!owner) throw std::logic_error("missing city manager owner");
    return *owner;
}

// Linux XP2 RVA 0x20039a0
const Player::List& Player::GetList() const { return cities; }

// Linux XP2 RVA 0x1fcd090
Player::List::const_iterator Player::Begin() const { return cities.begin(); }

// Linux XP2 RVA 0x1fcd0b0
Player::List::const_iterator Player::End() const { return cities.end(); }

// Linux XP2 RVA 0x20a8d10
Player::List::iterator Player::Begin() { return cities.begin(); }

// Linux XP2 RVA 0x20a8d20
Player::List::iterator Player::End() { return cities.end(); }

// Linux XP2 RVA 0x2425490
Hash Player::GetPeakCities() const { return peak; }

// Linux XP2 RVA 0x2a5b0e0
Id Player::GetNumOriginalCapitalsCaptured() const {
    Id count = 0;
    for (const auto& [id, city] : GetList()) {
        if (city.GetOwner() != city_transfer::GetOriginalOwner(city) && city_transfer::IsOriginalCapital(city))
            ++count;
    }
    return count;
}

// Linux XP2 RVA 0x241ff20
void Player::SetCitiesFreshWaterHousingBonus(bool enabled) { fresh_water_housing = enabled; }

// Linux XP2 RVA 0x288c680
bool Player::HasCitiesFreshWaterHousingBonus() const { return fresh_water_housing; }

// Linux XP2 RVA 0x28bcf90
void Player::SetHomeContinent(Id continent) { home_continent = continent; }

// Linux XP2 RVA 0x2a5a1d0
void Player::ChangeExtraStartingPopulationOffHomeContinent(Id delta) {
    if (delta != 0) extra_off_continent = static_cast<Id>(Hash(extra_off_continent) + Hash(delta));
}

// Linux XP2 RVA 0x287ecd0
Id Player::GetExtraStartingPopulationOffHomeContinent() const { return extra_off_continent; }

} // namespace c6::found_city

namespace c6 {
namespace {

// Both unit percentage setters multiply in single precision before converting
// to Q8. The native constructor splits at floor, including for negative values.
std::int32_t change_percent(std::int32_t value, std::int32_t percent) {
    const auto fraction = static_cast<float>(percent) * 0.01f;
    const auto delta = static_cast<std::int64_t>(std::floor(fraction * 256.0f));
    return static_cast<std::int32_t>(value + delta);
}

} // namespace

// Linux XP2 RVA 0x2429640
void PlayerUnitProduction::SetBuildDisabled(std::int32_t index, bool value) {
    build_disabled.at(index) = value;
}

// Linux XP2 RVA 0x242c1e0
void PlayerUnitProduction::SetFavoredProductionYield(PurchaseYield yield) { favored = yield; }

// Linux XP2 RVA 0x242c200
void PlayerUnitProduction::ChangeFavoredProductionYieldModifier(std::int32_t percent) {
    favored_modifier_q8 = change_percent(favored_modifier_q8, percent);
}

// Linux XP2 RVA 0x2ae4310
const initialization::Player& PlayerDistrictProduction::GetPlayer() const {
    if (!owner) throw std::logic_error("missing district manager owner");
    return *owner;
}

// Linux XP2 RVA 0x20bd0a0
const PlayerDistrictProduction::List& PlayerDistrictProduction::GetList() const { return districts; }

// Linux XP2 RVA 0x21433b0
PlayerDistrictProduction::List::const_iterator PlayerDistrictProduction::Begin() const {
    return districts.begin();
}

// Linux XP2 RVA 0x21433c0
PlayerDistrictProduction::List::const_iterator PlayerDistrictProduction::End() const {
    return districts.end();
}

// Linux XP2 RVA 0x2428160
std::uint32_t PlayerDistrictProduction::GetCount() const {
    return static_cast<std::uint32_t>(districts.size());
}

// Linux XP2 RVA 0x2ae2300
void PlayerDistrictProduction::SetDistrictUnlockCivic(std::int32_t district, std::int32_t civic) {
    unlock_civics.emplace_back(district, civic);
}

// Linux XP2 RVA 0x2ae2410
void PlayerDistrictProduction::SetDistrictUnlockTech(std::int32_t district, std::int32_t tech) {
    unlock_techs.emplace_back(district, tech);
}

// Linux XP2 RVA 0x2ae2240
bool PlayerDistrictProduction::HasDistrictUnlockModifiedCivic(std::int32_t district) const {
    for (const auto& [type, civic] : unlock_civics) {
        if (type != district) continue;
        if (has_civic) {
            if (has_civic(civic)) return true;
        } else {
            const auto& player = GetPlayer();
            if (const auto* culture = player.GetCulture();
                culture && culture->HasCivic(player.roster->player.world.cities.grants.civics, civic)) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2ae2350
bool PlayerDistrictProduction::HasDistrictUnlockModifiedTech(std::int32_t district) const {
    for (const auto& [type, tech] : unlock_techs) {
        if (type != district) continue;
        if (has_tech) {
            if (has_tech(tech)) return true;
        } else {
            const auto& player = GetPlayer();
            if (const auto* techs = player.GetTechs();
                techs && techs->HasTech(player.roster->player.world.cities.grants.techs, tech)) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2ae1cd0
void PlayerDistrictProduction::AddDistrictCreateUnit(std::int32_t district, std::int32_t unit) {
    const auto* roster = GetPlayer().roster;
    if (!roster) throw std::logic_error("missing unit definitions for district creation");
    const auto& types = roster->player.world.cities.grants.types;
    creation_units.push_back({district, types.at(unit).hash});
}

// Linux XP2 RVA 0x2ae2fd0
bool DistrictCreationUnit::MatchesRemoval(std::int32_t type) const { return district == type; }

// Linux XP2 RVA 0x2ae1d60
void PlayerDistrictProduction::RemoveDistrictCreateUnit(std::int32_t district) {
    const auto it = std::ranges::find_if(creation_units, [district](const auto& row) {
        return row.MatchesRemoval(district);
    });
    if (it != creation_units.end()) creation_units.erase(it);
}

// Linux XP2 RVA 0x2ae2fe0
bool DistrictCreationUnit::MatchesCreation(std::int32_t type) const { return district == type; }

std::int32_t PlayerDistrictProduction::ResolveCreationUnit(std::uint32_t unit) const {
    if (!owner || !owner->roster) return static_cast<std::int32_t>(unit);
    const auto& grants = owner->roster->player.world.cities.grants;
    const auto* definition = grants.FindUnitDefinition(unit);
    if (!definition) throw std::logic_error("unknown district creation unit");
    return static_cast<std::int32_t>(definition - grants.types.data());
}

} // namespace c6

namespace c6::initialization {

// Linux XP2 RVA 0x20bd020
const GrantPlayer::List& GrantPlayer::GetList() const { return units; }

// Linux XP2 RVA 0x2020c20
GrantPlayer::List::iterator GrantPlayer::Begin() { return units.begin(); }

// Linux XP2 RVA 0x2020c30
GrantPlayer::List::iterator GrantPlayer::End() { return units.end(); }

// Linux XP2 RVA 0x2021450
GrantPlayer::List::const_iterator GrantPlayer::Begin() const { return units.begin(); }

// Linux XP2 RVA 0x2021470
GrantPlayer::List::const_iterator GrantPlayer::End() const { return units.end(); }

// Linux XP2 RVA 0x1fe4ee0
Hash GrantPlayer::GetCount() const { return static_cast<Hash>(units.size()); }

// Linux XP2 RVA 0x24254a0
Hash GrantPlayer::GetPeakUnits() const { return peak_units; }

// Linux XP2 RVA 0x2ba5680
Id GrantPlayer::GetNumUnitsOfType(Id type) const {
    Id count = 0;
    for (auto it = Begin(); it != End(); ++it) {
        if (it->second.GetType() == type) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2ba7290
Hash GrantPlayer::GetUnitIDs(std::vector<Hash>& out) const {
    out.clear();
    if (GetCount() != 0) {
        for (auto it = Begin(); it != End(); ++it) out.push_back(it->second.GetID());
    }
    return static_cast<Hash>(out.size());
}

// Linux XP2 RVA 0x2428830
void GrantPlayer::SetSettlingDisabled(bool value) { no_settling = value; }

// Linux XP2 RVA 0x2d9e7a0
bool GrantPlayer::IsSettlingDisabled() const { return no_settling; }

// Linux XP2 RVA 0x2421000
void GrantPlayer::ChangeEmbarkedMovementModifier(Id delta) {
    embarked_modifier = static_cast<Id>(Hash(embarked_modifier) + Hash(delta));
}

// Linux XP2 RVA 0x2c2c380
Id GrantPlayer::GetEmbarkedMovementModifier() const { return embarked_modifier; }

// Linux XP2 RVA 0x242c6f0
void GrantPlayer::ChangeRockBandAlbumSalesModifier(Id delta) {
    album_sales_modifier = static_cast<Id>(Hash(album_sales_modifier) + Hash(delta));
}

// Linux XP2 RVA 0x2c45830
Id GrantPlayer::GetRockBandAlbumSalesModifier() const { return album_sales_modifier; }

// Linux XP2 RVA 0x242ca60
void GrantPlayer::ChangeUpgradeCostModifier(Id percent) {
    upgrade_cost_q8 = change_percent(upgrade_cost_q8, percent);
}

// Linux XP2 RVA 0x2c496a0
Id GrantPlayer::GetUpgradeCostModifier() const { return upgrade_cost_q8; }

// Linux XP2 RVA 0x2422550
void GrantPlayer::ChangeExtraBuildCharges(Id type, Id delta) {
    if (type < 0 || std::size_t(type) >= extra_build_by_type.size()) return;
    auto& count = extra_build_by_type[type];
    count = std::max(0, static_cast<Id>(Hash(count) + Hash(delta)));
}

// Linux XP2 RVA 0x242ce90
void GrantPlayer::ChangeEnableWallAttackWholeGamePromotionClass(Id promotion_class, Id delta) {
    auto& count = wall_attack_by_class.at(promotion_class);
    count = static_cast<Id>(Hash(count) + Hash(delta));
}

// Linux XP2 RVA 0x2ba4e90
void UnitManager::Initialize(Player& player, const TrainingTraits& traits, const BuildingCosts& era,
                             std::size_t resources, std::size_t classes, FormationUnlock corps,
                             FormationUnlock army) {
    parent = &player;
    archive_id = player.IsParticipant()
        ? NotificationTarget{static_cast<std::int16_t>(player.GetID()), 0x28, 0}.GetBits() : none;
    Reset(traits, era, resources, classes, corps, army);
}

// Linux XP2 RVA 0x2ba5c00
void UnitManager::RecomputeAllCosts() {
    for (std::size_t i = 0; i < training.definitions.size(); ++i) {
        if (!training.creation) throw std::logic_error("missing unit cost inputs");
        training.creation->RecomputeCost(training, static_cast<Id>(i));
        training.player.RecomputeResourceCost(static_cast<Id>(i), training.definitions[i], training.economic);
    }
}

// Linux XP2 RVA 0x293d410
void UnitManager::UpdateTechUnlocks(Hash formation, movement::Reporter& reports) {
    owner.movement.UpdateAttributes(formation, reports);
}

// Linux XP2 RVA 0x2ba8410
void UnitManager::DoTechUpdates(movement::Reporter& reports) {
    if (!owner.GetCount()) return;
    for (auto it = owner.Begin(); it != owner.End(); ++it) {
        auto& member = it->second;
        if (member.operations.IsDelayedDeath()) continue;
        const auto* unit = owner.FindByID(member.GetID());
        if (!unit) continue;
        const auto link = owner.movement.units.at(unit->GetID()).formation;
        if (link && owner.movement.formations.contains(*link)) UpdateTechUnlocks(*link, reports);
    }
}

// Linux XP2 RVA 0x2ae1160
void DistrictManager::Initialize(Player& player, const DistrictTraits& traits, std::size_t features) {
    owner = &player;
    player.districts = this;
    archive_id = player.IsParticipant()
        ? NotificationTarget{static_cast<std::int16_t>(player.GetID()), 0x19, 0}.GetBits() : none;
    Reset(traits, features);
}

// Linux XP2 RVA 0x2ae0da0
void DistrictManager::SetCanEverZone(const DistrictTraits& traits) {
    replacements.assign(definitions.size(), -1);
    build_districts = replacements;
    if (!traits.civilization && !traits.leader) return;
    if (traits.rows.size() != definitions.size()) throw std::invalid_argument("district trait row count");
    const auto owns = [&](Id trait) {
        return (traits.civilization && std::ranges::find(*traits.civilization, trait) != traits.civilization->end()) ||
               (traits.leader && std::ranges::find(*traits.leader, trait) != traits.leader->end());
    };
    for (std::size_t i = 0; i < definitions.size(); ++i) {
        if (replacements[i] != -1) continue;
        const auto type = static_cast<Id>(i);
        replacements[i] = type;
        const auto& row = traits.rows[i];
        bool allowed = true;
        if (row.trait != -1) {
            allowed = owns(row.trait);
            if (allowed) {
                for (Id base : row.replaces) replacements.at(base) = type;
            }
        }
        // Exclusion applies to the unique entry after its aliases have been installed.
        for (Id exclusion : row.exclusions) {
            if (exclusion != -1 && owns(exclusion)) allowed = false;
        }
        if (!allowed) replacements[i] = -1;
    }
}

// Linux XP2 RVA 0x2ae0b30
void DistrictManager::Reset(const DistrictTraits& traits, std::size_t features) {
    Clear();
    free_buildings = non_specialty_envoys = 0;
    creation_yields.clear();
    creation_units.clear();
    ability_grants.clear();
    SetCanEverZone(traits);
    costs.assign(definitions.size(), 0);
    free_building_exceptions.assign(definitions.size(), 0);
    district_envoys.assign(definitions.size(), 0);
    no_adjacent_city.assign(definitions.size(), 0);
    required_features.assign(features, 0);
    for (std::size_t i = 0; i < definitions.size(); ++i) costs[i] = definitions[i].cost;
    unlock_techs.clear();
    unlock_civics.clear();
}

// Linux XP2 RVA 0x2ae0a90
void DistrictManager::Uninitialize() {
    archive_id = none;
    Clear();
    costs.clear();
    creation_yields.clear();
    creation_units.clear();
    ability_grants.clear();
    unlock_techs.clear();
    unlock_civics.clear();
}

} // namespace c6::initialization

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>
// XP2 pending 0x2247800
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x2247800";
}
// XP2 pending 0x2247810
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::~DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x2247810";
}
// XP2 pending 0x22a6790
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::clear() {
    throw "TODO: reconstruct 0x22a6790";
}
// XP2 pending 0x231a160
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::reserve(uint32_t count) {
    throw "TODO: reconstruct 0x231a160";
}
// XP2 pending 0x231a1a0
void GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::push_back(GameCore::Definition::Yield * value) {
    throw "TODO: reconstruct 0x231a1a0";
}
// XP2 pending 0x231f470
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::begin() {
    throw "TODO: reconstruct 0x231f470";
}
// XP2 pending 0x2003a20
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::begin() const {
    throw "TODO: reconstruct 0x2003a20";
}
// XP2 pending 0x231f480
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::end() {
    throw "TODO: reconstruct 0x231f480";
}
// XP2 pending 0x2003a30
GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::const_iterator GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::end() const {
    throw "TODO: reconstruct 0x2003a30";
}
// XP2 pending 0x1fe47a0
const GameCore::Definition::Yield * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::At(uint32_t index) const {
    throw "TODO: reconstruct 0x1fe47a0";
}
// XP2 pending 0x21100d0
const GameCore::Definition::Yield * GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::AtRow(int32_t rowid) const {
    throw "TODO: reconstruct 0x21100d0";
}
// XP2 pending 0x1fe8430
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::size() const {
    throw "TODO: reconstruct 0x1fe8430";
}
// XP2 pending 0x1fe2360
uint32_t GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const {
    throw "TODO: reconstruct 0x1fe2360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Cities
// XP2 pending 0x2a58540
GameCore::Player::Cities::Cities(GameCore::Player::Instance * pPlayer) {
    throw "TODO: reconstruct 0x2a58540";
}
// XP2 pending 0x2a589c0
GameCore::Player::Cities::~Cities() {
    throw "TODO: reconstruct 0x2a589c0";
}
// XP2 pending 0x2a59720
GameCore::City::Instance * GameCore::Player::Cities::Create(const GameCore::City::InitializationParameters & kParameters, int iX, int iY, const GameCore::City::Placement::Parameters * pkPlacement) {
    throw "TODO: reconstruct 0x2a59720";
}
// XP2 pending 0x2a59fd0
uint GameCore::Player::Cities::GetAICitiesCaptured(bool neverHuman) const {
    throw "TODO: reconstruct 0x2a59fd0";
}
// XP2 pending 0x1fe2870
RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator GameCore::Player::Cities::begin() const {
    throw "TODO: reconstruct 0x1fe2870";
}
// XP2 pending 0x1fe2880
RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator GameCore::Player::Cities::end() const {
    throw "TODO: reconstruct 0x1fe2880";
}
// XP2 pending 0x20a8cc0
RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator GameCore::Player::Cities::begin() {
    throw "TODO: reconstruct 0x20a8cc0";
}
// XP2 pending 0x20a8cd0
RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator GameCore::Player::Cities::end() {
    throw "TODO: reconstruct 0x20a8cd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Manager::AIPlayerComponentEntry
// XP2 pending 0x2b53860
GameCore::Player::Manager::AIPlayerComponentEntry::AIPlayerComponentEntry() {
    throw "TODO: reconstruct 0x2b53860";
}
// XP2 pending 0x2b53880
GameCore::Player::Manager::AIPlayerComponentEntry::~AIPlayerComponentEntry() {
    throw "TODO: reconstruct 0x2b53880";
}
// XP2 pending 0x2b54c30
GameCore::Player::Manager::AIPlayerComponentEntry::AIPlayerComponentEntry(GameCore::Player::Manager::AIPlayerComponentEntry &&) {
    throw "TODO: reconstruct 0x2b54c30";
}
// XP2 pending 0x2b54e60
GameCore::Player::Manager::AIPlayerComponentEntry::AIPlayerComponentEntry(const GameCore::Player::Manager::AIPlayerComponentEntry &) {
    throw "TODO: reconstruct 0x2b54e60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Manager::PlayerComponentEntry
// XP2 pending 0x2b537e0
GameCore::Player::Manager::PlayerComponentEntry::PlayerComponentEntry() {
    throw "TODO: reconstruct 0x2b537e0";
}
// XP2 pending 0x2b53800
GameCore::Player::Manager::PlayerComponentEntry::~PlayerComponentEntry() {
    throw "TODO: reconstruct 0x2b53800";
}
// XP2 pending 0x2b54770
GameCore::Player::Manager::PlayerComponentEntry::PlayerComponentEntry(GameCore::Player::Manager::PlayerComponentEntry &&) {
    throw "TODO: reconstruct 0x2b54770";
}
// XP2 pending 0x2b549a0
GameCore::Player::Manager::PlayerComponentEntry::PlayerComponentEntry(const GameCore::Player::Manager::PlayerComponentEntry &) {
    throw "TODO: reconstruct 0x2b549a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Units
// XP2 pending 0x2ba52c0
GameCore::Unit::Instance * GameCore::Player::Units::Create(const GameCore::Unit::InitializationParameters & kParameters, const GameCore::Unit::Placement::Parameters & kPlacement) {
    throw "TODO: reconstruct 0x2ba52c0";
}
// XP2 pending 0x2ba5720
int GameCore::Player::Units::GetNumUnitsOfPromotionClass(const char * promotionClass) const {
    throw "TODO: reconstruct 0x2ba5720";
}
// XP2 pending 0x2421ea0
void GameCore::Player::Units::ChangeFreePass(GameCore::UnitTypes eBuildUnit) {
    throw "TODO: reconstruct 0x2421ea0";
}
// XP2 pending 0x2ba5890
void GameCore::Player::Units::RemoveFreePass(GameCore::UnitTypes eUnit) {
    throw "TODO: reconstruct 0x2ba5890";
}
// XP2 pending 0x2ba5e90
void GameCore::Player::Units::AddEmbarkUnitPass(GameCore::UnitTypes eUnit) {
    throw "TODO: reconstruct 0x2ba5e90";
}
// XP2 pending 0x2ba5ec0
void GameCore::Player::Units::RemoveEmbarkUnitPass(GameCore::UnitTypes eUnit) {
    throw "TODO: reconstruct 0x2ba5ec0";
}
// XP2 pending 0x2ba5fa0
void GameCore::Player::Units::SetBannedProductionYield(GameCore::YieldTypes eNewYield) {
    throw "TODO: reconstruct 0x2ba5fa0";
}
// XP2 pending 0x21d5f00
int GameCore::Player::Units::GetExtraBuildCharges(GameCore::UnitTypes eUnit) const {
    throw "TODO: reconstruct 0x21d5f00";
}
// XP2 pending 0x24282c0
void GameCore::Player::Units::ChangeUpgradeMilitaryFormationOnCityConquestCount(int iChange) {
    throw "TODO: reconstruct 0x24282c0";
}
// XP2 pending 0x242ce60
void GameCore::Player::Units::ChangeEnableWallAttackWholeGame(int iNewValue) {
    throw "TODO: reconstruct 0x242ce60";
}
// XP2 pending 0x2036bb0
RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator GameCore::Player::Units::begin() const {
    throw "TODO: reconstruct 0x2036bb0";
}
// XP2 pending 0x2036bc0
RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::const_iterator GameCore::Player::Units::end() const {
    throw "TODO: reconstruct 0x2036bc0";
}
// XP2 pending 0x1fe4da0
RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator GameCore::Player::Units::begin() {
    throw "TODO: reconstruct 0x1fe4da0";
}
// XP2 pending 0x1fe4db0
RecycledIDContainer<GameCore::Unit::Instance, 8, 16>::iterator GameCore::Player::Units::end() {
    throw "TODO: reconstruct 0x1fe4db0";
}
// XP2 pending 0x2ba84f0
AutoVariableString GameCore::Player::Units::toString() const {
    throw "TODO: reconstruct 0x2ba84f0";
}
#endif // XP2 scaffold
