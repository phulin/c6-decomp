#include "GameCore/Player/Diplomacy.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/SkipTurn.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/City/Culture.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::Diplomacy {
namespace {

Int add(Int a, Int b) { return Int(Id(a) + Id(b)); }
Int product(Int a, Int b) { return Int(Id(a) * Id(b)); }
Int percent(Int a, Int b) { return product(a, b) / 100; }

enum Source : Int {
    liberation = 1, initiated, received, surprise, liberation_war, territorial, captured, protectorate
};

void parse_source(std::string_view name, Int& source) {
    static constexpr std::string_view names[] = {
        "LIBERATION", "WAR_DECLARATION_INITIATED", "WAR_DECLARATION_RECEIVED", "SURPRISE_WAR_INITIATED",
        "LIBERATION_WAR_INITIATED", "TERRITORIAL_EXPANSION_WAR_INITIATED", "CITY_CAPTURED",
        "PROTECTORATE_WAR_INITIATED"
    };
    for (Int i = 0; i < 8; ++i) if (name == names[i]) source = i + 1;
}

bool active(const GameCore::Player::Diplomacy& p, Int source, Int duration, Int turn) {
    if (source < 1 || source > 8) return false;
    const Int start = p.source_turn[source];
    return start > 0 && add(start, duration) >= turn;
}

} // namespace

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2aaf2a0
Simulation::Diplomacy::Int Diplomacy::GetCurrentDiplomaticYieldModifier(Simulation::Diplomacy::Int yield, Simulation::Diplomacy::Int turn) const {
    Simulation::Diplomacy::Int total = 0, best = 0;
    for (const auto& row : yield_modifiers) {
        if (row.yield != yield || !Simulation::Diplomacy::active(*this, row.source, row.turns, turn)) continue;
        if (row.stack) total = Simulation::Diplomacy::add(total, row.amount);
        else best = std::max(best, row.amount);
    }
    return Simulation::Diplomacy::add(total, best);
}

// Linux XP2 RVA 0x2aaf400
void Diplomacy::AddDiplomaticYieldModifier(Simulation::Diplomacy::Int source, Simulation::Diplomacy::Int turns, Simulation::Diplomacy::Int yield, Simulation::Diplomacy::Int amount, bool stack) {
    yield_modifiers.push_back({source, turns, yield, amount, stack});
}

// Linux XP2 RVA 0x2aaf440
void Diplomacy::RemoveDiplomaticYieldModifier(Simulation::Diplomacy::Int source, Simulation::Diplomacy::Int turns, Simulation::Diplomacy::Int yield, Simulation::Diplomacy::Int amount, bool stack) {
    std::erase(yield_modifiers, Simulation::Diplomacy::DiplomaticYieldModifier{source, turns, yield, amount, stack});
}

// Linux XP2 RVA 0x2aaf540
Simulation::Diplomacy::Int Diplomacy::GetCurrentDiplomaticMovementModifier(Simulation::Diplomacy::Int turn) const {
    Simulation::Diplomacy::Int total = 0;
    for (const auto& row : movement_modifiers)
        if (row.source != Simulation::Diplomacy::captured && Simulation::Diplomacy::active(*this, row.source, row.turns, turn)) total = Simulation::Diplomacy::add(total, row.amount);
    return total;
}

// Linux XP2 RVA 0x2aaf630
void Diplomacy::AddDiplomaticMovementModifier(Simulation::Diplomacy::Int source, Simulation::Diplomacy::Int turns, Simulation::Diplomacy::Int amount) {
    movement_modifiers.push_back({source, turns, amount});
}

// Linux XP2 RVA 0x2aaf660
Simulation::Diplomacy::Int Diplomacy::GetCurrentDiplomaticCombatModifier(bool religious, Simulation::Diplomacy::Int turn) const {
    Simulation::Diplomacy::Int total = 0;
    for (const auto& row : combat_modifiers)
        if (row.religious == religious && row.source != Simulation::Diplomacy::captured && Simulation::Diplomacy::active(*this, row.source, row.turns, turn))
            total = Simulation::Diplomacy::add(total, row.amount);
    return total;
}

// Linux XP2 RVA 0x2aaf780
void Diplomacy::AddDiplomaticCombatModifier(Simulation::Diplomacy::Int source, Simulation::Diplomacy::Int turns, Simulation::Diplomacy::Int amount, bool religious) {
    combat_modifiers.push_back({source, turns, amount, religious});
}

} // namespace GameCore::Player

namespace Simulation::Diplomacy {

// Linux XP2 RVA 0x2bdbbd0
Int DiplomacyState::GetDiplomaticCombatBonus(const Combat::MeleeUnit* unit, Combat::CombatType type) const {
    if (!unit || unit->owner == -1) return 0;
    return product(contacts.relations.player(unit->owner).GetCurrentDiplomaticCombatModifier(
        type == Combat::CombatType::religious, turn()), 256);
}

void DiplomacyState::BindCombat(Combat::MeleeContext& combat) const {
    combat.bonus = [this, previous = combat.bonus](Combat::Bonus kind, const auto& unit,
                                                   const auto& other, auto type, bool attack) {
        if (kind == Combat::Bonus::diplomatic) return GetDiplomaticCombatBonus(&unit, type);
        return previous ? previous(kind, unit, other, type, attack) : 0;
    };
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2aaf9f0
Simulation::Diplomacy::Int Diplomacy::GetYieldPerDelegation(Simulation::Diplomacy::Int yield) const {
    return yield == -1 ? 0 : per_delegation.at(yield);
}

// Linux XP2 RVA 0x2aafa40
Simulation::Diplomacy::Int Diplomacy::CalculateYieldPerDelegation(Simulation::Diplomacy::Int yield) const {
    const Simulation::Diplomacy::Int rate = GetYieldPerDelegation(yield);
    if (rate <= 0) return 0;
    Simulation::Diplomacy::Int count = 0;
    for (Simulation::Diplomacy::Int other : state->contacts.game.lists.majors)
        if (other != player && state->contacts.relations.player(other).HasDelegationAt(player)) ++count;
    return Simulation::Diplomacy::product(rate, count);
}

// Linux XP2 RVA 0x2aafb30
void Diplomacy::ChangeYieldPerDelegation(Simulation::Diplomacy::Int amount, Simulation::Diplomacy::Int yield) {
    if (yield != -1) per_delegation.at(yield) = amount;
}

// Linux XP2 RVA 0x2aafb80
Simulation::Diplomacy::Int Diplomacy::GetYieldPerEmbassy(Simulation::Diplomacy::Int yield) const {
    return yield == -1 ? 0 : per_embassy.at(yield);
}

// Linux XP2 RVA 0x2aafbd0
Simulation::Diplomacy::Int Diplomacy::CalculateYieldPerEmbassy(Simulation::Diplomacy::Int yield) const {
    const Simulation::Diplomacy::Int rate = GetYieldPerEmbassy(yield);
    if (rate <= 0) return 0;
    Simulation::Diplomacy::Int count = 0;
    for (Simulation::Diplomacy::Int other : state->contacts.game.lists.majors)
        if (other != player && state->contacts.relations.player(other).HasEmbassyAt(player)) ++count;
    return Simulation::Diplomacy::product(rate, count);
}

// Linux XP2 RVA 0x2aafcc0
void Diplomacy::ChangeYieldPerEmbassy(Simulation::Diplomacy::Int amount, Simulation::Diplomacy::Int yield) {
    if (yield != -1) per_embassy.at(yield) = amount;
}

} // namespace GameCore::Player

namespace Simulation::Diplomacy {

// Linux XP2 RVA 0x21f11b0
Int NameToDiplomaticSourceType(Id hash) {
    switch (hash) {
    case 0x20e42219: return 0;
    case 0xc6126fc8: return 1;
    case 0x7196c02e: return 2;
    case 0x78bbc240: return 3;
    case 0x169e89fa: return 4;
    case 0x67e74e9c: return 5;
    case 0x29aa130b: return 6;
    default: return -1;
    }
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2343be0
bool AddDiploVisibility::Initialize(Simulation::Diplomacy::Int amount_q8, Simulation::Diplomacy::Int source_index, const char* source_type) {
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    source = source_index;
    origin = Simulation::Diplomacy::NameToDiplomaticSourceType(GameCore::Utilities::MakeHash(source_type));
    return true;
}

// Linux XP2 RVA 0x2343d10
bool AddDiploVisibility::Apply(GameCore::Player::Diplomacy& p, const Simulation::Contact::Manager& contacts) const {
    p.AddDynamicVisibility(amount, source, origin);
    p.RecheckVisibilityOnAll(contacts);
    return true;
}

// Linux XP2 RVA 0x2343d50
bool AddDiploVisibility::Remove(GameCore::Player::Diplomacy&) const { return false; }

// Linux XP2 RVA 0x2343d60
bool AddDiploVisibility::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23a0b60
bool AddDiploCombatModifier::Initialize(std::string_view name, Simulation::Diplomacy::Int turns_q8, Simulation::Diplomacy::Int amount_q8, bool only) {
    Simulation::Diplomacy::parse_source(name, source);
    turns = Simulation::PlayerEffects::AsInt(turns_q8);
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    religious = only;
    return true;
}

// Linux XP2 RVA 0x23a0e00
bool AddDiploCombatModifier::Apply(GameCore::Player::Diplomacy& p) const {
    p.AddDiplomaticCombatModifier(source, turns, amount, religious);
    return true;
}

// Linux XP2 RVA 0x23a0e30
bool AddDiploCombatModifier::Remove(GameCore::Player::Diplomacy&) const { return false; }

// Linux XP2 RVA 0x23a0e40
bool AddDiploCombatModifier::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23a0e70
bool AddDiploMovementModifier::Initialize(std::string_view name, Simulation::Diplomacy::Int turns_q8, Simulation::Diplomacy::Int amount_q8) {
    Simulation::Diplomacy::parse_source(name, source);
    turns = Simulation::PlayerEffects::AsInt(turns_q8);
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a10e0
bool AddDiploMovementModifier::Apply(GameCore::Player::Diplomacy& p) const {
    p.AddDiplomaticMovementModifier(source, turns, amount);
    return true;
}

// Linux XP2 RVA 0x23a1110
bool AddDiploMovementModifier::Remove(GameCore::Player::Diplomacy&) const { return false; }

// Linux XP2 RVA 0x23a1120
bool AddDiploMovementModifier::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23a1150
bool AddDiploYieldModifier::Initialize(std::string_view name, Simulation::Diplomacy::Int index, Simulation::Diplomacy::Int turns_q8, Simulation::Diplomacy::Int amount_q8, bool stacking) {
    Simulation::Diplomacy::parse_source(name, source);
    yield = index;
    turns = Simulation::PlayerEffects::AsInt(turns_q8);
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    stack = stacking;
    return true;
}

// Linux XP2 RVA 0x23a1430
bool AddDiploYieldModifier::Apply(GameCore::Player::Diplomacy& p) const {
    p.AddDiplomaticYieldModifier(source, turns, yield, amount, stack);
    return true;
}

// Linux XP2 RVA 0x23a1460
bool AddDiploYieldModifier::Remove(GameCore::Player::Diplomacy& p) const {
    p.RemoveDiplomaticYieldModifier(source, turns, yield, amount, stack);
    return true;
}

// Linux XP2 RVA 0x23a1490
bool AddDiploYieldModifier::SupportsRemove() const { return true; }

} // namespace GameEffects::Effects

namespace Simulation::Diplomacy {

Int DiplomacyState::turn() const { return contacts.game.GetCurrentGameTurn(); }
}

namespace GameCore::Player {

Simulation::Diplomacy::Int Diplomacy::current_turn() const { return state->turn(); }

} // namespace GameCore::Player

namespace Simulation::Diplomacy {

bool DiplomacyState::major(Int id) const { return contacts.game.config.slots.at(id).IsMajor(); }

GameCore::City::Instance* DiplomacyState::find(WorkerCityID key) const {
    if (auto* transfers = proposals.world.treaties().transfers) return transfers->Find(key);
    auto* roster = cities.at(key.owner);
    if (!roster) return nullptr;
    const auto it = roster->cities.find(key.id);
    return it == roster->cities.end() ? nullptr : &it->second;
}

void DiplomacyState::Bind() {
    auto& game = contacts.game;
    auto& war = proposals.world;
    auto& treaties = war.treaties();
    game.player_lifecycle.diplomacy = this;
    war.contacts = &contacts;
    war.Bind(contacts.sessions);
    game.GetSignals().diplomacy_war = [this](GameCore::Player::Instance& listener, Int a, Int b, Id type, bool joint) {
        auto& p = contacts.relations.player(listener.GetID());
        if (p.state) p.OnWarDeclared(a, b, type, joint);
    };
    if (!war.declared) war.declared = [&game](Int a, Int b, Id type, bool joint) {
        game.GetSignals().war_declared.Emit(a, b, type, joint);
    };
    treaties.expel = [this](Int a, Int b, Int reason) {
        contacts.relations.player(a).ExpelFromTerritory(b, reason);
    };
    contacts.relations.effects.expel = [this](Int a, Int b) {
        contacts.relations.player(a).ExpelFromTerritory(b, 1);
    };
    if (auto* transfers = treaties.transfers) {
        city_world = &transfers->cities;
        transfers->effects.expel_territory = [this](Int a, Int b, Int reason, std::optional<PlotCoord>) {
            return contacts.relations.player(a).ExpelFromTerritory(b, reason);
        };
        transfers->effects.expel_tile = [this](Int a, Int reason, PlotCoord tile, bool) {
            contacts.relations.player(a).ExpelFromTile(reason, tile);
        };
        for (auto& [id, owner] : transfers->cities.players) cities.at(id) = &owner;
    }
}

void DiplomacyState::BindPlacement(GameCore::Rules::Players::Shared::Instance& placement) const {
    for (auto& [id, row] : placement.players) {
        if (contacts.relations.valid(id)) row.diplomacy = &contacts.relations.player(id);
    }
}

// Linux XP2 RVA 0x2ab4410
PlayerDiploInitParameters::PlayerDiploInitParameters() : scratch(false), serialization(false) {}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2428e40
void Diplomacy::SetWarmongerScalingMultiplier(Simulation::Diplomacy::Int value_q8) { warmonger_scaling_q8 = value_q8; }

// Linux XP2 RVA 0x2a9db60
void Diplomacy::Reset(const Simulation::Diplomacy::PlayerDiploInitParameters& init) {
    visibility.fill(0);
    visibility_source.fill(-1);
    alliance_points.assign(64, 0);
    auto& war = state->proposals.world;
    const bool scratch = player == Simulation::Initialization::Initializer::scratch_id;
    auto& owner = scratch ? state->scratch_war : war.players.at(player);
    owner.banned.assign(war.rules.size(), 0);
    gossip.clear();
    additions.clear();
    promises.clear();
    last_promises.clear();
    incursions.clear();
    yield_modifiers.clear();
    movement_modifiers.clear();
    combat_modifiers.clear();
    action_overrides.clear();
    owner.banned_for.clear();
    enforce_borders = false;
    delegation.fill(false);
    embassy.fill(false);
    friendly_meeting.fill(false);
    open_borders_from.fill(0);
    borders_closed_turn.fill(-1);
    auto* occupation = scratch ? &state->scratch_occupation : nullptr;
    if (!scratch && war.treaties().transfers) occupation = &war.treaties().transfers->diplomacy.at(player);
    if (occupation) {
        occupation->relations = this;
        occupation->liberated.fill(0);
        occupation->razed.fill(0);
        occupation->occupying.fill(false);
    }
    tiles_culture_bombed.fill(0);
    nukes_used_against.fill(0);
    owner.converted_by.fill(false);
    met_era.fill(-1);
    available_casus_belli.fill({});
    for (auto& row : discussions) row.assign(state->discussion_count, false);
    denounced_turn.fill(-1);
    per_delegation.assign(state->yield_count, 0);
    per_embassy.assign(state->yield_count, 0);
    last_deal_turn.fill(0);
    weariness.fill(0);
    warmonger_modifiers.fill(0);
    enemy_weariness = domestic_weariness = overall_weariness = 0;
    joint_experience_range = joint_plunder_multiplier = allied_war_discount = 0;
    max_warmonger_percent = INT32_MAX;
    grievance_generation_modifier = grievance_decay_modifier = 0;
    warmonger_scaling_q8 = 256;
    if (occupation) occupation->SetNoOccupationPenalties(false);
    shared_visibility = grievance_decay_disabled = false;
    favor_per_delegation = favor_per_embassy = 0;
    alliance_culture = alliance_envoys = alliance_pressure = alliance_science = alliance_faith = 0;
    alliance_modifier = trade_modifier = common_enemy_modifier = alliance_research_turns = 0;
    if (auto* visitor = state->tourism.at(player)) visitor->SetAllianceTourismMultiplier(0);
    source_turn.fill(0);
    wars_declared = surprise_wars = 0;
    blackboard.Uninitialize();
    blackboard.Initialize(*this, state->contacts.game.gameplay, init.scratch, init.serialization);
    if (auto* losses = state->city_weariness.at(player)) losses->entries.clear();
    messages.clear();
    blocked_entry.assign(state->unit_count, false);
}

// Linux XP2 RVA 0x2aa0ef0
void Diplomacy::Initialize(Simulation::Diplomacy::Int owner, Simulation::Diplomacy::DiplomacyState& world, const Simulation::Diplomacy::PlayerDiploInitParameters& init) {
    player = owner;
    state = &world;
    manager = &world.contacts.sessions;
    auto& game = world.contacts.game;
    auto& parent = Simulation::Diplomacy::EditPlayer(*this);
    m_pPlayer = &parent;
    archive_id = parent.IsParticipant() ? ComponentID{std::int16_t(owner), 0x18, 0}.GetBits() : UINT32_MAX;
    if (!parent.IsScratch()) {
        if (auto* upkeep = parent.active_upkeep()) upkeep->diplomacy = this;
        if (!world.stats.at(owner)) world.stats[owner] = parent.EditStats();
        if (!world.proposals.congress.contains(owner) && world.proposals.world.game.Valid(owner))
            world.proposals.congress[owner] = world.proposals.world.game.players.at(owner).congress;
        if (auto* transfers = world.proposals.world.treaties().transfers)
            world.cities.at(owner) = &transfers->cities.players[owner];
        auto& s = game.GetSignals();
        for (auto& unsubscribe : subscriptions) unsubscribe();
        subscriptions.clear();
        const auto listen = [this](auto& event, auto callback) {
            subscriptions.push_back(event.Subscribe(std::move(callback)));
        };
        listen(s.players_met, [this](Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int b) { OnPlayersMet(a, b, state->contacts); });
        listen(s.player_destroyed, [this](Simulation::Diplomacy::Int a) { OnPlayerDestroyed(a); });
        listen(s.route_started, [this](Simulation::WorkerCityID a, Simulation::WorkerCityID b) { StartTradeRouteFrom(a, b, state->contacts); });
        listen(s.route_ended, [this](Simulation::WorkerCityID a, Simulation::WorkerCityID b, bool) {
            EndTradeRouteFrom(a.owner, b.owner, state->contacts);
        });
        listen(s.tech_researched, [this](Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int tech) { TechResearched(a, tech); });
        listen(s.civic_culturevated, [this](Simulation::Diplomacy::Int a, Simulation::Diplomacy::Int civic) { CivicCulturevated(a, civic); });
        listen(s.player_turn_start, [this](Simulation::Diplomacy::Int a) { OnPlayerTurnStart(a, current_turn(), state->proposals.world); });
        listen(s.city_built, [this](const auto* city, bool transfer) { OnCityBuilt(*city, transfer); });
        listen(s.nuke_used, [this](Simulation::Diplomacy::Int a, Simulation::PlotCoord p, Simulation::Diplomacy::Int type) { OnNukeUsed(a, p, type); });
        listen(s.city_occupied, [this](Simulation::Diplomacy::Int a, const auto* city) { OnCityOccupied(a, *city); });
        listen(s.last_occupied, [this](Simulation::Diplomacy::Int a, const auto* city) { OnLastCityOccupied(a, *city); });
        listen(s.city_liberated, [this](Simulation::Diplomacy::Int a, const auto* city) { OnCityLiberated(a, *city); });
        listen(s.city_ceded, [this](Simulation::Diplomacy::Int a, const auto* city) { OnCityCeded(a, *city); });
        listen(s.city_razed, [this](Simulation::Diplomacy::Int a, const auto* city) { OnCityRazed(a, *city); });
        listen(s.city_returned, [this](Simulation::Diplomacy::Int a, const auto* city) { OnCityReturned(a, *city); });
        listen(s.player_connected, [this](Simulation::Diplomacy::Int a) { OnPlayerConnected(a); });
        blackboard.Initialize(*this, game.gameplay, init.scratch, init.serialization);
    }
    additions.clear();
    messages.clear();
    Reset(init);
    if (world.report) world.report(0x52e2805c, owner, 1);
}

// Linux XP2 RVA 0x2aa2b80
void Diplomacy::Uninitialize() {
    archive_id = UINT32_MAX;
    for (auto& unsubscribe : subscriptions) unsubscribe();
    subscriptions.clear();
    blackboard.Uninitialize();
    m_pPlayer = nullptr;
    state = nullptr;
}

// Linux XP2 RVA 0x2aa1a50
void Diplomacy::OnPlayerDestroyed(Simulation::Diplomacy::Int other) {
    if (player == other) return;
    auto& war = state->proposals.world;
    war.treaties().SetAtWar(war.game, player, other, -1);
    ClearPromiseData(other);
    ClearLastPromiseData(other);
    ClearIncursionData(other);
}

// Linux XP2 RVA 0x2aa2b20
void Diplomacy::OnPlayerConnected(Simulation::Diplomacy::Int actor) {
    if (actor == player && state->contacts.game.config.slots.at(player).IsHuman()) messages.clear();
}

// Linux XP2 RVA 0x2aa1b90
void Diplomacy::TechResearched(Simulation::Diplomacy::Int actor, Simulation::Diplomacy::Int) {
    if (actor != player) return;
    for (Simulation::Diplomacy::Int other : state->contacts.game.lists.majors)
        if (other != player) RecheckVisibilityOn(other, state->contacts);
}

// Linux XP2 RVA 0x2aa1c40
void Diplomacy::CivicCulturevated(Simulation::Diplomacy::Int actor, Simulation::Diplomacy::Int civic) {
    if (actor != player) return;
    auto& war = state->proposals.world;
    std::size_t matches = 0;
    for (const auto& [hash, rule] : war.rules)
        if (rule.obsolete_civic != -1 && rule.obsolete_civic == civic && rule.no_delegation)
            ++matches;
    for (std::size_t index = 0; index < matches; ++index) {
        for (Simulation::Diplomacy::Int other : state->contacts.game.lists.majors) {
            if (other == player) continue;
            SetHasDelegationAt(other, false, war);
            RecheckVisibilityOn(other, state->contacts);
        }
    }
}

// Linux XP2 RVA 0x2aaa0b0
Simulation::Diplomacy::Int Diplomacy::GetMetEra(Simulation::Diplomacy::Int other, const GameCore::Game::DiplomaticRelations& relations) const {
    return other != player && relations.valid(other) ? met_era.at(other) : -1;
}

// Linux XP2 RVA 0x2aace80
Simulation::Diplomacy::Int Diplomacy::GetNumPlayersMet(const Simulation::Contact::Manager& c) const {
    Simulation::Diplomacy::Int count = 0;
    for (Simulation::Diplomacy::Int other : c.game.lists.alive)
        if (other != player && HasMet(other, c.relations) &&
            c.game.config.slots.at(other).level != Simulation::Initialization::barbarian) ++count;
    return count;
}

// Linux XP2 RVA 0x2aacf30
Simulation::Diplomacy::Int Diplomacy::GetNumMajorsMet(const Simulation::Contact::Manager& c) const {
    Simulation::Diplomacy::Int count = 0;
    for (Simulation::Diplomacy::Int other : c.game.lists.majors)
        if (other != player && HasMet(other, c.relations)) ++count;
    return count;
}

// Linux XP2 RVA 0x2aad3b0
Simulation::Diplomacy::Id Diplomacy::GetNumGossipReports(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type) const {
    const auto row = gossip.find(other);
    if (row == gossip.end()) return 0;
    const auto entry = row->second.find(type);
    return entry == row->second.end() ? 0 : entry->second;
}

// Linux XP2 RVA 0x2aad450
void Diplomacy::IncrementGossipReports(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type) {
    const auto row = gossip.find(other);
    if (row != gossip.end()) ++row->second[type];
}

} // namespace GameCore::Player

namespace Simulation::Diplomacy {

// Linux XP2 RVA 0x27cf1e0
const GameCore::Player::Instance& GetPlayer(const GameCore::Player::Diplomacy& self) {
    const auto& game = self.state->contacts.game;
    return self.player == Initialization::Initializer::scratch_id ? game.scratch_player : game.players.at(self.player);
}

// Linux XP2 RVA 0x2ab6e00
GameCore::Player::Instance& EditPlayer(GameCore::Player::Diplomacy& self) {
    auto& game = self.state->contacts.game;
    return self.player == Initialization::Initializer::scratch_id ? game.scratch_player : game.players.at(self.player);
}

// Linux XP2 RVA 0x2ab7820
void SetLastWarmongerPenalty(GameCore::City::Instance& city, Int player, Int amount) {
    city.last_warmonger_penalty.at(player) = amount;
}

// Linux XP2 RVA 0x2ab7860
Int GetLastWarmongerPenalty(const GameCore::City::Instance& city, Int player) {
    return city.last_warmonger_penalty.at(player);
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2aa1df0
void Diplomacy::OnCityBuilt(const GameCore::City::Instance& city, bool) {
    const Simulation::Diplomacy::Int other = city.key.owner;
    const auto& game = state->contacts.game;
    const auto& relations = state->contacts.relations;
    if (other == player || Simulation::CityTransfer::IsOriginalCapital(city) || relations.IsAtWar(player, other)
        || HasAllied(other, relations) || city.identity.occupied || city.founded != current_turn()) return;
    const auto& regions = state->primary_regions.at(player);
    if (regions.empty() || !state->region) return;
    const Simulation::Diplomacy::Int region = state->region(city);
    if (region == -1 || std::ranges::find(regions, region) == regions.end()) return;
    const auto* roster = state->cities.at(player);
    if (!roster) return;
    for (const auto& [id, own] : roster->cities) {
        if (game.map->GetPlotDistance(city.GetLocation(), own.GetLocation()) > state->incursion_distance) continue;
        AddIncursionData(other, 0xfadf5055, current_turn());
        UpdatePromise(other, 0xfadf5055, state->proposals);
        return;
    }
}

// Linux XP2 RVA 0x2aacbf0
Simulation::Diplomacy::Int Diplomacy::AdjustCityWarmongerBySize(Simulation::Diplomacy::Int amount, const GameCore::City::Instance& city) const {
    const Simulation::Diplomacy::Int population = city.city.GetPopulation();
    if (!state->city_world) throw std::logic_error("city warmonger points require the city manager");
    const Simulation::Diplomacy::Int average = state->city_world->GetGameAverageCitySize();
    if (population >= average) return amount;
    return Simulation::Diplomacy::Int(Simulation::Diplomacy::Id(amount) - Simulation::Diplomacy::Id(Simulation::Diplomacy::product(average - population, amount) / average));
}

// Linux XP2 RVA 0x2aac7b0
Simulation::Diplomacy::Int Diplomacy::ComputeCityWarmongerPoints(const GameCore::City::Instance& city, Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id type, bool raze) const {
    const auto& world = state->proposals.world;
    if (world.players.at(other).free_cities) return 0;
    auto& relations = state->contacts.relations;
    if (type == Simulation::Diplomacy::War::peace) {
        type = Simulation::Diplomacy::Id(relations.GetWarType(city.key.owner, other));
        if (type == Simulation::Diplomacy::War::peace) {
            if (!state->major(other)) return raze ? Simulation::Diplomacy::percent(state->city_state_conquest, state->raze_percent)
                                                  : state->city_state_conquest;
            type = Simulation::Diplomacy::War::surprise;
        }
    }
    const Simulation::Diplomacy::Int original = Simulation::CityTransfer::GetOriginalOwner(city);
    constexpr Simulation::Diplomacy::Id formal = 0x1379da9e;
    Simulation::Diplomacy::Id action = UINT32_MAX;
    switch (type) {
    case Simulation::Diplomacy::War::joint: action = GameCore::Diplomacy::Deal::Item::Agreements::joint_war; break;
    case Simulation::Diplomacy::War::surprise: action = 0x1b4d9d8f; break;
    case Simulation::Diplomacy::War::formal: action = formal; break;
    case Simulation::Diplomacy::War::holy: action = 0x254de4ea; break;
    case Simulation::Diplomacy::War::reconquest: action = original == player ? 0xb79338fa : formal; break;
    case Simulation::Diplomacy::War::liberation:
        action = original == city.key.owner && (HasDeclaredFriendship(original, relations)
            || HasAllied(original, relations)) ? 0x3d16f838 : formal;
        break;
    case Simulation::Diplomacy::War::protectorate: action = 0x49ec28f1; break;
    case Simulation::Diplomacy::War::colonial: action = 0x79083542; break;
    case Simulation::Diplomacy::War::territorial: action = 0x8ae1da02; break;
    case Simulation::Diplomacy::War::golden: action = 0x15b9a4db; break;
    case Simulation::Diplomacy::War::retribution: action = 0x01d50f1c; break;
    case Simulation::Diplomacy::War::ideological: action = 0x64219cd1; break;
    case Simulation::Diplomacy::War::emergency: {
        std::vector<const GameCore::Emergency::Instance*> active;
        if (state->emergencies) state->emergencies->GetCurrentEmergencies(active, current_turn());
        const bool party = std::ranges::any_of(active, [&](const auto* emergency) {
            return emergency->GetTarget() == other && emergency->ContainsPlayerID(player);
        });
        if (!party || raze || original != city.key.owner) action = formal;
        break;
    }
    case Simulation::Diplomacy::War::suzerain: case Simulation::Diplomacy::War::pact:
        if (raze || original != city.key.owner) action = formal;
        break;
    }
    Simulation::Diplomacy::Int rate = 0;
    if (action != UINT32_MAX) {
        auto rule = world.rules.find(action);
        if (rule != world.rules.end()) rate = raze ? rule->second.raze_percent : rule->second.capture_percent;
    }
    return AdjustCityWarmongerBySize(Simulation::Diplomacy::percent(rate, state->city_percent), city);
}

} // namespace GameCore::Player

namespace Simulation::Diplomacy {

namespace {
Int share(const GameCore::Player::Diplomacy& observer, Int previous, Int amount, bool defensive) {
    auto& state = *observer.state;
    auto& relations = state.contacts.relations;
    if (defensive) amount = percent(amount, state.defensive);
    if (observer.HasAllied(previous, relations)) return percent(amount, state.ally);
    if (observer.HasDeclaredFriendship(previous, relations)) return percent(amount, state.friend_share);
    return 0;
}
} // namespace

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2aa20c0
void Diplomacy::OnCityOccupied(Simulation::Diplomacy::Int previous, const GameCore::City::Instance& city) {
    source_turn[Simulation::Diplomacy::captured] = current_turn();
    auto& relations = state->contacts.relations;
    const Simulation::Diplomacy::Int owner = city.key.owner;
    if (!HasMet(owner, relations) || !state->major(owner)) return;
    const Simulation::Diplomacy::Int score = relations.GetGrievanceScore(owner, previous);
    Simulation::Diplomacy::Int amount = relations.player(owner).ComputeCityWarmongerPoints(city, previous, Simulation::Diplomacy::War::peace, false);
    if (player != previous) amount = Simulation::Diplomacy::share(*this, previous, amount, score > 0);
    if (auto* live = state->find(city.key)) {
        Simulation::Diplomacy::SetLastWarmongerPenalty(*live, player, amount);
        if (amount && state->major(player)) ApplyGrievancesFromPlayer(owner, amount, relations, current_turn(),
            "LOC_DIPLO_GRIEVANCE_LOG_CITY_OCCUPIED", live->name.c_str());
    }
}

// Linux XP2 RVA 0x2aa22c0
void Diplomacy::OnLastCityOccupied(Simulation::Diplomacy::Int previous, const GameCore::City::Instance& city) {
    const Simulation::Diplomacy::Int owner = city.key.owner;
    if (player == owner) source_turn[Simulation::Diplomacy::captured] = current_turn();
    auto& relations = state->contacts.relations;
    if (!state->major(player) || !HasMet(owner, relations)) return;
    const auto& world = state->proposals.world;
    if (!state->major(previous) && !world.players.at(previous).free_cities) {
        if (state->city_state_conquest && HasMet(previous, relations))
            ApplyGrievancesFromPlayer(owner, state->city_state_conquest, relations, current_turn(),
                "LOC_DIPLO_GRIEVANCE_LOG_CITY_STATE_CONQUERED", city.name.c_str());
        return;
    }
    for (Simulation::Diplomacy::Int partner : world.treaties().alive) {
        if (partner == owner || partner == previous || !world.game.Alive(partner)) continue;
        if (relations.GetJointWarTarget(owner, partner) != previous) continue;
        if (partner == player) return;
        break;
    }
    const Simulation::Diplomacy::Int base = relations.player(owner).ComputeCityWarmongerPoints(city, previous, Simulation::Diplomacy::War::surprise, false);
    const Simulation::Diplomacy::Int amount = AdjustAnyWarmongerByFriendship(Simulation::Diplomacy::percent(base, state->final_city), previous, world);
    if (amount) ApplyGrievancesFromPlayer(owner, amount, relations, current_turn(),
        "LOC_DIPLO_GRIEVANCE_LOG_LAST_CITY_OCCUPIED", city.name.c_str());
    if (auto* live = state->find(city.key)) Simulation::Diplomacy::SetLastWarmongerPenalty(*live, player, amount);
}

// Linux XP2 RVA 0x2aa2500
void Diplomacy::OnCityLiberated(Simulation::Diplomacy::Int liberator, const GameCore::City::Instance& city) {
    const Simulation::Diplomacy::Int owner = city.key.owner;
    if (liberator == player) {
        source_turn[Simulation::Diplomacy::liberation] = current_turn();
        if (Simulation::CityTransfer::GetOriginalOwner(city) != player) {
            auto* account = state->proposals.congress.at(player);
            if (!account) throw std::logic_error("liberation requires Congress favor");
            auto& congress = *account;
            if (state->major(owner)) {
                congress.ChangeDiplomaticFavor(state->liberate_major, 3);
                if (!state->cities.at(owner) || !state->stats.at(player))
                    throw std::logic_error("revival requires cities and player statistics");
                if (state->cities.at(owner)->cities.size() == 1 && !state->stats.at(player)->GetHasRevivedPlayer(owner)) {
                    congress.ChangeDiplomaticFavor(state->revive, 3);
                    state->stats.at(player)->ChangePlayerRevived(owner, true);
                }
            } else congress.ChangeDiplomaticFavor(state->liberate_minor, 3);
        }
    }
    if (owner == player) AddIncursionData(liberator, 0x626c7a34, current_turn());
    auto& relations = state->contacts.relations;
    if (HasMet(liberator, relations) && state->major(liberator))
        ForgiveGrievancesFromPlayer(liberator, state->liberation_points, relations, current_turn(),
            "LOC_DIPLO_GRIEVANCE_LOG_CITY_LIBERATED", city.name.c_str());
}

// Linux XP2 RVA 0x2aa2730
void Diplomacy::OnCityCeded(Simulation::Diplomacy::Int, const GameCore::City::Instance& city) {
    const Simulation::Diplomacy::Int owner = city.key.owner;
    auto& relations = state->contacts.relations;
    if (!HasMet(owner, relations) || !state->major(owner)) return;
    const Simulation::Diplomacy::Int amount = Simulation::Diplomacy::GetLastWarmongerPenalty(city, player);
    if (amount && state->major(player)) ApplyGrievancesFromPlayer(owner, amount, relations, current_turn(),
        "LOC_DIPLO_GRIEVANCE_LOG_CITY_CEDED", city.name.c_str());
}

// Linux XP2 RVA 0x2aa27f0
void Diplomacy::OnCityRazed(Simulation::Diplomacy::Int previous, const GameCore::City::Instance& city) {
    const Simulation::Diplomacy::Int owner = city.key.owner;
    if (owner == player) source_turn[Simulation::Diplomacy::captured] = current_turn();
    auto& relations = state->contacts.relations;
    if (!HasMet(owner, relations) || !state->major(owner)) return;
    const auto& world = state->proposals.world;
    if (!state->major(previous) && !world.players.at(previous).free_cities) {
        const Simulation::Diplomacy::Int amount = Simulation::Diplomacy::percent(state->city_state_conquest, state->raze_percent);
        if (amount) ApplyGrievancesFromPlayer(owner, amount, relations, current_turn(),
            "LOC_DIPLO_GRIEVANCE_LOG_CITY_STATE_RAZED", city.name.c_str());
        return;
    }
    const Simulation::Diplomacy::Int score = relations.GetGrievanceScore(owner, previous);
    Simulation::Diplomacy::Int amount = relations.player(owner).ComputeCityWarmongerPoints(city, previous, Simulation::Diplomacy::War::peace, true);
    if (player != previous && world.game.Alive(previous)) amount = Simulation::Diplomacy::share(*this, previous, amount, score > 0);
    if (amount && state->major(player)) ApplyGrievancesFromPlayer(owner, amount, relations, current_turn(),
        "LOC_DIPLO_GRIEVANCE_LOG_CITY_RAZED", city.name.c_str());
}

// Linux XP2 RVA 0x2aa2a70
void Diplomacy::OnCityReturned(Simulation::Diplomacy::Int previous, const GameCore::City::Instance& city) {
    auto& relations = state->contacts.relations;
    if (!HasMet(previous, relations) || !state->major(previous)) return;
    const Simulation::Diplomacy::Int amount = Simulation::Diplomacy::percent(Simulation::Diplomacy::GetLastWarmongerPenalty(city, player), state->refund_percent);
    ForgiveGrievancesFromPlayer(previous, Simulation::Diplomacy::Int(0u - Simulation::Diplomacy::Id(amount)), relations, current_turn(),
        "LOC_DIPLO_GRIEVANCE_LOG_CITY_RETURNED", city.name.c_str());
}

// Linux XP2 RVA 0x2aa2070
void Diplomacy::OnNukeUsed(Simulation::Diplomacy::Int actor, Simulation::PlotCoord, Simulation::Diplomacy::Int) {
    auto& game = state->contacts.game;
    if (game.EditValidPlayer(actor) && game.turn_state(actor).IsAlive() &&
        state->contacts.relations.IsAtWar(player, actor)) {
        auto& count = nukes_used_against.at(actor);
        count = Simulation::Diplomacy::add(count, 1);
    }
}

// Linux XP2 RVA 0x206df80
Simulation::Diplomacy::Int Diplomacy::NukesUsedAgainstMe(Simulation::Diplomacy::Int other) const { return nukes_used_against.at(other); }

// Linux XP2 RVA 0x2429330
Simulation::Diplomacy::Int Diplomacy::GetTurnLastWarInitiated() const { return source_turn[Simulation::Diplomacy::initiated]; }

// Linux XP2 RVA 0x2429340
Simulation::Diplomacy::Int Diplomacy::GetTurnLastWarReceived() const { return source_turn[Simulation::Diplomacy::received]; }

// Linux XP2 RVA 0x2423680
Simulation::Diplomacy::Int Diplomacy::GetTurnLastSurpriseWarInitiated() const { return source_turn[Simulation::Diplomacy::surprise]; }

// Linux XP2 RVA 0x2429320
Simulation::Diplomacy::Int Diplomacy::GetNumWarsDeclared() const { return wars_declared; }

// Linux XP2 RVA 0x2423670
Simulation::Diplomacy::Int Diplomacy::GetNumSurpriseWarsDeclared() const { return surprise_wars; }

// Linux XP2 RVA 0x2aadee0
void Diplomacy::OnWarDeclared(Simulation::Diplomacy::Int actor, Simulation::Diplomacy::Int target, Simulation::Diplomacy::Id type, bool) {
    if (state->major(actor) && state->major(target)) {
        if (player == actor) {
            source_turn[Simulation::Diplomacy::initiated] = current_turn();
            wars_declared = Simulation::Diplomacy::add(wars_declared, 1);
            switch (type) {
            case Simulation::Diplomacy::War::surprise:
                surprise_wars = Simulation::Diplomacy::add(surprise_wars, 1);
                source_turn[Simulation::Diplomacy::surprise] = current_turn();
                break;
            case Simulation::Diplomacy::War::protectorate: source_turn[Simulation::Diplomacy::protectorate] = current_turn(); break;
            case Simulation::Diplomacy::War::territorial: source_turn[Simulation::Diplomacy::territorial] = current_turn(); break;
            case Simulation::Diplomacy::War::liberation: source_turn[Simulation::Diplomacy::liberation_war] = current_turn(); break;
            }
        }
        if (player == target) source_turn[Simulation::Diplomacy::received] = current_turn();
    }
    if (player == actor || type == Simulation::Diplomacy::War::pact || type == Simulation::Diplomacy::War::emergency) return;
    auto& relations = state->contacts.relations;
    auto& world = state->proposals.world;
    const auto at_war = [&] { return world.game.Alive(actor) && relations.IsAtWar(player, actor); };
    if (state->major(actor) && HasDefensivePact(target, relations) && !at_war())
        DeclareWarOn(actor, Simulation::Diplomacy::War::pact, false, false, false, world);
    const bool minor = state->contacts.game.config.slots.at(target).IsMinor();
    if (HasMet(actor, relations) && !at_war() && (type == Simulation::Diplomacy::War::protectorate || minor)) {
        if (!state->stats.at(player)) throw std::logic_error("war count requires player statistics");
        state->stats.at(player)->ChangeMetCityStateWarCounts(actor, type == Simulation::Diplomacy::War::protectorate ? 1 : -1);
    }
    if (HasMet(actor, relations) && state->major(actor)) {
        const Simulation::Diplomacy::Int score = relations.GetGrievanceScore(actor, target);
        Simulation::Diplomacy::Int amount = relations.player(actor).ComputeDOWWarmongerPoints(target, type, world);
        if (player != target) {
            if (state->major(target)) amount = Simulation::Diplomacy::share(*this, target, amount, score < 0);
            else if (minor) {
                const Simulation::Diplomacy::Int suzerain = world.envoys ? world.envoys->GetSuzerain(target)
                                                  : world.game.players.at(target).suzerain;
                if (suzerain == player) amount = state->suzerain_grievances;
                else {
                    const Simulation::Diplomacy::Int tokens = world.envoys ? world.envoys->GetTokensReceived(target, player)
                                                    : state->tokens(target, player);
                    amount = tokens > 0 ? state->envoy_grievances : 0;
                }
            }
        }
        if (amount && (state->major(target) || minor)) {
            const char* reason = "LOC_DIPLO_GRIEVANCE_LOG_WAR_DECLARED";
            const char* detail = nullptr;
            if (minor || player != target) {
                if (state->short_name) detail = state->short_name(target);
                if (minor) reason = "LOC_DIPLO_GRIEVANCE_LOG_CITY_STATE_WAR_DECLARED";
                else if (HasAllied(target, relations)) reason = "LOC_DIPLO_GRIEVANCE_LOG_WAR_DECLARED_ALLY";
                else reason = "LOC_DIPLO_GRIEVANCE_LOG_WAR_DECLARED_FRIEND";
            }
            ApplyGrievancesFromPlayer(actor, amount, relations, current_turn(), reason, detail);
        }
        if (amount && player != target && state->grievance_notice)
            state->grievance_notice(player, actor, target, amount);
    }
    if (player == target) {
        bool broken = false;
        if (IsPromiseMade(actor, 0x9c55a0d8, nullptr, &broken) && !broken)
            BreakPromise(actor, 0x9c55a0d8, state->proposals);
    }
}

} // namespace GameCore::Player

namespace Simulation::Diplomacy {

// Linux XP2 RVA 0x2ab17a0
bool TerritoryFilter::operator()(const Simulation::Movement::Plot* plot, const Simulation::Movement::Unit* unit,
                                 const Simulation::Movement::UnitDefinition* def) const {
    if (plot->owner != territory) return false;
    if (!def) return true;
    return !def->spy && !def->trader && !unit->IsEnterForeignLands() && reason != 7;
}

namespace {

bool open(const GameCore::Player::Diplomacy& p, Int other) {
    const auto& relations = p.state->contacts.relations;
    return p.open_borders_from.at(other) || relations.IsAllied(p.player, other)
        || relations.IsPermanentlyAllied(p.player, other);
}

bool relocate(const Expulsion& roster, Id id, PlotCoord from, Simulation::Movement::PlacementFilter filter, PlotCoord& dest) {
    if (!roster.units) throw std::logic_error("expulsion requires a unit roster");
    const auto* group = roster.units->GetFormation(id);
    if (!group || group->IsValidLocation(roster.units->units, from, 0x10, &dest, INT32_MAX, std::move(filter),
                                         roster.validator(id)) != 2) return false;
    roster.set(id, dest, 1, 0);
    return true;
}

void expel_visitors(GameCore::Player::Diplomacy& p, Int reason, Id notice) {
    auto& state = *p.state;
    const auto& game = state.contacts.game;
    for (Int other : game.lists.alive) {
        if (other == p.player || !game.processor.players.at(other).IsAlive()) continue;
        auto where = PlotCoord::Default();
        if (state.contacts.relations.player(other).ExpelFromTerritory(p.player, reason, &where) && state.notify)
            state.notify(notice, other, p.player, where);
    }
}

} // namespace

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2aaa300
bool Diplomacy::ExpelFromTerritory(Simulation::Diplomacy::Int territory, Simulation::Diplomacy::Int reason, Simulation::PlotCoord* result) {
    if (reason != 3 && reason != 4 && reason != 7 &&
        (Simulation::Diplomacy::open(*this, territory) || (state->proposals.world.game.Alive(territory) &&
         state->contacts.relations.IsAtWar(player, territory)))) return false;
    const auto& roster = state->units.at(player);
    bool moved = false;
    for (Simulation::Diplomacy::Id id : roster.order) {
        const auto from = roster.location(id);
        const auto* plot = roster.plot(from);
        if (!plot || plot->owner != territory) continue;
        auto dest = Simulation::PlotCoord::Default();
        if (!Simulation::Diplomacy::relocate(roster, id, from, Simulation::Diplomacy::TerritoryFilter{territory, reason}, dest)) continue;
        if (result) *result = dest;
        roster.operations(id).Clear();
        roster.operations(id).SetActivityType(Simulation::SkipTurn::awake);
        moved = true;
    }
    return moved;
}

// Linux XP2 RVA 0x2aaa710
bool Diplomacy::ExpelFromTile(Simulation::Diplomacy::Int, Simulation::PlotCoord tile, Simulation::PlotCoord* result) {
    const auto occupants = state->occupants(tile);
    const auto& roster = state->units.at(player);
    bool moved = false;
    if (!roster.units) return false;
    for (auto [owner, id] : occupants) {
        if (owner != player || !roster.units->units.contains(id)) continue;
        auto dest = Simulation::PlotCoord::Default();
        if (!Simulation::Diplomacy::relocate(roster, id, roster.location(id), {}, dest)) continue;
        if (!moved && result) *result = dest;
        moved = true;
    }
    return moved;
}

// Linux XP2 RVA 0x2aaa920
void Diplomacy::SetCanEnforceBorders(bool value) {
    if (enforce_borders == value) return;
    enforce_borders = value;
    Simulation::Diplomacy::expel_visitors(*this, 1, 0x84ad28f0);
    if (state->report) state->report(0x52e2805c, player, !value);
}

// Linux XP2 RVA 0x2aaaba0
bool Diplomacy::IsEnforcingBorders(Simulation::Diplomacy::Int other) const {
    return !Simulation::Diplomacy::open(*this, other) && state->contacts.relations.player(other).enforce_borders;
}

// Linux XP2 RVA 0x2ab1030
void Diplomacy::SetBlockedEntry(Simulation::Diplomacy::Int unit, bool blocked) {
    blocked_entry.at(unit) = blocked;
    if (blocked) Simulation::Diplomacy::expel_visitors(*this, 7, 0x90fa1800);
}

} // namespace GameCore::Player

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a0b40
const char* AddDiploCombatModifier::GetTypeName() { return "EFFECT_ADD_DIPLOMATIC_COMBAT_MODIFIER"; }

// Linux XP2 RVA 0x23a0b50
void AddDiploCombatModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2572160
void AddDiploCombatModifier::Construct() {
    /* XP2 assembly
    0x2572160: push   rbx
    0x2572161: mov    rbx,rdi
    0x2572164: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2572169: mov    rax,QWORD PTR [rip+0x159d060]        # 3b0f1d0 <vtable for GameEffects::Effects::AddDiploCombatModifier+0xbf678>
    0x2572170: add    rax,0x10
    0x2572174: mov    QWORD PTR [rbx],rax
    0x2572177: pop    rbx
    0x2572178: ret
    */
    ::xp2::unimplemented(0x2572160);
}

// Linux XP2 RVA 0x23a0e50
const char* AddDiploMovementModifier::GetTypeName() { return "EFFECT_ADD_DIPLOMATIC_MOVEMENT_MODIFIER"; }

// Linux XP2 RVA 0x23a0e60
void AddDiploMovementModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25726c0
void AddDiploMovementModifier::Construct() {
    /* XP2 assembly
    0x25726c0: push   rbx
    0x25726c1: mov    rbx,rdi
    0x25726c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25726c9: mov    rax,QWORD PTR [rip+0x159ef80]        # 3b11650 <vtable for GameEffects::Effects::AddDiploMovementModifier+0xc1a58>
    0x25726d0: add    rax,0x10
    0x25726d4: mov    QWORD PTR [rbx],rax
    0x25726d7: pop    rbx
    0x25726d8: ret
    */
    ::xp2::unimplemented(0x25726c0);
}

// Linux XP2 RVA 0x2343bc0
const char* AddDiploVisibility::GetTypeName() { return "EFFECT_ADD_DIPLO_VISIBILITY"; }

// Linux XP2 RVA 0x2343bd0
void AddDiploVisibility::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2469550
void AddDiploVisibility::Construct() {
    /* XP2 assembly
    0x2469550: push   rbx
    0x2469551: mov    rbx,rdi
    0x2469554: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2469559: mov    rax,QWORD PTR [rip+0x16a1458]        # 3b0a9b8 <vtable for GameEffects::Effects::AddDiploVisibility+0xd0f80>
    0x2469560: add    rax,0x10
    0x2469564: mov    QWORD PTR [rbx],rax
    0x2469567: pop    rbx
    0x2469568: ret
    */
    ::xp2::unimplemented(0x2469550);
}

// Linux XP2 RVA 0x23a1130
const char* AddDiploYieldModifier::GetTypeName() { return "EFFECT_ADD_DIPLOMATIC_YIELD_MODIFIER"; }

// Linux XP2 RVA 0x23a1140
void AddDiploYieldModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2572c10
void AddDiploYieldModifier::Construct() {
    /* XP2 assembly
    0x2572c10: push   rbx
    0x2572c11: mov    rbx,rdi
    0x2572c14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2572c19: mov    rax,QWORD PTR [rip+0x1593770]        # 3b06390 <vtable for GameEffects::Effects::AddDiploYieldModifier+0xb66f8>
    0x2572c20: add    rax,0x10
    0x2572c24: mov    QWORD PTR [rbx],rax
    0x2572c27: pop    rbx
    0x2572c28: ret
    */
    ::xp2::unimplemented(0x2572c10);
}

} // namespace GameEffects::Effects
