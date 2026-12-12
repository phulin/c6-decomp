#include "c6/heroes.hpp"

#include "c6/fortify.hpp"
#include "c6/turn.hpp"

namespace c6 {

static std::int32_t add_strength(std::int32_t old, std::int32_t delta) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(old) + delta);
}

// Linux XP2 RVA 0x2422690
void TurnUnit::ChangeCombatStrengthModifier(std::int32_t amount) {
    health.combat_modifier = add_strength(health.combat_modifier, amount);
}

// Linux XP2 RVA 0x24226a0
void TurnUnit::ChangeRangedStrengthModifier(std::int32_t amount) {
    ranged_modifier = add_strength(ranged_modifier, amount);
}

namespace heroes {

// Linux XP2 RVA 0x2655200
bool Manager::IsActive() const {
    return enabled; // Capability 0x82ef2304.
}

// Linux XP2 RVA 0x26560b0
bool Manager::IsAllowedToUse(Int player) const {
    if (!IsActive()) return false;
    if (multiplayer ? !human.contains(player) : local == -1) return true;
    const auto it = allowances.find(player);
    if (it == allowances.end()) return false;
    return it->second == 1 || (multiplayer && it->second == 2);
}

// Linux XP2 RVA 0x2659b00
Int Manager::CalculateLoyaltyChangePerTurn(const identity::CulturalIdentity& city,
                                           TurnUnit* unit) const {
    const auto* map = context.map;
    if (!unit || !map || !IsAllowedToUse(unit->health.owner) || !unit->health.hero) return 0;
    const auto* def = Hero{unit, *this}.GetClassDefinition();
    if (!def || def->radius <= 0 || !def->loyalty) return 0;
    const Int distance = map->GetPlotDistance(map->GetPlotIndex(unit->location),
                                              map->GetPlotIndex(city.location));
    if (distance > def->radius) return 0;
    return static_cast<Int>(static_cast<std::uint32_t>(def->loyalty) << 8);
}

// Linux XP2 RVA 0x265afc0
Int Hero::GetClass() const {
    return unit->hero_class;
}

// Linux XP2 RVA 0x2c1bd10
const Definition* Hero::GetClassDefinition() const {
    const auto it = manager.classes.find(GetClass());
    return it == manager.classes.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x2c1bdc0
void Hero::DoEndTurn() {
    if (!unit) return;
    const auto& ctx = manager.context;
    const auto maximum = static_cast<Int>(static_cast<std::uint32_t>(ctx.rules.maximum) << 8);
    for (const auto& player : ctx.alive) {
        const auto it = manager.cities.find(player.id);
        if (it == manager.cities.end()) continue;
        for (auto* city : it->second) {
            if (city->IsAlwaysFullyLoyal(ctx) || city->GetLoyalty() >= maximum) continue;
            const auto change = manager.CalculateLoyaltyChangePerTurn(*city, unit);
            if (!change) continue;
            city->ChangeLoyalty(ctx, change);
            if (manager.report) manager.report(*city, change >> 8);
        }
    }

    if (const auto delta = unit->hero_strength_per_turn) {
        unit->ChangeCombatStrengthModifier(delta);
        if (unit->movement.ranged_combat > 0) unit->ChangeRangedStrengthModifier(delta);
    }
    if (unit->hero_fortify) fortify::SetFortifyTurns(unit->operations, manager.fortify_max);
}

} // namespace heroes
} // namespace c6
