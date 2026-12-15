#include "GameCore/Barbarian/Instance.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "Simulation/Movement/Plot.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation {
namespace {

using Id = std::int32_t;
constexpr PlotCoord invalid{-9999, -9999};

Id add(Id value, Id delta) {
    return static_cast<Id>(static_cast<std::uint32_t>(value) + delta);
}

} // namespace

Id NpcUnit::GetAIType() const { return ai_type; }

void NpcUnit::SetAIType(Id type) {
    ai_type = type;
    if (record) record->SetAIType(GameCore::UnitAITypes(type));
}

void NpcUnit::SetBarbarianTribeIndex(Id index) {
    tribe = index;
    if (record) record->SetBarbarianTribeIndex(index);
}

}

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x263d420
bool Instance::IsAlive() const { return alive; }

// Linux XP2 RVA 0x2832c90
void Instance::SetAlive(bool value) { alive = value; }

// Linux XP2 RVA 0x2708f30
Simulation::Id Instance::GetTribeNameType() const { return name; }

// Linux XP2 RVA 0x282ef30
Simulation::PlotCoord Manager::GetCampForTribe(Simulation::Id owner, Simulation::Id index) const {
    if (owner != player->id) return Simulation::invalid;
    const auto* tribe = GetTribe(index);
    return tribe && tribe->IsAlive() ? tribe->GetCampLocation() : Simulation::invalid;
}

// Linux XP2 RVA 0x2827500
void Instance::OnUnitDied(const Manager& manager, const GameCore::Unit::Instance& unit) {
    const auto& player = *manager.GetPlayer();
    if (unit.owner != player.id) {
        boldness = Simulation::add(boldness, manager.boldness_per_kill);
        return;
    }
    const auto found = std::ranges::find(player.units, &unit, &Simulation::NpcUnit::record);
    if (found == player.units.end()) throw std::logic_error("missing barbarian unit AI record");
    if ((*found)->GetAIType() == 2) {
        scouts = Simulation::add(scouts, -1);
        turns_since_scout_death = 0;
        boldness = Simulation::add(boldness, manager.boldness_per_scout_lost);
    } else {
        if (player.definitions.at(unit.type).formation_class != 1) military = Simulation::add(military, -1);
        boldness = Simulation::add(boldness, manager.boldness_per_unit_lost);
    }
}

// Linux XP2 RVA 0x282efc0
void Manager::OnCombatOccurred(const GameCore::Unit::Instance* attacker, const GameCore::Unit::Instance* defender) {
    if (!attacker || !defender) return;
    const auto* member = attacker->owner == player->id ? attacker : defender;
    if (member->owner != player->id) return;
    const auto* dead = defender->health.IsDead() ? defender : attacker->health.IsDead() ? attacker : nullptr;
    if (!dead) return;
    const auto index = member->GetBarbarianTribeIndex();
    if (index != -1) tribes.at(index).OnUnitDied(*this, *dead);
}

// Linux XP2 RVA 0x282f910
void Manager::OnPillage(const GameCore::Unit::Instance* unit, Simulation::Id, Simulation::Id, Simulation::Id, Simulation::Id) {
    if (!unit || unit->owner != player->id || unit->GetBarbarianTribeIndex() < 0) return;
    auto& score = tribes.at(unit->GetBarbarianTribeIndex()).raid_score;
    score = Simulation::add(score, 5);
}

// Linux XP2 RVA 0x263af10
void ClansManager::OnTribeDestroyed(const Instance* tribe) {
    if (!tribe) return;
    if (reports && reports->notify) {
        const auto& game = reports->game;
        for (const auto owner : game.lists.alive) {
            if (!game.processor.players.at(owner).human ||
                !game.visibility->GetVisibility(owner).IsRevealed(tribe->GetCampLocation())) continue;
            reports->notify({0x413b5499, owner, tribe->GetTribeNameType(), tribe->GetCampLocation()});
        }
    }
    if (destroyed_log) destroyed_log(tribe->GetTribeIndex());
}

// Linux XP2 RVA 0x282f500
void Manager::OnImprovementDestroyed(const GameCore::Unit::Manager& units, const GameCore::Map::IInstance::Plot& plot,
                                              Simulation::Id, Simulation::Id type, bool) {
    if (ignore_improvement || type != improvement) return;
    --num_camps;
    for (auto& tribe : tribes) {
        if (tribe.camp != plot.location) continue;
        tribe.SetAlive(false);
        for (const auto& key : units.world.grants.occupants.GetUnits(plot.location)) {
            const auto* unit = units.EditUnit(key);
            if (unit && unit->owner != player->id) {
                tribe.rampage_target = unit->owner;
                break;
            }
        }
        for (auto* unit : player->units) {
            if (unit->GetAIType() != 4) continue;
            const auto index = unit->record ? unit->record->GetBarbarianTribeIndex() : unit->tribe;
            if (index == tribe.GetTribeIndex()) unit->SetAIType(3);
        }
        if (clans) clans->OnTribeDestroyed(&tribe);
        if (tribe_destroyed) tribe_destroyed(tribe);
    }
}

// Linux XP2 RVA 0x2830ec0
void Manager::RemoveTribe(GameCore::Map::Improvement::Builder& world, Simulation::Id index) {
    if (index < 0 || index >= std::ssize(tribes)) return;
    for (auto& tribe : tribes) {
        if (tribe.GetTribeIndex() != index) continue;
        const auto* plot = world.yields.map.GetPlot(tribe.camp);
        ignore_improvement = true;
        world.SetImprovementType(plot, -1, -1, -1, false);
        --num_camps;
        ignore_improvement = false;
        tribe.SetAlive(false);
        return;
    }
}

// Linux XP2 RVA 0x2639f60
bool ClansManager::IsClanExcludeUnitType(const Simulation::NpcPlayer& player, Simulation::Id type) const {
    if (type == -1) return true;
    const auto& unit = player.definitions.at(type);
    // Scenario rosters can use a smaller, independently indexed unit list.
    if (!unit.name.empty() && Context::Globals::GetContext() && Context::Globals::GetDefinitions()) {
        const auto* row = Definitions::GetUnitDefinitions().At(type);
        if (row && unit.name == row->GetUnitType()) {
            const auto* property = row->FindProperty(0x850b3362); // CLAN_EXCLUDE_UNIT_TYPE
            return property && bool(*property);
        }
    }
    return unit.clan_excluded;
}

} // namespace GameCore::Barbarian

namespace Simulation {

// Linux XP2 RVA 0x2828b20
bool BribedTerritory::operator()(const Simulation::Movement::Plot* plot, const Simulation::Movement::Unit*,
                                 const Simulation::Movement::UnitDefinition*) const {
    return plot->owner == player;
}

}

namespace GameCore::Barbarian {

// Linux XP2 RVA 0x2827f60
void Instance::ExpelTribeUnitsFromPlayerTerritory(Simulation::TribeLifecycle& lifecycle, Simulation::Id owner) {
    auto& manager = lifecycle.rules.manager;
    const auto& npc = *manager.GetPlayer();
    auto& players = lifecycle.rules.world.game.grants.players;
    const auto found = players.find(npc.id);
    if (found == players.end()) return;
    auto& roster = found->second;
    for (auto& unit : roster.units.Native()) {
        if (unit.GetBarbarianTribeIndex() != index || manager.clans->IsClanExcludeUnitType(npc, unit.type)) continue;
        const auto* plot = npc.world.map.GetPlot(unit.operations.location);
        if (!plot || npc.world.plots.at(plot->index).owner != owner) continue;
        auto& actor = lifecycle.operations(unit);
        Simulation::SkipTurn::MoveExecution movement(actor);
        Simulation::PlotCoord destination = Simulation::invalid;
        const auto& formation = actor.formation->formation;
        const auto& validator = actor.moves->placement_rules
            ? actor.moves->placement_rules->Validator() : actor.moves->validate;
        const auto status = formation.IsValidLocation(roster.movement.units, unit.operations.location,
            0x20, &destination, INT32_MAX, Simulation::BribedTerritory{owner}, validator);
        if (status != 2) continue;
        movement.SetFormation(destination, 1, 0);
        actor.Clear();
        actor.SetActivityType(Simulation::SkipTurn::awake);
    }
}

// Linux XP2 RVA 0x2827ba0
void Instance::ExpelForeignUnitsFromCamp(Simulation::TribeLifecycle& lifecycle) {
    auto& grants = lifecycle.rules.world.game.grants;
    const auto* clans = lifecycle.rules.manager.clans;
    auto* reports = clans ? clans->reports : nullptr;
    for (Simulation::Id layer = 0; layer < grants.occupants.GetLayerCount(); ++layer) {
        const auto& view = grants.occupants.GetUnitsByIndex(camp, layer);
        // Placement and immediate death can erase the current cell.
        const std::vector<GameCore::Player::ComponentID> occupants(view.begin(), view.end());
        for (const auto& key : occupants) {
            auto* unit = lifecycle.lifetime.EditUnit(key);
            if (!unit) throw std::logic_error("missing unit on camp layer");
            if (unit->IsBarbarian(grants.game) && unit->GetBarbarianTribeIndex() == index) continue;
            const auto& owner = grants.game.processor.players.at(unit->owner);
            Simulation::PlotCoord destination = Simulation::invalid;
            const bool moved = grants.IsValidLocation(*unit, camp, 0x20, &destination, 2) == 2;
            if (moved) {
                grants.Set(*unit, destination, false);
                grants.State(unit->owner).movement.FinishUnitMoves(unit->id, grants.reports);
            }
            if (owner.human && reports && reports->notify)
                reports->notify({moved ? 0x1ed7d191u : 0x3f11d594u, unit->owner, name,
                                 moved ? destination : camp, -1, 0, unit->type});
            if (!moved) lifecycle.lifetime.Kill(unit, false, -1);
        }
    }
}

} // namespace GameCore::Barbarian

namespace Simulation {

void TribeLifecycle::Bind(UnitPillage::World* pillage) {
    if (&lifetime.world != &rules.world.game || (pillage && &pillage->build != &rules.world))
        throw std::invalid_argument("tribe listeners require one world");
    if (auto* clans = rules.manager.clans) {
        clans->manager = &rules.manager;
        clans->lifecycle = this;
    }
    auto& destroyed = rules.world.destroyed;
    destroyed = [this, prior = std::move(destroyed)](const GameCore::Map::IInstance::Plot& plot, Id owner, Id type, bool pillaged) {
        if (prior) prior(plot, owner, type, pillaged);
        rules.manager.OnImprovementDestroyed(lifetime, plot, owner, type, pillaged);
    };
    rules.expel = [this](GameCore::Barbarian::Instance& tribe, Id player) {
        tribe.ExpelTribeUnitsFromPlayerTerritory(*this, player);
    };
    if (pillage) {
        auto& signal = pillage->on_pillage;
        signal = [this, prior = std::move(signal)](GameCore::Unit::Instance& unit, Id improvement, Id building, Id district, Id plot) {
            if (prior) prior(unit, improvement, building, district, plot);
            rules.manager.OnPillage(&unit, improvement, building, district, plot);
        };
    }
}

} // namespace Simulation
