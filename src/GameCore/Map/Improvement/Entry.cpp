#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/City/Founding.hpp"
#include "Simulation/Movement/Relations.hpp"
#include "Simulation/TurnUnit.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Map/Improvement/Entry.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"

#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Goody_Hut.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation {

std::int32_t PlotYield::Plot::GetImprovementType() const {
    return improvement;
}

}

namespace GameCore::Map::Plot {

std::int32_t CityAttributes::GetImprovementOwner() const {
    return improvement_owner;
}

} // namespace GameCore::Map::Plot

namespace Simulation {

bool PlotYield::Plot::IsImprovementPillaged() const {
    return pillaged;
}

// Linux XP2 RVA 0x263d310
bool PlotYield::Improvement::IsGoody() const {
    return goody;
}

// Linux XP2 RVA 0x2bca510
bool PlotYield::Plot::IsGoodyHut(const GameCore::AI::ValueManager& defs) const {
    const auto type = GetImprovementType();
    return type >= 0 && type < std::ssize(defs.improvements) && defs.improvements[type].IsGoody();
}

}

namespace GameCore::Definition {

// Linux XP2 RVA 0x28325a0
bool Improvement_XP2::IsBarbarianCamp() const {
    return camp;
}

// Linux XP2 RVA 0x2bec0e0
bool Improvement_XP2::IsRemoveOnEntry() const {
    return remove_on_entry;
}

// Linux XP2 RVA 0x263dac0
std::int32_t Improvement_XP2::GetDispersalGold() const {
    return dispersal_gold;
}

// Linux XP2 RVA 0x263d1d0
std::uint32_t Improvement_XP2::GetImprovementOnRemoveHash() const {
    return on_remove;
}

} // namespace GameCore::Definition

namespace GameCore::Map::Improvement {

// Linux XP2 RVA 0x2a3d0b0
std::int32_t Builder::GetBarbarianCampImprovement() const {
    for (Simulation::Builder::Id i = 0; i < std::ssize(definitions); ++i)
        if (definitions[i].IsBarbarianCamp()) return i;
    return -1;
}

} // namespace GameCore::Map::Improvement

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c27420
bool Instance::IsBarbarian(const Simulation::Initialization::Initializer& game) const {
    return game.IsBarbarian(owner);
}

} // namespace GameCore::Unit

namespace Simulation {

// Linux XP2 RVA 0x200ddf0
bool Initialization::UnitType::IsMakeTradeRoute() const {
    return trader;
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x263d2f0
ImprovementTypes Instance::GetModifiedGoody(ImprovementTypes improvement) const {
    return unsigned(improvement) < hut_replacements.size()
        ? ImprovementTypes(hut_replacements[int(improvement)]) : ImprovementTypes(-1);
}

// Linux XP2 RVA 0x263dad0
std::int32_t Treasury::GetGoldDispersalForImprovmenet(std::int32_t type) const {
    const auto& values = m_axGoldDispersalChange.m_value;
    return unsigned(type) < values.size() ? values[type].raw : 0;
}

// Linux XP2 RVA 0x263d2e0
std::int32_t Religion::GetFaithFromDispersal() const {
    return m_iFaithFromDispersal.m_value;
}

} // namespace GameCore::Player

namespace Simulation {

// Linux XP2 RVA 0x263d330
std::int32_t Initialization::GrantPlayer::GetHealingFromDispersal() const {
    return dispersal_healing;
}

namespace ImprovementEntry {
namespace {
Id add(Id a, Id b) { return static_cast<Id>(static_cast<Hash>(a) + static_cast<Hash>(b)); }
Id whole(Id amount) { return static_cast<Id>(static_cast<Hash>(amount) << 8); }
} // namespace

// Linux XP2 RVA 0x2bebd00
void Rules::HandleImprovementVisUpdates(const Plot* plot, Id change) {
    if (!plot) return;
    const auto type = build.yields.plots.at(plot->index).GetImprovementType();
    if (type < 0 || type >= std::ssize(build.definitions) || build.definitions[type].track_visibility <= 0) return;
    const auto* current = build.yields.map.GetPlot(plot->location);
    if (!current) return;
    auto& tile = build.yields.plots.at(current->index);
    std::optional<GameCore::Map::Plot::Instance> view;
    if (auto* map = build.game.grants.game.GetMap()) view.emplace(map->GetTerrainBuilder(), *current);
    constexpr auto key = static_cast<Data::VariantKey>(GameCore::Map::Improvement::Properties::Types::VisibilityState);
    const auto* state = view ? view->GetImprovement().GetProperties().FindVariant(key)
                             : tile.GetDynamicProperties(PlotYield::improvement_properties).FindVariant(key);
    const auto previous = state ? state->AsInt() : 0;
    const auto sum = add(previous, change);
    auto* edit = view ? &view->EditImprovement().EditProperties()
                      : tile.EditDynamicProperties(PlotYield::improvement_properties);
    if (!edit) throw std::logic_error("invalid improvement properties");
    edit->SetVariant(key, std::max(0, sum));
    // Branches at 0x2bebe1d and 0x2bebe56 test the sum before saturation.
    if (visibility_report && !previous != !sum)
        visibility_report(*current, previous ? 0xb973bf06u : 0x6461324au);
}

// Linux XP2 RVA 0x2bebfa0
void Rules::ApplyDamageAt(Damage& damage, const Plot* other, const Plot& center, Id player, Id change) {
    if (!other) return;
    const auto& tile = build.yields.plots.at(other->index);
    const auto type = tile.GetImprovementType();
    if (type == -1) return;
    const Id owner = build.game.plots.at(other->index).GetImprovementOwner();
    if (owner == -1 || tile.IsImprovementPillaged()) return;
    const auto& target = build.game.grants.game.processor.players.at(owner);
    if (!target.valid || !target.alive || !relations.IsAtWar(player, owner)) return;
    if (type < 0 || type >= std::ssize(build.definitions)) return;
    const auto& def = build.definitions[type];
    const Id points = other->location == center.location ? def.damage : def.adjacent_damage;
    if (points <= 0) return;
    damage.total = add(damage.total, points);
    auto& subtotal = damage.by_owner.at(owner);
    subtotal = add(subtotal, points);
    HandleImprovementVisUpdates(other, change);
}

// Linux XP2 RVA 0x2beb550
Id Rules::UnitTakeMovementDamage(TurnUnit* unit, PlotCoord previous) {
    if (!unit || unit->IsDelayedDeath()) return 0;
    const auto& map = build.yields.map;
    const auto* current = map.GetPlot(unit->location);
    const auto* prior = map.GetPlot(previous);
    if (!current || !prior) return 0;
    Damage damage;
    const auto owner = unit->movement.owner;
    auto scan = [&](const Plot& center, Id change) {
        map.IterateNeighbors(center.location.x, center.location.y, 1, [&](const Plot* other) {
            ApplyDamageAt(damage, other, center, owner, change);
        });
    };
    scan(*current, 1);
    Combat::ChangeDamage(unit->health, damage.total, -1, health);
    for (Id id : build.game.grants.game.lists.alive) {
        const Id amount = damage.by_owner.at(id);
        if (amount > 0 && damage_signal) damage_signal(*unit, id, amount);
    }
    scan(*prior, -1);
    if (damage.total != 0) unit->movement_plot = current->index;
    return damage.total;
}

// Linux XP2 RVA 0x2bea9e0
bool Rules::UnitActivateImprovement(GameCore::Unit::Instance* unit, const Plot* plot) {
    const auto camp = build.GetBarbarianCampImprovement();
    auto& grants = build.game.grants;
    auto& game = grants.game;
    if (!plot) return false;
    const auto& tile = build.yields.plots.at(plot->index);
    const Id owner = unit ? unit->owner : tile.owner;
    if (owner == -1 || (unit ? unit->IsBarbarian(game) : game.IsBarbarian(owner))) return false;
    const auto type = tile.GetImprovementType();
    if (type == -1) return false;
    const auto& definition = build.definitions.at(type);
    const auto active = [&] {
        return game.capability_manager ? GameCore::Barbarian::ClansManager::IsActive(*game.capability_manager) : clans_active;
    };
    if (unit && type == camp && active()) {
        if (clans) {
            TurnUnit actor{grants.State(owner).movement.units.at(unit->id), unit->health, unit->operations,
                           {}, nullptr, unit->operations.location, unit->type, -1, game.IsHuman(owner)};
            clans->OnUnitEnterBarbarianCamp(&actor, plot);
        } else {
            if (!enter_camp) throw std::logic_error("missing clan entry handler");
            enter_camp(*unit, *plot);
        }
        return true;
    }
    if (!definition.IsRemoveOnEntry() && (unit || type != camp)) return false;
    auto& player = grants.State(owner);
    const auto* live = grants.game.GetPlayer(owner);
    const auto modified = live ? int(live->GetModifiedGoody(GameCore::ImprovementTypes(type))) : -1;
    const auto& defs = build.yields.defs;
    auto goody = [&] {
        return tile.IsGoodyHut(defs) || (modified != -1 && defs.improvements.at(modified).IsGoody());
    };
    if (goody() && !game.IsMajor(owner)) return false;
    if (unit && unit->type >= 0 && unit->type < std::ssize(grants.types)) {
        const auto& def = grants.types[unit->type];
        if (def.IsMakeTradeRoute() || def.religious_all) return false;
    }
    if (activated) activated(unit, *plot, type);
    if (goody()) {
        const auto reward = modified == -1 ? type : modified;
        if (auto* hut = villages.at(owner)) {
            const Village::Plot site{plot->location, tile.owner, tile.city_id};
            hut->ApplyGoodyHut(unit, &site, reward);
        } else {
            if (!village) throw std::logic_error("missing village reward handler");
            village(unit, *plot, reward);
        }
    }
    const Id bonus = player.treasury.GetGoldDispersalForImprovmenet(type) >> 8;
    Id gold = add(definition.GetDispersalGold(), bonus);
    if (gold && (unit || !active())) {
        if (unit) gold = grants.AdjustForGameSpeed(gold);
        player.treasury.ChangeGoldBalance(whole(gold));
        Id faith = player.religion.GetFaithFromDispersal();
        if (unit) faith = grants.AdjustForGameSpeed(faith);
        if (faith > 0) player.religion.ChangeFaithBalance(whole(faith), grants.faith, grants.faith_effects);
        if (unit) {
            const Id healing = live && live->IsInitialized()
                ? live->modifiers.healing_from_dispersal : player.GetHealingFromDispersal();
            if (healing > 0) unit->health.ChangeDamage(-healing, health);
        }
    }
    const auto& site = build.game.plots.at(plot->index);
    if (removed && (unit || site.purchased))
        removed(unit, *plot, type, site.GetImprovementOwner(), gold);
    build.SetImprovementType(plot, -1, -1, -1, false);
    if (!unit) return true;
    if (type == camp && stats.at(owner)) stats[owner]->ChangeBarbarianCampsCleared(1);
    game.GetSignals().improvement_destroyed_by_unit.Emit(type, unit);
    if (cleared) cleared(type, *unit);
    const Hash replacement = definition.GetImprovementOnRemoveHash();
    if (replacement) {
        const Id next = build.GetImprovementReference(static_cast<Id>(replacement));
        if (next != -1) build.SetImprovementType(plot, next, -1, -1, false);
    }
    return true;
}

// Linux XP2 RVA 0x2bea990
void Rules::UnitMoved(GameCore::Unit::Instance& unit, PlotCoord previous) {
    UnitActivateImprovement(&unit, build.yields.map.GetPlot(unit.operations.location));
    auto& movement = build.game.grants.State(unit.owner).movement.units.at(unit.id);
    TurnUnit actor{movement, unit.health, unit.operations, {}, nullptr, unit.operations.location, unit.type};
    UnitTakeMovementDamage(&actor, previous);
}

void Rules::placed(Id owner, Simulation::Movement::Id unit, PlotCoord previous) {
    UnitMoved(build.game.grants.State(owner).units.at(unit), previous);
}

} // namespace ImprovementEntry
} // namespace Simulation
