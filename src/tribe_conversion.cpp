#include "c6/tribe_conversion.hpp"
#include "c6/builder.hpp"
#include "c6/contact.hpp"
#include "c6/elimination.hpp"
#include "c6/eras.hpp"
#include "c6/stats.hpp"
#include "c6/unit_lifetime.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6 {
namespace {
using initialization::Id;
using initialization::Hash;
using initialization::WeightedChoice;
using initialization::Step;
} // namespace

// Linux XP2 RVA 0x2825f90
const TribeName* BarbarianTribe::GetTribeNameReference(const BarbarianManager& manager) const {
    return name < 0 || name >= std::ssize(manager.names) ? nullptr : &manager.names[name];
}

// Linux XP2 RVA 0x263ce60
Id BarbarianTribe::GetConversionPoints() const { return conversion; }

// Linux XP2 RVA 0x28281d0
void BarbarianTribe::SetConversionEnabled(TribeConversion& clans, bool enabled) {
    if (enabled == IsConversionEnabled()) return;
    conversion = enabled ? 0 : -1;
    if (clans.validity_report)
        clans.validity_report(enabled ? 0x085098ebu : 0xb0c7744cu, camp, index);
}

// Linux XP2 RVA 0x2637840
void TribeConversion::Reset() {
    turns_since_claim = 0;
    threshold = players.transfers.cities.grants.AdjustForGameSpeed(standard_points);
}

// Linux XP2 RVA 0x2708f40
Id TribeConversion::GetConversionPointThreshold() const { return threshold; }

// Linux XP2 RVA 0x28284b0
Id BarbarianTribe::GetConversionPercent(const TribeConversion& clans) const {
    if (!clans.lifecycle.rules.active()) return 0;
    const Id limit = clans.GetConversionPointThreshold();
    return limit > 0 ? static_cast<Id>(static_cast<Hash>(conversion) * 100) / limit : 0;
}

// Linux XP2 RVA 0x263a460
Id TribeConversion::CountConversionCandidatesAvailable() const {
    return std::ranges::count(players.game.config.slots, 5, &initialization::Slot::status);
}

// Linux XP2 RVA 0x263a4e0
bool TribeConversion::IsTribeValidCityLocation(const BarbarianTribe* tribe) const {
    if (!tribe) return false;
    const auto camp = tribe->GetCampLocation();
    return players.transfers.cities.IsValidFoundLocation(-1, camp.x, camp.y);
}

// Linux XP2 RVA 0x2637a90
bool TribeConversion::CanTribeConvertToMinorCivNow(const BarbarianTribe* tribe) const {
    if (!IsTribeValidCityLocation(tribe)) return false;
    const auto camp = tribe->GetCampLocation();
    return players.transfers.cities.IsValidFoundLocation(-1, camp.x, camp.y);
}

// Linux XP2 RVA 0x2638ba0
void TribeConversion::RefreshAllTribeConversionValidity() {
    const auto count = CountConversionCandidatesAvailable();
    for (auto& tribe : lifecycle.rules.manager.tribes)
        tribe.SetConversionEnabled(*this, count > 0 && CanTribeConvertToMinorCivNow(&tribe));
}

// Linux XP2 RVA 0x2638b80
void TribeConversion::InitializePostLoad() {
    if (lifecycle.rules.active()) RefreshAllTribeConversionValidity();
}

// Linux XP2 RVA 0x263aea0
void TribeConversion::OnTribeCreated(const BarbarianTribe* tribe) {
    if (!tribe) return;
    RefreshAllTribeConversionValidity();
    if (created_log) created_log(tribe->GetTribeIndex());
}

// Linux XP2 RVA 0x263c710
void TribeConversion::OnCityBuilt(const found_city::Record& city) {
    RefreshAllTribeConversionValidity();
    for (auto& tribe : lifecycle.rules.manager.tribes) {
        if (tribe.GetPlayerBribeTurnsRemaining(city.key.owner) > 0)
            lifecycle.rules.expel(tribe, city.key.owner);
    }
}

// Linux XP2 RVA 0x263a190
Id TribeConversion::GetCurrentEra() const {
    const auto era = eras.GetCurrentEra();
    return era == -1 || era == 0 ? eras.GetFirstEra() : era;
}

// Linux XP2 RVA 0x263a560
void TribeConversion::PopulatePlayerStatsFromTribe(Id owner, const BarbarianTribe* tribe) {
    const auto& manager = lifecycle.rules.manager;
    const auto type = tribe ? tribe->GetTribeType(manager) : -1;
    Id melee = 0, ranged = 0, bombard = 0;
    if (type != -1) {
        const auto& def = manager.types.at(type);
        const std::array units{tribe->FindBestAvailableUnit(manager, def.melee),
                               tribe->FindBestAvailableUnit(manager, def.ranged),
                               tribe->FindBestAvailableUnit(manager, def.defender),
                               tribe->FindBestAvailableUnit(manager, def.support),
                               tribe->FindBestAvailableUnit(manager, def.siege),
                               tribe->FindBestAvailableUnit(manager, def.scout)};
        for (Id id : units) {
            if (id == -1) continue;
            const auto& unit = manager.GetPlayer()->definitions.at(id);
            melee = std::max(melee, unit.combat);
            ranged = std::max(ranged, unit.ranged_combat);
            bombard = std::max(bombard, unit.bombard);
        }
    }
    auto& player = players.transfers.cities.grants.State(owner);
    player.UpdateMaxMeleeStrengthTrained(melee);
    player.UpdateMaxRangedStrengthTrained(ranged);
    stats_for(owner).UpdateMaxBombardStrengthTrained(bombard);
}

// Linux XP2 RVA 0x2637ad0
void TribeConversion::ConvertTribeToMinorCiv(BarbarianTribe* tribe) {
    auto& manager = lifecycle.rules.manager;
    if (!tribe || !tribe->GetTribeNameReference(manager)) return;
    const auto name = tribe->GetTribeNameType();
    auto& game = players.game;
    auto& slots = game.config.slots;
    auto slot = std::ranges::find(slots, 5, &initialization::Slot::status);
    if (slot == slots.end()) return;
    const auto owner = static_cast<Id>(slot - slots.begin());
    const auto camp = tribe->GetCampLocation();
    if (!IsTribeValidCityLocation(tribe)) return;
    const auto* plot = game.map->GetPlot(camp);

    slot->status = 1;
    if (slot_changed) slot_changed(owner);
    // XP2 passes the slot's handicap ID directly, without a global fallback.
    game.ManagerInitializePlayer(owner, static_cast<Id>(slot->handicap));
    if (!game.players.at(owner).initialized) return;
    players.SetAlive(owner, true);
    game.SetLocation(owner, camp);
    game.players.at(owner).InitializeListeners(game.effects);
    game.SetStartingEra(owner, GetCurrentEra());
    game.effects.Run(Step::player_ai, owner);
    game.players.at(owner).InitializeCivilization();
    PopulatePlayerStatsFromTribe(owner, tribe);
    game.effects.Run(Step::player_signal, owner);
    players.rules.PlayerIntroduced(game, owner, 0xc6b5c993);

    tribe->ExpelForeignUnitsFromCamp(lifecycle);
    const auto index = tribe->GetTribeIndex();
    manager.RemoveTribe(lifecycle.rules.world, index);
    auto& cities = players.transfers.cities;
    cities.Create(owner, {.capital=true, .original_capital=true}, camp, false);
    players.transfers.RefreshViews();

    auto& grants = cities.grants;
    const auto& npc = *manager.GetPlayer();
    auto& units = grants.State(npc.id).units;
    for (auto it = units.begin(); it != units.end();) {
        // ChangeOwner may remove the current node.
        auto& unit = (it++)->second;
        if (unit.health.IsDead() || unit.operations.IsDelayedDeath() ||
            unit.GetBarbarianTribeIndex() != index || manager.clans->IsClanExcludeUnitType(npc, unit.type)) continue;
        Unit* replacement = nullptr;
        change_owner(&unit, owner, false, true, &replacement);
        if (!replacement) throw std::logic_error("clan conversion requires a transferred unit");
        grants.players.at(replacement->owner).movement.units.at(replacement->id).SetOriginalOwner(owner);
    }
    game.effects.Run(Step::ai_post_load, owner);
    if (converted) converted(*tribe, owner);
    if (!game.visibility) throw std::logic_error("clan conversion requires player visibility");
    for (Id id : game.lists.alive) {
        if (!game.visibility->GetVisibility(id).IsRevealed(camp)) continue;
        contacts.Meet(id, owner, plot, unit_lifetime::empty);
        auto* reports = manager.clans->reports;
        if (game.processor.players.at(id).human && reports && reports->notify)
            reports->notify({0xada8bc3f, id, name, camp, owner});
    }
}

namespace {

bool major_used(const initialization::Initializer& game, Hash civilization) {
    return std::ranges::any_of(game.lists.ever_majors, [&](Id id) {
        const auto key = game.config.slots.at(id).civilization;
        if (key == initialization::none) return false;
        const auto& definitions = game.config.civilizations;
        const auto match = definitions.find(civilization);
        return match != definitions.end() && (key == civilization || key == static_cast<Hash>(match->second));
    });
}

} // namespace

// Linux XP2 RVA 0x26389a0
void TribeConversion::RebuildUniqueUnitClaimList() {
    const auto& manager = lifecycle.rules.manager;
    auto& claims = manager.clans->unique_claims;
    claims.clear();
    const auto excluded = initialization::MakeHash("TRAIT_BARBARIAN");
    const auto& units = manager.GetPlayer()->definitions;
    for (Id i = 0; i < std::ssize(units); ++i) {
        const auto trait = units[i].trait_hash;
        if (!trait || *trait == excluded) continue;
        for (auto [civilization, key] : civilization_traits) {
            if (key == *trait && !major_used(players.game, civilization)) claims.push_back({i});
        }
    }
}

// Linux XP2 RVA 0x2638980
void TribeConversion::OnGameStarted() {
    if (lifecycle.rules.active()) RebuildUniqueUnitClaimList();
}

// Linux XP2 RVA 0x2639c20
bool TribeConversion::IsUnitAllowedByTribeData(const BarbarianTribe* tribe, Id unit) const {
    const auto& manager = lifecycle.rules.manager;
    const auto type = tribe ? tribe->GetTribeType(manager) : -1;
    if (type == -1 || !manager.GetPlayer()) return false;
    const auto& npc = *manager.GetPlayer();
    if (unit < 0 || unit >= std::ssize(npc.definitions)) return false;
    const auto row = std::ranges::find_if(conditions, [&](const ClanUnitCondition& rule) {
        return rule.tribe_type == type && rule.unit == unit;
    });
    if (row == conditions.end()) return false;
    const auto index = tribe->GetTribeIndex();
    if (row->replaces >= 0 && row->replaces < std::ssize(npc.definitions) &&
        !manager.CanTribeTrainUnitNow(index, row->replaces)) return false;
    if (const auto trait = npc.definitions[unit].trait_hash) {
        for (auto [civilization, key] : civilization_traits)
            if (key == *trait && major_used(players.game, civilization)) return false;
    }
    const auto& rosters = players.transfers.cities.grants.players;
    auto it = rosters.find(npc.id);
    Id count = 0;
    if (it != rosters.end()) {
        for (const auto& [key, record] : it->second.units)
            if (record.GetBarbarianTribeIndex() == index && record.type == unit) ++count;
    }
    return count < row->max_per_tribe;
}

// Linux XP2 RVA 0x2639b50
bool TribeConversion::CanTribeTrainUnit(const BarbarianTribe* tribe, Id unit) const {
    if (!tribe || unit == -1) return false;
    return lifecycle.rules.manager.clans->GetUniqueUnitClaimTribe(unit) == tribe->GetTribeIndex() ||
           IsUnitAllowedByTribeData(tribe, unit);
}

// Linux XP2 RVA 0x26aea90
Id TribeConversion::GetUnitEraAvailable(Id unit) const {
    if (unit == -1) return -1;
    const auto& def = lifecycle.rules.manager.GetPlayer()->definitions.at(unit);
    if (def.tech != -1) return eras.technologies.definitions.at(def.tech).era;
    if (def.civic != -1) return eras.civics.definitions.at(def.civic).era;
    return 0;
}

// Linux XP2 RVA 0x2639ff0
bool TribeConversion::CanTribeClaimUniqueUnit(const BarbarianTribe* tribe, Id unit) const {
    if (!tribe || unit == -1) return false;
    const auto& manager = lifecycle.rules.manager;
    const auto& units = manager.GetPlayer()->definitions;
    if (unit < 0 || unit >= std::ssize(units)) return false;
    const auto type = tribe->GetTribeType(manager);
    if (type == -1) return false;
    const auto& def = manager.types.at(type);
    const auto& tags = units[unit].tags;
    const auto has = [&](const std::string& tag) {
        return !tag.empty() && std::ranges::find(tags, tag) != tags.end();
    };
    if (!(has(def.melee) || has(def.ranged) || has(def.scout) || has(def.defender) ||
          has(def.siege) || has(def.support))) return false;
    const auto available = GetUnitEraAvailable(unit);
    if (available == -1) return false;
    const auto current = GetCurrentEra();
    const auto& rows = players.game.config.eras;
    return static_cast<Hash>(available) >= rows.size() || static_cast<Hash>(current) >= rows.size() ||
           rows[available].chronology <= rows[current].chronology;
}

// Linux XP2 RVA 0x2639fa0
Id TribeConversion::CountTribeUniqueUnitClaims(Id index) const {
    return std::ranges::count(lifecycle.rules.manager.clans->unique_claims, index, &UniqueUnitClaim::tribe);
}

// Linux XP2 RVA 0x263a510
void TribeConversion::ClearTribeUniqueUnitClaim(Id unit) {
    for (auto& row : lifecycle.rules.manager.clans->unique_claims) {
        if (row.unit == unit) row.tribe = row.turn = -1;
    }
}

// Linux XP2 RVA 0x263a1c0
void TribeConversion::TribeClaimUniqueUnit(Id tribe, Id claim) {
    auto& manager = lifecycle.rules.manager;
    auto& rows = manager.clans->unique_claims;
    if (tribe < 0 || claim < 0 || claim >= std::ssize(rows)) return;
    auto& row = rows[claim];
    row.tribe = tribe;
    row.turn = players.game.GetCurrentGameTurn();
    if (auto* instance = manager.GetTribe(tribe); instance && claimed) claimed(*instance, row.unit);
}

// Linux XP2 RVA 0x26380f0
Id TribeConversion::SelectNextTribeToClaimUniqueUnit() {
    auto& manager = lifecycle.rules.manager;
    std::vector<WeightedChoice> choices;
    for (const auto& tribe : manager.tribes) {
        if (!tribe.IsAlive()) continue;
        const auto index = tribe.GetTribeIndex();
        choices.push_back({index, std::max(0, 100 / (CountTribeUniqueUnitClaims(index) + 1))});
    }
    if (choices.empty()) return -1;
    const Id index = players.transfers.cities.grants.ChooseByWeight(choices);
    return manager.GetTribe(index) ? index : -1;
}

// Linux XP2 RVA 0x2638250
bool TribeConversion::AttemptTribeClaimUniqueUnit(const BarbarianTribe& tribe) {
    const auto& manager = lifecycle.rules.manager;
    const auto& units = manager.GetPlayer()->definitions;
    Id melee = 0, ranged = 0;
    for (Id i = 0; i < std::ssize(units); ++i) {
        if (!manager.CanTribeTrainUnitNow(tribe.GetTribeIndex(), i)) continue;
        melee = std::max(melee, units[i].combat);
        ranged = std::max(ranged, units[i].ranged_combat);
    }
    if (ranged <= 0 || melee <= 0) return false;
    const Hash percent = static_cast<Hash>(strength_range) + 100;
    melee = static_cast<Id>(melee * percent) / 100;
    ranged = static_cast<Id>(ranged * percent) / 100;
    std::vector<WeightedChoice> choices;
    const auto& claims = manager.clans->unique_claims;
    for (Id i = 0; i < std::ssize(claims); ++i) {
        const auto& row = claims[i];
        if (row.unit == -1 || row.tribe >= 0 || !CanTribeClaimUniqueUnit(&tribe, row.unit)) continue;
        const auto& def = units[row.unit];
        if (def.combat > melee || def.ranged_combat > ranged) continue;
        const Id gap = static_cast<Id>(static_cast<Hash>(melee) - def.combat);
        choices.push_back({i, std::max(gap, def.ranged_combat > 0 ? ranged - def.ranged_combat : 0)});
    }
    if (choices.empty()) return false;
    const auto claim = players.transfers.cities.grants.ChooseByWeight(choices);
    TribeClaimUniqueUnit(tribe.GetTribeIndex(), claim);
    return true;
}

// Linux XP2 RVA 0x26378b0
void TribeConversion::DoTurnActivate(bool first) {
    if (!lifecycle.rules.active() || !first) return;
    auto& manager = lifecycle.rules.manager;
    auto& grants = players.transfers.cities.grants;
    std::vector<WeightedChoice> choices;
    for (const auto& tribe : manager.tribes) {
        if (CanTribeConvertToMinorCivNow(&tribe) && tribe.GetConversionPercent(*this) >= 100)
            choices.push_back({tribe.GetTribeIndex(), tribe.GetConversionPoints()});
    }
    if (!choices.empty()) {
        const auto index = grants.ChooseByWeight(choices);
        if (index >= 0) {
            if (auto* tribe = manager.GetTribe(index)) ConvertTribeToMinorCiv(tribe);
        }
    }
    const auto interval = grants.AdjustForGameSpeed(standard_claim_interval);
    turns_since_claim = static_cast<Id>(static_cast<Hash>(turns_since_claim) + 1);
    if (turns_since_claim >= interval) {
        const auto index = SelectNextTribeToClaimUniqueUnit();
        if (index >= 0 && AttemptTribeClaimUniqueUnit(*manager.GetTribe(index))) turns_since_claim = 0;
    }
    if (log_stats) log_stats();
}

void TribeConversion::Bind() {
    auto& manager = lifecycle.rules.manager;
    auto& cities = players.transfers.cities;
    if (!manager.clans || &cities != &lifecycle.rules.world.game || &cities != &lifecycle.lifetime.world ||
        &players.game != &eras.game || &players.game != &contacts.game)
        throw std::invalid_argument("clan conversion requires one game and a clans manager");
    manager.clans->activate = [this](bool first) { DoTurnActivate(first); };
    manager.clans->game_started = [this] { OnGameStarted(); };
    manager.clans->can_train = [this](const BarbarianTribe& tribe, Id unit) {
        return CanTribeTrainUnit(&tribe, unit);
    };
    if (!lifecycle.rules.active()) return;
    auto& created = manager.tribe_created;
    created = [this, prior = std::move(created)](BarbarianTribe& tribe) {
        if (prior) prior(tribe);
        OnTribeCreated(&tribe);
    };
    auto& signal = cities.dispatch;
    signal = [this, prior = std::move(signal)](found_city::Step step, found_city::Record* city, Unit* unit, Id plot) {
        if (prior) prior(step, city, unit, plot);
        if (step == found_city::Step::created) OnCityBuilt(*city);
    };
}

} // namespace c6

#if 0 // XP2 scaffold
// GameCore::Barbarian::ClansManager
// XP2 pending 0x283b040
GameCore::Barbarian::ClansManager::~ClansManager() {
    throw "TODO: reconstruct 0x283b040";
}
// XP2 pending 0x283b160
GameCore::Barbarian::ClansManager & GameCore::Barbarian::ClansManager::operator=(GameCore::Barbarian::ClansManager &&) {
    throw "TODO: reconstruct 0x283b160";
}
// XP2 pending 0x2636e20
GameCore::Barbarian::ClansManager::ClansManager() {
    throw "TODO: reconstruct 0x2636e20";
}
// XP2 pending 0x263c5c0
void GameCore::Barbarian::ClansManager::LogEvent(int iTribeIndex, String::Basic sEvent) {
    throw "TODO: reconstruct 0x263c5c0";
}
// XP2 pending 0x2638c40
GameCore::BarbarianTribeTypes GameCore::Barbarian::ClansManager::SelectTribeTypeForPlot(GameCore::Map::Plot::Instance * pkPlot) const {
    throw "TODO: reconstruct 0x2638c40";
}
// XP2 pending 0x2638d60
int GameCore::Barbarian::ClansManager::GetTribePriorityForPlot(GameCore::BarbarianTribeTypes eTribeType, GameCore::Map::Plot::Instance * pkPlot) const {
    throw "TODO: reconstruct 0x2638d60";
}
// XP2 pending 0x2638ec0
bool GameCore::Barbarian::ClansManager::TestBarbarianTribeMapCondition(GameCore::Definition::BarbarianTribe_MapConditionSet * pkSetInfo, GameCore::Map::Plot::Instance * pkPlot) {
    throw "TODO: reconstruct 0x2638ec0";
}
// XP2 pending 0x263a260
GameCore::TechTypes GameCore::Barbarian::ClansManager::GetBestTechStealForTribe(GameCore::Barbarian::Instance * pkTribe) const {
    throw "TODO: reconstruct 0x263a260";
}
// XP2 pending 0x263c7a0
AutoVariableString GameCore::Barbarian::ClansManager::toString() const {
    throw "TODO: reconstruct 0x263c7a0";
}
// XP2 pending 0x263b250
void GameCore::Barbarian::ClansManager::OnTribeClaimedUniqueUnit(GameCore::Barbarian::Instance * pkTribe, GameCore::UnitTypes eUnit) {
    throw "TODO: reconstruct 0x263b250";
}
// XP2 pending 0x263b140
void GameCore::Barbarian::ClansManager::OnTribeStoleTech(GameCore::Barbarian::Instance * pkTribe, GameCore::TechTypes eTech) {
    throw "TODO: reconstruct 0x263b140";
}
// XP2 pending 0x263b360
void GameCore::Barbarian::ClansManager::OnTribeConvertedToCiv(GameCore::Barbarian::Instance * pkTribe, GameCore::PlayerTypes ePlayer) {
    throw "TODO: reconstruct 0x263b360";
}
// XP2 pending 0x263c460
void GameCore::Barbarian::ClansManager::OnGameTurnEnded(uint uiCurrentTurn) {
    throw "TODO: reconstruct 0x263c460";
}
// XP2 pending 0x26376a0
void GameCore::Barbarian::ClansManager::InitializeLogging() {
    throw "TODO: reconstruct 0x26376a0";
}
// XP2 pending 0x2638560
void GameCore::Barbarian::ClansManager::LogStats() {
    throw "TODO: reconstruct 0x2638560";
}
#endif // XP2 scaffold
