#include "Simulation/FoundCity/Parameters.hpp"
#include "GameCore/Barbarian/Conversion.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "GameCore/Player/Elimination.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Unit/Manager.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation {
namespace {
using Initialization::Id;
using Initialization::Hash;
using Initialization::WeightedChoice;
using Initialization::Step;
} // namespace

}

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x2825f90
const Simulation::TribeName* Instance::GetTribeNameReference(const Manager& manager) const {
    return name < 0 || name >= std::ssize(manager.names) ? nullptr : &manager.names[name];
}

// Linux XP2 RVA 0x263ce60
Simulation::Initialization::Id Instance::GetConversionPoints() const { return conversion; }

// Linux XP2 RVA 0x28281d0
void Instance::SetConversionEnabled(Simulation::TribeConversion& clans, bool enabled) {
    if (enabled == IsConversionEnabled()) return;
    conversion = enabled ? 0 : -1;
    if (clans.validity_report)
        clans.validity_report(enabled ? 0x085098ebu : 0xb0c7744cu, camp, index);
}

} // namespace GameCore::Barbarian

namespace Simulation {

// Linux XP2 RVA 0x2637840
void TribeConversion::Reset() {
    auto& clans = *lifecycle.rules.manager.EditClansManager();
    clans.m_iUniqueUnitClaimCounter = 0;
    clans.m_iConversionPointThreshold = standard_points;
    clans.m_iConversionPointThreshold = players.transfers.cities.grants.AdjustForGameSpeed(clans.m_iConversionPointThreshold);
}

}

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x28284b0
Simulation::Initialization::Id Instance::GetConversionPercent(const Simulation::TribeConversion& clans) const {
    if (!clans.lifecycle.rules.active()) return 0;
    const Simulation::Initialization::Id limit = clans.lifecycle.rules.manager.GetClansManager()->GetConversionPointThreshold();
    return limit > 0 ? static_cast<Simulation::Initialization::Id>(static_cast<Simulation::Initialization::Hash>(conversion) * 100) / limit : 0;
}

} // namespace GameCore::Barbarian

namespace Simulation {

// Linux XP2 RVA 0x263a460
Simulation::Initialization::Id TribeConversion::CountConversionCandidatesAvailable() const {
    return std::ranges::count(players.game.config.slots, 5, &GameCore::Configuration::Player::Instance::status);
}

// Linux XP2 RVA 0x263a4e0
bool TribeConversion::IsTribeValidCityLocation(const GameCore::Barbarian::Instance* tribe) const {
    if (!tribe) return false;
    const auto camp = tribe->GetCampLocation();
    return players.transfers.cities.IsValidFoundLocation(-1, camp.x, camp.y);
}

// Linux XP2 RVA 0x2637a90
bool TribeConversion::CanTribeConvertToMinorCivNow(const GameCore::Barbarian::Instance* tribe) const {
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
void TribeConversion::OnTribeCreated(const GameCore::Barbarian::Instance* tribe) {
    if (!tribe) return;
    RefreshAllTribeConversionValidity();
    if (created_log) created_log(tribe->GetTribeIndex());
}

// Linux XP2 RVA 0x263a190
Simulation::Initialization::Id TribeConversion::GetCurrentEra() const {
    const auto era = int(eras.GetCurrentEra());
    return era == -1 || era == 0 ? eras.GetFirstEra() : era;
}

// Linux XP2 RVA 0x263a560
void TribeConversion::PopulatePlayerStatsFromTribe(Simulation::Initialization::Id owner, const GameCore::Barbarian::Instance* tribe) {
    const auto& manager = lifecycle.rules.manager;
    const auto type = tribe ? tribe->GetTribeType(manager) : -1;
    Simulation::Initialization::Id melee = 0, ranged = 0, bombard = 0;
    if (type != -1) {
        const auto& def = manager.types.at(type);
        const std::array units{tribe->FindBestAvailableUnit(manager, def.melee),
                               tribe->FindBestAvailableUnit(manager, def.ranged),
                               tribe->FindBestAvailableUnit(manager, def.defender),
                               tribe->FindBestAvailableUnit(manager, def.support),
                               tribe->FindBestAvailableUnit(manager, def.siege),
                               tribe->FindBestAvailableUnit(manager, def.scout)};
        for (Simulation::Initialization::Id id : units) {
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
void TribeConversion::ConvertTribeToMinorCiv(GameCore::Barbarian::Instance* tribe) {
    auto& manager = lifecycle.rules.manager;
    if (!tribe || !tribe->GetTribeNameReference(manager)) return;
    const auto name = tribe->GetTribeNameType();
    auto& game = players.game;
    auto& slots = game.config.slots;
    auto slot = std::ranges::find(slots, 5, &GameCore::Configuration::Player::Instance::status);
    if (slot == slots.end()) return;
    const auto owner = static_cast<Simulation::Initialization::Id>(slot - slots.begin());
    const auto camp = tribe->GetCampLocation();
    if (!IsTribeValidCityLocation(tribe)) return;
    const auto* plot = game.map->GetPlot(camp);

    slot->status = 1;
    if (slot_changed) slot_changed(owner);
    // XP2 passes the slot's handicap ID directly, without a global fallback.
    game.ManagerInitializePlayer(owner, static_cast<Simulation::Initialization::Id>(slot->handicap));
    if (!game.players.at(owner).initialized) return;
    players.SetAlive(owner, true);
    game.SetLocation(owner, camp);
    game.players.at(owner).InitializeListeners(game.effects);
    game.SetStartingEra(owner, GetCurrentEra());
    game.effects.Run(Step::player_ai, owner);
    game.players.at(owner).InitializeAiSystems();
    game.players.at(owner).InitializeCivilization();
    PopulatePlayerStatsFromTribe(owner, tribe);
    game.effects.Run(Step::player_signal, owner);
    game.GetSignals().player_initialized.Emit(&game.players.at(owner));
    auto* rules = game.components && game.components->rules
        ? GameCore::Rules::Players::Instance::Get(*game.components->rules) : nullptr;
    (rules ? *rules : players.rules).PlayerIntroduced(game, owner, 0xc6b5c993);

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
    auto& actor = game.players.at(owner);
    if (actor.ai_control && actor.ai_control->owner == &actor && actor.ai_control->IsInitialized())
        actor.GetAiControlManager().InitializePostLoad();
    else
        game.effects.Run(Step::ai_post_load, owner);
    game.GetSignals().barbarian_tribe_converted_to_civ.Emit(tribe, owner);
    if (!game.visibility) throw std::logic_error("clan conversion requires player visibility");
    for (Simulation::Initialization::Id id : game.lists.alive) {
        if (!game.visibility->GetVisibility(id).IsRevealed(camp)) continue;
        contacts.Meet(id, owner, plot, UnitLifetime::empty);
        auto* reports = manager.clans->reports;
        if (game.processor.players.at(id).human && reports && reports->notify)
            reports->notify({0xada8bc3f, id, name, camp, owner});
    }
}

namespace {

bool major_used(const Initialization::Initializer& game, Simulation::Initialization::Hash civilization) {
    return std::ranges::any_of(game.lists.ever_majors, [&](Simulation::Initialization::Id id) {
        const auto key = game.config.slots.at(id).civilization;
        if (key == Initialization::none) return false;
        const auto& definitions = game.config.civilizations;
        const auto match = definitions.find(civilization);
        return match != definitions.end() && (key == civilization || key == static_cast<Simulation::Initialization::Hash>(match->second));
    });
}

} // namespace

// Linux XP2 RVA 0x26389a0
void TribeConversion::RebuildUniqueUnitClaimList() {
    const auto& manager = lifecycle.rules.manager;
    auto& claims = manager.clans->unique_claims;
    claims.clear();
    const auto excluded = GameCore::Utilities::MakeHash("TRAIT_BARBARIAN");
    const auto& units = manager.GetPlayer()->definitions;
    for (Simulation::Initialization::Id i = 0; i < std::ssize(units); ++i) {
        const auto trait = units[i].trait_hash;
        if (!trait || *trait == excluded) continue;
        for (auto [civilization, key] : civilization_traits) {
            if (key == *trait && !major_used(players.game, civilization)) claims.emplace_back().m_eUnitType = GameCore::UnitTypes{i};
        }
    }
}

// Linux XP2 RVA 0x2638980
void TribeConversion::OnGameStarted() {
    if (lifecycle.rules.active()) RebuildUniqueUnitClaimList();
}

// Linux XP2 RVA 0x2639c20
bool TribeConversion::IsUnitAllowedByTribeData(const GameCore::Barbarian::Instance* tribe, Simulation::Initialization::Id unit) const {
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
    Simulation::Initialization::Id count = 0;
    if (it != rosters.end()) {
        for (const auto& [key, record] : it->second.units)
            if (record.GetBarbarianTribeIndex() == index && record.type == unit) ++count;
    }
    return count < row->max_per_tribe;
}

// Linux XP2 RVA 0x2639b50
bool TribeConversion::CanTribeTrainUnit(const GameCore::Barbarian::Instance* tribe, Simulation::Initialization::Id unit) const {
    if (!tribe || unit == -1) return false;
    return lifecycle.rules.manager.clans->GetUniqueUnitClaimTribe(unit) == tribe->GetTribeIndex() ||
           IsUnitAllowedByTribeData(tribe, unit);
}

// Linux XP2 RVA 0x26aea90
Simulation::Initialization::Id TribeConversion::GetUnitEraAvailable(Simulation::Initialization::Id unit) const {
    if (unit == -1) return -1;
    const auto& def = lifecycle.rules.manager.GetPlayer()->definitions.at(unit);
    if (def.tech != -1) return eras.technologies->definitions.at(def.tech).era;
    if (def.civic != -1) return eras.civics->definitions.at(def.civic).era;
    return 0;
}

// Linux XP2 RVA 0x2639ff0
bool TribeConversion::CanTribeClaimUniqueUnit(const GameCore::Barbarian::Instance* tribe, Simulation::Initialization::Id unit) const {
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
    return static_cast<Simulation::Initialization::Hash>(available) >= rows.size() || static_cast<Simulation::Initialization::Hash>(current) >= rows.size() ||
           rows[available].chronology <= rows[current].chronology;
}

// Linux XP2 RVA 0x2639fa0
Simulation::Initialization::Id TribeConversion::CountTribeUniqueUnitClaims(Simulation::Initialization::Id index) const {
    return std::ranges::count(lifecycle.rules.manager.clans->unique_claims, index, &GameCore::Barbarian::UniqueUnitClaimData::m_iTribeIndex);
}

// Linux XP2 RVA 0x263a510
void TribeConversion::ClearTribeUniqueUnitClaim(Simulation::Initialization::Id unit) {
    for (auto& row : lifecycle.rules.manager.clans->unique_claims) {
        if (row.m_eUnitType == GameCore::UnitTypes{unit}) row.m_iTribeIndex = row.m_iTurnClaimed = -1;
    }
}

// Linux XP2 RVA 0x263a1c0
void TribeConversion::TribeClaimUniqueUnit(Simulation::Initialization::Id tribe, Simulation::Initialization::Id claim) {
    auto& manager = lifecycle.rules.manager;
    auto& rows = manager.clans->unique_claims;
    if (tribe < 0 || claim < 0 || claim >= std::ssize(rows)) return;
    auto& row = rows[claim];
    row.m_iTribeIndex = tribe;
    row.m_iTurnClaimed = players.game.GetCurrentGameTurn();
    if (auto* instance = manager.GetTribe(tribe))
        players.game.GetSignals().barbarian_tribe_claimed_unique_unit.Emit(instance, int(row.m_eUnitType));
}

// Linux XP2 RVA 0x26380f0
Simulation::Initialization::Id TribeConversion::SelectNextTribeToClaimUniqueUnit() {
    auto& manager = lifecycle.rules.manager;
    std::vector<WeightedChoice> choices;
    for (const auto& tribe : manager.tribes) {
        if (!tribe.IsAlive()) continue;
        const auto index = tribe.GetTribeIndex();
        choices.push_back({index, std::max(0, 100 / (CountTribeUniqueUnitClaims(index) + 1))});
    }
    if (choices.empty()) return -1;
    const Simulation::Initialization::Id index = players.transfers.cities.grants.ChooseByWeight(choices);
    return manager.GetTribe(index) ? index : -1;
}

// Linux XP2 RVA 0x2638250
bool TribeConversion::AttemptTribeClaimUniqueUnit(const GameCore::Barbarian::Instance& tribe) {
    const auto& manager = lifecycle.rules.manager;
    const auto& units = manager.GetPlayer()->definitions;
    Simulation::Initialization::Id melee = 0, ranged = 0;
    for (Simulation::Initialization::Id i = 0; i < std::ssize(units); ++i) {
        if (!manager.CanTribeTrainUnitNow(tribe.GetTribeIndex(), i)) continue;
        melee = std::max(melee, units[i].combat);
        ranged = std::max(ranged, units[i].ranged_combat);
    }
    if (ranged <= 0 || melee <= 0) return false;
    const Simulation::Initialization::Hash percent = static_cast<Simulation::Initialization::Hash>(strength_range) + 100;
    melee = static_cast<Simulation::Initialization::Id>(melee * percent) / 100;
    ranged = static_cast<Simulation::Initialization::Id>(ranged * percent) / 100;
    std::vector<WeightedChoice> choices;
    const auto& claims = manager.clans->unique_claims;
    for (Simulation::Initialization::Id i = 0; i < std::ssize(claims); ++i) {
        const auto& row = claims[i];
        const auto unit = int(row.m_eUnitType);
        if (unit == -1 || row.m_iTribeIndex >= 0 || !CanTribeClaimUniqueUnit(&tribe, unit)) continue;
        const auto& def = units[unit];
        if (def.combat > melee || def.ranged_combat > ranged) continue;
        const Simulation::Initialization::Id gap = static_cast<Simulation::Initialization::Id>(static_cast<Simulation::Initialization::Hash>(melee) - def.combat);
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
    auto& turns_since_claim = manager.EditClansManager()->m_iUniqueUnitClaimCounter;
    turns_since_claim = static_cast<Simulation::Initialization::Id>(static_cast<Simulation::Initialization::Hash>(turns_since_claim) + 1);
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
    manager.clans->can_train = [this](const GameCore::Barbarian::Instance& tribe, Simulation::Initialization::Id unit) {
        return CanTribeTrainUnit(&tribe, unit);
    };
    if (!lifecycle.rules.active()) return;
    auto& created = manager.tribe_created;
    created = [this, prior = std::move(created)](GameCore::Barbarian::Instance& tribe) {
        if (prior) prior(tribe);
        OnTribeCreated(&tribe);
    };
    manager.clans->BindCityBuilt(*this);
}

} // namespace Simulation
