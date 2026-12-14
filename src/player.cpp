#include "c6/initialization.hpp"
#include "c6/builder.hpp"
#include "c6/appeal.hpp"
#include "c6/improvement_capture.hpp"
#include "c6/improvement_entry.hpp"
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

village::GoodyHut* village_for(const Player& player) {
    const auto* grants = grants_for(player);
    if (!grants || !grants->entry) return nullptr;
    auto& villages = grants->entry->villages;
    const auto owner = player.roster ? player.roster->player.owner : player.GetID();
    return static_cast<Hash>(owner) < villages.size() ? villages[owner] : nullptr;
}
} // namespace

// Linux XP2 RVA 0x2020310
GameCore::AI::Targets* Player::EditTargets() { return external_targets; }

// Linux XP2 RVA 0x263d320
village::GoodyHut* Player::EditGoodyHut() { return village_for(*this); }

// Linux XP2 RVA 0x2b502f0
const village::GoodyHut* Player::GetGoodyHut() const { return village_for(*this); }

// Linux XP2 RVA 0x2428ac0
identity::Player* Player::EditCulturalIdentity() {
    if (!roster) return nullptr;
    auto& world = roster->player.world;
    for (auto* list : {&world.loyalty, &world.inactive}) {
        auto it = std::ranges::find(*list, roster->player.owner, &identity::Player::id);
        if (it != list->end()) return &*it;
    }
    return nullptr;
}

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
        city.EditCitizens().InitializePostLoad(appeal::Instance::Get(world.cities));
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
    if (!active) return nullptr;
    active->influence.parent = this;
    return &active->influence;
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

// Linux XP2 RVA 0x2b4f490
Id PlayerStream::ReadPrefix(std::istream& in, Player& player) const {
    using message_stream::Read;
    if (!player.game) throw std::logic_error("unbound player in archive reader");
    if (initialize_influence_map) initialize_influence_map(player);
    Id version, owner;
    Read(in, version);
    if (version != 47) throw std::invalid_argument("unsupported player version");
    ReadPlayerID(in, owner);
    if (owner != player.id) throw std::invalid_argument("player ID differs from manager entry");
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
    case Kind::governors: return player.EditComponentByIndex(manager->governors_index);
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
            if (auto* envoys = envoys_for(player)) {
                envoys->influence.parent = &player;
                envoys->Initialize(id, static_cast<Hash>(envoys->yield_per_given_token.size()));
            }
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
            if (auto* identity = player.EditCulturalIdentity()) identity->Initialize(player);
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
            if (auto* identity = player.EditCulturalIdentity()) identity->Uninitialize();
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
    if (player.events) player.events->local = {};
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
    if (auto* identity = EditCulturalIdentity()) identity->Reset();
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

// Linux XP2 RVA 0x2a58540
Player::Player(initialization::Player* parent) : owner(parent) {}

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
// GameCore::Player::Cities
// XP2 pending 0x2a589c0
GameCore::Player::Cities::~Cities() {
    /* XP2 assembly
    0x2a589c0: push   rbx
    0x2a589c1: mov    rbx,rdi
    0x2a589c4: lea    rdi,[rbx+0x248]
    0x2a589cb: call   1e856a0 <FAutoVariable<Types::Vector<GameCore::ProjectTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Cities>::~FAutoVariable()@plt>
    0x2a589d0: lea    rdi,[rbx+0x220]
    0x2a589d7: call   1e9b6e0 <FAutoVariable<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Cities>::~FAutoVariable()@plt>
    0x2a589dc: lea    rdi,[rbx+0x1f8]
    0x2a589e3: call   1e9b6e0 <FAutoVariable<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Cities>::~FAutoVariable()@plt>
    0x2a589e8: lea    rdi,[rbx+0x1d0]
    0x2a589ef: call   1efa8d0 <FAutoVariable<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Cities>::~FAutoVariable()@plt>
    0x2a589f4: lea    rdi,[rbx+0x1b8]
    0x2a589fb: call   1f4d7e0 <FAutoVariable<int, GameCore::Player::Cities>::~FAutoVariable()@plt>
    0x2a58a00: lea    rdi,[rbx+0x1a0]
    0x2a58a07: call   1f4d7e0 <FAutoVariable<int, GameCore::Player::Cities>::~FAutoVariable()@plt>
    0x2a58a0c: lea    rdi,[rbx+0x170]
    0x2a58a13: call   1e72130 <FAutoVariable<eastl::vector<eastl::pair<GameCore::BuildingTypes, GameCore::BuildingTypes>, eastl::allocator>, GameCore::Player::Cities>::~FAutoVariable()@plt>
    0x2a58a18: lea    rdi,[rbx+0x148]
    0x2a58a1f: call   1efa8d0 <FAutoVariable<Types::Vector<GameCore::BuildingTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Cities>::~FAutoVariable()@plt>
    0x2a58a24: lea    rdi,[rbx+0x120]
    0x2a58a2b: call   1f0ca80 <FAutoVariable<Types::Vector<GameCore::ContinentTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Cities>::~FAutoVariable()@plt>
    0x2a58a30: lea    rdi,[rbx+0x108]
    0x2a58a37: call   1ee6860 <FAutoVariable<GameCore::ContinentTypes, GameCore::Player::Cities>::~FAutoVariable()@plt>
    0x2a58a3c: lea    rdi,[rbx+0xf8]
    0x2a58a43: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2a58a48: lea    rdi,[rbx+0xa0]
    0x2a58a4f: call   1f75490 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    0x2a58a54: lea    rdi,[rbx+0x98]
    0x2a58a5b: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2a58a60: mov    rdi,rbx
    0x2a58a63: pop    rbx
    0x2a58a64: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    throw "TODO: reconstruct 0x2a589c0";
}
// XP2 pending 0x2a59720
GameCore::City::Instance * GameCore::Player::Cities::Create(const GameCore::City::InitializationParameters & kParameters, int iX, int iY, const GameCore::City::Placement::Parameters * pkPlacement) {
    /* XP2 assembly
    0x2a59720: push   rbp
    0x2a59721: push   r15
    0x2a59723: push   r14
    0x2a59725: push   r12
    0x2a59727: push   rbx
    0x2a59728: sub    rsp,0x10
    0x2a5972c: mov    rbp,r8
    0x2a5972f: mov    r12d,ecx
    0x2a59732: mov    ebx,edx
    0x2a59734: mov    r14,rsi
    0x2a59737: mov    r15,rdi
    0x2a5973a: mov    rdi,rsp
    0x2a5973d: call   1e24240 <GameCore::City::Placement::Parameters::Parameters()@plt>
    0x2a59742: test   rbp,rbp
    0x2a59745: je     2a5974f
    0x2a59747: mov    rax,QWORD PTR [rbp+0x0]
    0x2a5974b: mov    QWORD PTR [rsp],rax
    0x2a5974f: lea    rdi,[rsp+0x8]
    0x2a59754: mov    esi,ebx
    0x2a59756: mov    edx,r12d
    0x2a59759: call   1e00330 <GameCore::PlotCoord::PlotCoord(int, int)@plt>
    0x2a5975e: mov    rax,QWORD PTR [rsp+0x8]
    0x2a59763: mov    QWORD PTR [rsp],rax
    0x2a59767: mov    rdx,rsp
    0x2a5976a: xor    ecx,ecx
    0x2a5976c: mov    rdi,r15
    0x2a5976f: mov    rsi,r14
    0x2a59772: call   1e2a5a0 <GameCore::Player::Cities::Create(GameCore::City::InitializationParameters const&, GameCore::City::Placement::Parameters const&, bool)@plt>
    0x2a59777: add    rsp,0x10
    0x2a5977b: pop    rbx
    0x2a5977c: pop    r12
    0x2a5977e: pop    r14
    0x2a59780: pop    r15
    0x2a59782: pop    rbp
    0x2a59783: ret
    */
    throw "TODO: reconstruct 0x2a59720";
}
// XP2 pending 0x2a59fd0
uint GameCore::Player::Cities::GetAICitiesCaptured(bool neverHuman) const {
    /* XP2 assembly
    0x2a59fd0: push   rbp
    0x2a59fd1: push   r15
    0x2a59fd3: push   r14
    0x2a59fd5: push   r13
    0x2a59fd7: push   r12
    0x2a59fd9: push   rbx
    0x2a59fda: sub    rsp,0x28
    0x2a59fde: mov    DWORD PTR [rsp+0x14],esi
    0x2a59fe2: mov    r15,rdi
    0x2a59fe5: lea    rbx,[rsp+0x20]
    0x2a59fea: mov    rdi,rbx
    0x2a59fed: call   1f01ec0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::const_iterator()@plt>
    0x2a59ff2: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2a59ff7: mov    rdi,rax
    0x2a59ffa: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2a59fff: mov    QWORD PTR [rsp+0x18],rax
    0x2a5a004: mov    rdi,r15
    0x2a5a007: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x2a5a00c: mov    QWORD PTR [rsp+0x8],rax
    0x2a5a011: lea    rsi,[rsp+0x8]
    0x2a5a016: mov    rdi,rbx
    0x2a5a019: call   1eccc60 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2a5a01e: mov    rdi,r15
    0x2a5a021: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x2a5a026: mov    QWORD PTR [rsp+0x8],rax
    0x2a5a02b: lea    rsi,[rsp+0x8]
    0x2a5a030: mov    rdi,rbx
    0x2a5a033: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2a5a038: xor    r12d,r12d
    0x2a5a03b: test   al,al
    0x2a5a03d: je     2a5a10a
    0x2a5a043: xor    r12d,r12d
    0x2a5a046: lea    rbp,[rsp+0x20]
    0x2a5a04b: lea    r13,[rsp+0x8]
    0x2a5a050: mov    rdi,rbp
    0x2a5a053: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2a5a058: mov    rbx,rax
    0x2a5a05b: mov    rdi,rbx
    0x2a5a05e: call   1f5df80 <GameCore::City::CInstance::IsDelayedDeath() const@plt>
    0x2a5a063: test   al,al
    0x2a5a065: jne    2a5a0e0
    0x2a5a067: mov    rdi,rbx
    0x2a5a06a: call   1f5db80 <GameCore::City::IInstance::GetOriginalOwner() const@plt>
    0x2a5a06f: mov    r14d,eax
    0x2a5a072: cmp    r14d,0xffffffff
    0x2a5a076: je     2a5a0e0
    0x2a5a078: mov    rdi,r15
    0x2a5a07b: call   1f17980 <GameCore::Player::Cities::GetPlayer() const@plt>
    0x2a5a080: mov    rdi,rax
    0x2a5a083: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2a5a088: cmp    r14d,eax
    0x2a5a08b: je     2a5a0e0
    0x2a5a08d: mov    edi,r14d
    0x2a5a090: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2a5a095: mov    rbx,rax
    0x2a5a098: mov    rdi,rbx
    0x2a5a09b: call   1f5f8e0 <GameCore::Player::Instance::IsAI() const@plt>
    0x2a5a0a0: test   al,al
    0x2a5a0a2: je     2a5a0e0
    0x2a5a0a4: mov    rdi,rbx
    0x2a5a0a7: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2a5a0ac: test   al,al
    0x2a5a0ae: je     2a5a0e0
    0x2a5a0b0: cmp    BYTE PTR [rsp+0x14],0x0
    0x2a5a0b5: je     2a5a0d6
    0x2a5a0b7: mov    rdi,QWORD PTR [rsp+0x18]
    0x2a5a0bc: mov    esi,r14d
    0x2a5a0bf: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2a5a0c4: mov    rdi,rax
    0x2a5a0c7: call   1fb87c8 <GameCore::Configuration::Player::Instance::GetNickName() const@plt>
    0x2a5a0cc: test   rax,rax
    0x2a5a0cf: je     2a5a0d6
    0x2a5a0d1: cmp    BYTE PTR [rax],0x0
    0x2a5a0d4: jne    2a5a0e0
    0x2a5a0d6: add    r12d,0x1
    0x2a5a0da: nop    WORD PTR [rax+rax*1+0x0]
    0x2a5a0e0: xor    esi,esi
    0x2a5a0e2: mov    rdi,rbp
    0x2a5a0e5: call   1f604b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++(int)@plt>
    0x2a5a0ea: mov    rdi,r15
    0x2a5a0ed: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x2a5a0f2: mov    QWORD PTR [rsp+0x8],rax
    0x2a5a0f7: mov    rdi,rbp
    0x2a5a0fa: mov    rsi,r13
    0x2a5a0fd: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2a5a102: test   al,al
    0x2a5a104: jne    2a5a050
    0x2a5a10a: mov    eax,r12d
    0x2a5a10d: add    rsp,0x28
    0x2a5a111: pop    rbx
    0x2a5a112: pop    r12
    0x2a5a114: pop    r13
    0x2a5a116: pop    r14
    0x2a5a118: pop    r15
    0x2a5a11a: pop    rbp
    0x2a5a11b: ret
    */
    throw "TODO: reconstruct 0x2a59fd0";
}
// XP2 pending 0x1fe2870
RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator GameCore::Player::Cities::begin() const {
    /* XP2 assembly
    0x1fe2870: add    rdi,0xa0
    0x1fe2877: jmp    1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    */
    throw "TODO: reconstruct 0x1fe2870";
}
// XP2 pending 0x1fe2880
RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator GameCore::Player::Cities::end() const {
    /* XP2 assembly
    0x1fe2880: add    rdi,0xa0
    0x1fe2887: jmp    1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    */
    throw "TODO: reconstruct 0x1fe2880";
}
// XP2 pending 0x20a8cc0
RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator GameCore::Player::Cities::begin() {
    /* XP2 assembly
    0x20a8cc0: add    rdi,0xa0
    0x20a8cc7: jmp    1e46430 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin()@plt>
    */
    throw "TODO: reconstruct 0x20a8cc0";
}
// XP2 pending 0x20a8cd0
RecycledIDContainer<GameCore::City::Instance, 8, 16>::iterator GameCore::Player::Cities::end() {
    /* XP2 assembly
    0x20a8cd0: add    rdi,0xa0
    0x20a8cd7: jmp    1f23e70 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end()@plt>
    */
    throw "TODO: reconstruct 0x20a8cd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Manager::AIPlayerComponentEntry
// XP2 pending 0x2b53860
GameCore::Player::Manager::AIPlayerComponentEntry::AIPlayerComponentEntry() {
    /* XP2 assembly
    0x2b53860: push   rbx
    0x2b53861: mov    rbx,rdi
    0x2b53864: lea    rdi,[rbx+0x8]
    0x2b53868: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2b5386d: mov    QWORD PTR [rbx+0x30],0x0
    0x2b53875: pop    rbx
    0x2b53876: ret
    */
    throw "TODO: reconstruct 0x2b53860";
}
// XP2 pending 0x2b53880
GameCore::Player::Manager::AIPlayerComponentEntry::~AIPlayerComponentEntry() {
    /* XP2 assembly
    0x2b53880: push   rbx
    0x2b53881: mov    rbx,rdi
    0x2b53884: lea    rdi,[rbx+0x10]
    0x2b53888: call   1e98640 <std::__1::function<GameCore::AI::PlayerComponent* ()>::~function()@plt>
    0x2b5388d: add    rbx,0x8
    0x2b53891: mov    rdi,rbx
    0x2b53894: pop    rbx
    0x2b53895: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2b53880";
}
// XP2 pending 0x2b54c30
GameCore::Player::Manager::AIPlayerComponentEntry::AIPlayerComponentEntry(GameCore::Player::Manager::AIPlayerComponentEntry &&) {
    /* XP2 assembly
    0x2b54c30: push   r14
    0x2b54c32: push   rbx
    0x2b54c33: push   rax
    0x2b54c34: mov    r14,rsi
    0x2b54c37: mov    rbx,rdi
    0x2b54c3a: mov    eax,DWORD PTR [r14]
    0x2b54c3d: mov    DWORD PTR [rbx],eax
    0x2b54c3f: lea    rdi,[rbx+0x8]
    0x2b54c43: lea    rsi,[r14+0x8]
    0x2b54c47: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2b54c4c: add    rbx,0x10
    0x2b54c50: add    r14,0x10
    0x2b54c54: mov    rdi,rbx
    0x2b54c57: mov    rsi,r14
    0x2b54c5a: add    rsp,0x8
    0x2b54c5e: pop    rbx
    0x2b54c5f: pop    r14
    0x2b54c61: jmp    1e5b310 <std::__1::function<GameCore::AI::PlayerComponent* ()>::function(std::__1::function<GameCore::AI::PlayerComponent* ()>&&)@plt>
    */
    throw "TODO: reconstruct 0x2b54c30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Manager::PlayerComponentEntry
// XP2 pending 0x2b537e0
GameCore::Player::Manager::PlayerComponentEntry::PlayerComponentEntry() {
    /* XP2 assembly
    0x2b537e0: push   rbx
    0x2b537e1: mov    rbx,rdi
    0x2b537e4: lea    rdi,[rbx+0x8]
    0x2b537e8: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2b537ed: mov    QWORD PTR [rbx+0x30],0x0
    0x2b537f5: pop    rbx
    0x2b537f6: ret
    */
    throw "TODO: reconstruct 0x2b537e0";
}
// XP2 pending 0x2b53800
GameCore::Player::Manager::PlayerComponentEntry::~PlayerComponentEntry() {
    /* XP2 assembly
    0x2b53800: push   rbx
    0x2b53801: mov    rbx,rdi
    0x2b53804: lea    rdi,[rbx+0x10]
    0x2b53808: call   1e90f30 <std::__1::function<GameCore::Player::Component::IInstance* ()>::~function()@plt>
    0x2b5380d: add    rbx,0x8
    0x2b53811: mov    rdi,rbx
    0x2b53814: pop    rbx
    0x2b53815: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x2b53800";
}
// XP2 pending 0x2b54770
GameCore::Player::Manager::PlayerComponentEntry::PlayerComponentEntry(GameCore::Player::Manager::PlayerComponentEntry &&) {
    /* XP2 assembly
    0x2b54770: push   r14
    0x2b54772: push   rbx
    0x2b54773: push   rax
    0x2b54774: mov    r14,rsi
    0x2b54777: mov    rbx,rdi
    0x2b5477a: mov    eax,DWORD PTR [r14]
    0x2b5477d: mov    DWORD PTR [rbx],eax
    0x2b5477f: lea    rdi,[rbx+0x8]
    0x2b54783: lea    rsi,[r14+0x8]
    0x2b54787: call   1ebedb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2b5478c: add    rbx,0x10
    0x2b54790: add    r14,0x10
    0x2b54794: mov    rdi,rbx
    0x2b54797: mov    rsi,r14
    0x2b5479a: add    rsp,0x8
    0x2b5479e: pop    rbx
    0x2b5479f: pop    r14
    0x2b547a1: jmp    1f0c9b0 <std::__1::function<GameCore::Player::Component::IInstance* ()>::function(std::__1::function<GameCore::Player::Component::IInstance* ()>&&)@plt>
    */
    throw "TODO: reconstruct 0x2b54770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Manager
// XP2 pending 0x2b52e00
const char * GameCore::Player::Manager::GetCivilizationName(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2b52e00: push   r15
    0x2b52e02: push   r14
    0x2b52e04: push   rbx
    0x2b52e05: mov    ebx,esi
    0x2b52e07: call   1f59220 <GameCore::Player::Manager::IsValid(GameCore::PlayerTypes) const@plt>
    0x2b52e0c: test   al,al
    0x2b52e0e: je     2b52e56
    0x2b52e10: call   1e050a0 <GameCore::Context::Globals::GetContext()@plt>
    0x2b52e15: mov    rdi,rax
    0x2b52e18: call   1f72e20 <GameCore::Context::Instance::GetConfiguration()@plt>
    0x2b52e1d: mov    r14,rax
    0x2b52e20: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x2b52e25: mov    r15,rax
    0x2b52e28: mov    rdi,r14
    0x2b52e2b: mov    esi,ebx
    0x2b52e2d: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2b52e32: mov    rdi,rax
    0x2b52e35: call   1fb8e88 <GameCore::Configuration::Player::Instance::GetCivilizationTypeID() const@plt>
    0x2b52e3a: mov    rdi,r15
    0x2b52e3d: mov    esi,eax
    0x2b52e3f: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x2b52e44: test   rax,rax
    0x2b52e47: je     2b52e56
    0x2b52e49: mov    rdi,rax
    0x2b52e4c: pop    rbx
    0x2b52e4d: pop    r14
    0x2b52e4f: pop    r15
    0x2b52e51: jmp    1f1ca90 <GameCore::Definition::Civilization::GetTypeName() const@plt>
    0x2b52e56: lea    rax,[rip+0x412fe7]        # 2f65e44 <Serialization::CurrentVersion+0xdc>
    0x2b52e5d: pop    rbx
    0x2b52e5e: pop    r14
    0x2b52e60: pop    r15
    0x2b52e62: ret
    */
    throw "TODO: reconstruct 0x2b52e00";
}
// XP2 pending 0x2667930
GameCore::PlayerTypes GameCore::Player::Manager::GetLocalObserver() const {
    /* XP2 assembly
    0x2667930: mov    eax,DWORD PTR [rdi+0x1c6c]
    0x2667936: ret
    */
    throw "TODO: reconstruct 0x2667930";
}
// XP2 pending 0x2667940
bool GameCore::Player::Manager::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2667940: mov    eax,DWORD PTR [rdi+0x1c6c]
    0x2667946: cmp    eax,esi
    0x2667948: sete   cl
    0x266794b: cmp    eax,0x3e8
    0x2667950: sete   al
    0x2667953: or     al,cl
    0x2667955: ret
    */
    throw "TODO: reconstruct 0x2667940";
}
// XP2 pending 0x2b52d80
void GameCore::Player::Manager::InitializeLocalObserver(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2b52d80: mov    DWORD PTR [rdi+0x1c6c],esi
    0x2b52d86: ret
    */
    throw "TODO: reconstruct 0x2b52d80";
}
// XP2 pending 0x2b52b80
void GameCore::Player::Manager::SetAsObserver(GameCore::PlayerTypes ePlayer) {
    /* XP2 assembly
    0x2b52b80: push   rbp
    0x2b52b81: push   rbx
    0x2b52b82: push   rax
    0x2b52b83: mov    ebp,esi
    0x2b52b85: mov    rbx,rdi
    0x2b52b88: call   1e89020 <GameCore::Player::Manager::IsAlive(GameCore::PlayerTypes) const@plt>
    0x2b52b8d: test   al,al
    0x2b52b8f: jne    2b52c1d
    0x2b52b95: mov    rdi,rbx
    0x2b52b98: mov    esi,ebp
    0x2b52b9a: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2b52b9f: mov    rdi,rax
    0x2b52ba2: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2b52ba7: test   al,al
    0x2b52ba9: je     2b52c1d
    0x2b52bab: call   1f4b360 <GameCore::Context::Globals::EditConfiguration()@plt>
    0x2b52bb0: mov    rdi,rax
    0x2b52bb3: mov    esi,ebp
    0x2b52bb5: call   1f4ed70 <GameCore::Configuration::Game::Instance::EditPlayerConfiguration(unsigned int)@plt>
    0x2b52bba: mov    esi,0x4
    0x2b52bbf: mov    rdi,rax
    0x2b52bc2: call   1fb29c0 <GameCore::Configuration::Player::Instance::SetSlotStatus(GameCore::SlotStatus)@plt>
    0x2b52bc7: mov    rax,QWORD PTR [rip+0xfcc7f2]        # 3b1f3c0 <GameCore::Configuration::Player::Key_SlotStatus-0xe5a50>
    0x2b52bce: mov    edx,DWORD PTR [rax]
    0x2b52bd0: mov    rdi,rsp
    0x2b52bd3: mov    esi,0x6d134254
    0x2b52bd8: call   1f082f0 <GameCore::Reporting::ConfigurationEvent::Type::Type(unsigned int, unsigned int)@plt>
    0x2b52bdd: call   1dfedc0 <GameCore::Context::Globals::EditContext()@plt>
    0x2b52be2: mov    rdi,rax
    0x2b52be5: call   1f000b0 <GameCore::Context::Instance::EditConfiguration()@plt>
    0x2b52bea: mov    rdi,rax
    0x2b52bed: call   1e64430 <GameCore::Configuration::Game::Instance::EditRootValues()@plt>
    0x2b52bf2: mov    rdi,QWORD PTR [rsp]
    0x2b52bf6: mov    esi,ebp
    0x2b52bf8: mov    rdx,rax
    0x2b52bfb: call   1f336a0 <GameCore::Reporting::ConfigurationEvent::Send(GameCore::Reporting::ConfigurationEvent::Type, GameCore::PlayerTypes, Data::TypedVariantMap&)@plt>
    0x2b52c00: mov    edi,ebp
    0x2b52c02: call   1e8ac60 <GameCore::Player::Processor::PlayerTypeChanged(GameCore::PlayerTypes)@plt>
    0x2b52c07: call   1e2cd20 <GameCore::Context::Globals::GetLocalPlayer()@plt>
    0x2b52c0c: cmp    eax,ebp
    0x2b52c0e: jne    2b52c1d
    0x2b52c10: mov    esi,0x3e8
    0x2b52c15: mov    rdi,rbx
    0x2b52c18: call   1e93490 <GameCore::Player::Manager::SetLocalObserverTo(GameCore::PlayerTypes)@plt>
    0x2b52c1d: add    rsp,0x8
    0x2b52c21: pop    rbx
    0x2b52c22: pop    rbp
    0x2b52c23: ret
    */
    throw "TODO: reconstruct 0x2b52b80";
}
// XP2 pending 0x2b52f60
const GameCore::Player::PropertyValue & GameCore::Player::Manager::GetProperty(GameCore::PlayerTypes ePlayer, GameCore::Player::PropertyKey kKey) const {
    /* XP2 assembly
    0x2b52f60: push   rax
    0x2b52f61: call   1f63da0 <GameCore::Player::Manager::FindProperty(GameCore::PlayerTypes, unsigned int) const@plt>
    0x2b52f66: test   rax,rax
    0x2b52f69: jne    2b52f72
    0x2b52f6b: mov    rax,QWORD PTR [rip+0xfb78ee]        # 3b0a860 <GameCore::Player::ms_kEmptyValue-0xfb828>
    0x2b52f72: pop    rcx
    0x2b52f73: ret
    */
    throw "TODO: reconstruct 0x2b52f60";
}
// XP2 pending 0x2b52f80
const GameCore::Player::PropertyValue & GameCore::Player::Manager::GetProperty(GameCore::PlayerTypes ePlayer, GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const {
    /* XP2 assembly
    0x2b52f80: push   rax
    0x2b52f81: call   1f41d20 <GameCore::Player::Manager::FindProperty(GameCore::PlayerTypes, unsigned int, unsigned int) const@plt>
    0x2b52f86: test   rax,rax
    0x2b52f89: jne    2b52f92
    0x2b52f8b: mov    rax,QWORD PTR [rip+0xfb78ce]        # 3b0a860 <GameCore::Player::ms_kEmptyValue-0xfb828>
    0x2b52f92: pop    rcx
    0x2b52f93: ret
    */
    throw "TODO: reconstruct 0x2b52f80";
}
// XP2 pending 0x2b52fa0
const GameCore::Player::PropertyValue & GameCore::Player::Manager::GetDefaultProperty(GameCore::Player::PropertyKey kKey) const {
    /* XP2 assembly
    0x2b52fa0: push   rax
    0x2b52fa1: call   1e3f940 <GameCore::Player::Manager::FindDefaultProperty(unsigned int) const@plt>
    0x2b52fa6: test   rax,rax
    0x2b52fa9: jne    2b52fb2
    0x2b52fab: mov    rax,QWORD PTR [rip+0xfb78ae]        # 3b0a860 <GameCore::Player::ms_kEmptyValue-0xfb828>
    0x2b52fb2: pop    rcx
    0x2b52fb3: ret
    */
    throw "TODO: reconstruct 0x2b52fa0";
}
// XP2 pending 0x2b52fc0
const GameCore::Player::PropertyValue & GameCore::Player::Manager::GetDefaultProperty(GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const {
    /* XP2 assembly
    0x2b52fc0: push   rax
    0x2b52fc1: call   1f16550 <GameCore::Player::Manager::FindDefaultProperty(unsigned int, unsigned int) const@plt>
    0x2b52fc6: test   rax,rax
    0x2b52fc9: jne    2b52fd2
    0x2b52fcb: mov    rax,QWORD PTR [rip+0xfb788e]        # 3b0a860 <GameCore::Player::ms_kEmptyValue-0xfb828>
    0x2b52fd2: pop    rcx
    0x2b52fd3: ret
    */
    throw "TODO: reconstruct 0x2b52fc0";
}
// XP2 pending 0x2b52ec0
const GameCore::Player::PropertyValue * GameCore::Player::Manager::FindProperty(GameCore::PlayerTypes ePlayer, GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const {
    /* XP2 assembly
    0x2b52ec0: push   rbp
    0x2b52ec1: push   r14
    0x2b52ec3: push   rbx
    0x2b52ec4: mov    r14d,ecx
    0x2b52ec7: mov    ebp,edx
    0x2b52ec9: mov    rbx,rdi
    0x2b52ecc: call   1ed3bb0 <GameCore::Player::Manager::GetValidPlayer(GameCore::PlayerTypes) const@plt>
    0x2b52ed1: test   rax,rax
    0x2b52ed4: je     2b52f0e
    0x2b52ed6: mov    rdi,rax
    0x2b52ed9: call   1f53670 <GameCore::Player::Instance::GetDynamicProperties() const@plt>
    0x2b52ede: mov    rcx,QWORD PTR [rax]
    0x2b52ee1: mov    rdi,rax
    0x2b52ee4: mov    esi,ebp
    0x2b52ee6: call   QWORD PTR [rcx+0x60]
    0x2b52ee9: test   rax,rax
    0x2b52eec: je     2b52f0e
    0x2b52eee: mov    rdi,rax
    0x2b52ef1: call   1ec2200 <Data::TypedVariant::operator Data::TypedVariantKeyedContainer const*() const@plt>
    0x2b52ef6: test   rax,rax
    0x2b52ef9: je     2b52f0e
    0x2b52efb: mov    rcx,QWORD PTR [rax]
    0x2b52efe: mov    rcx,QWORD PTR [rcx+0x60]
    0x2b52f02: mov    rdi,rax
    0x2b52f05: mov    esi,r14d
    0x2b52f08: pop    rbx
    0x2b52f09: pop    r14
    0x2b52f0b: pop    rbp
    0x2b52f0c: jmp    rcx
    0x2b52f0e: mov    rdi,rbx
    0x2b52f11: mov    esi,ebp
    0x2b52f13: mov    edx,r14d
    0x2b52f16: pop    rbx
    0x2b52f17: pop    r14
    0x2b52f19: pop    rbp
    0x2b52f1a: jmp    1f16550 <GameCore::Player::Manager::FindDefaultProperty(unsigned int, unsigned int) const@plt>
    */
    throw "TODO: reconstruct 0x2b52ec0";
}
// XP2 pending 0x2b52f20
const GameCore::Player::PropertyValue * GameCore::Player::Manager::FindDefaultProperty(GameCore::Player::PropertyKey kSection, GameCore::Player::PropertyKey kKey) const {
    /* XP2 assembly
    0x2b52f20: push   rbx
    0x2b52f21: mov    ebx,edx
    0x2b52f23: add    rdi,0x1ca0
    0x2b52f2a: call   1ee0320 <Data::TypedVariantMap::FindVariant(unsigned int) const@plt>
    0x2b52f2f: test   rax,rax
    0x2b52f32: je     2b52f50
    0x2b52f34: mov    rdi,rax
    0x2b52f37: call   1ec2200 <Data::TypedVariant::operator Data::TypedVariantKeyedContainer const*() const@plt>
    0x2b52f3c: test   rax,rax
    0x2b52f3f: je     2b52f50
    0x2b52f41: mov    rcx,QWORD PTR [rax]
    0x2b52f44: mov    rcx,QWORD PTR [rcx+0x60]
    0x2b52f48: mov    rdi,rax
    0x2b52f4b: mov    esi,ebx
    0x2b52f4d: pop    rbx
    0x2b52f4e: jmp    rcx
    0x2b52f50: xor    eax,eax
    0x2b52f52: pop    rbx
    0x2b52f53: ret
    */
    throw "TODO: reconstruct 0x2b52f20";
}
// XP2 pending 0x2b52fe0
GameCore::Player::Manager::PropertyMap & GameCore::Player::Manager::EditDefaultProperties() {
    /* XP2 assembly
    0x2b52fe0: lea    rax,[rdi+0x1ca0]
    0x2b52fe7: ret
    */
    throw "TODO: reconstruct 0x2b52fe0";
}
#endif // XP2 scaffold
