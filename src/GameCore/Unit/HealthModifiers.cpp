#include "GameCore/Unit/HealthModifiers.hpp"

#include "GameCore/Player/Governors.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"

#include <algorithm>

namespace Simulation {
namespace {

using Int = std::int32_t;

Int add(Int left, Int right) {
    return static_cast<Int>(static_cast<std::int64_t>(left) + right);
}

Int negate(Int value) {
    return static_cast<Int>(-static_cast<std::int64_t>(value));
}

} // namespace

}

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c2bfe0
void HealthModifiers::Reset(Simulation::Movement::Unit& moving) {
    enemy = neutral = friendly = 0;
    moving.can_heal_after_action = false;
}

// Linux XP2 RVA 0x2c2bff0
void HealthReligionModifiers::Reset() {
    enemy = neutral = friendly = 0;
}

// Linux XP2 RVA 0x2c2c2e0
void HealthModifiers::ChangeUniversalHealing(Simulation::Int delta) {
    enemy = Simulation::add(enemy, delta);
    neutral = Simulation::add(neutral, delta);
    friendly = Simulation::add(friendly, delta);
}

// Linux XP2 RVA 0x2c2c2f0
void HealthModifiers::ChangeFriendlyTerritoryHeal(Simulation::Int delta) {
    friendly = Simulation::add(friendly, delta);
}

// Linux XP2 RVA 0x2c2c300
void HealthModifiers::ChangeNeutralTerritoryHeal(Simulation::Int delta) {
    neutral = Simulation::add(neutral, delta);
}

// Linux XP2 RVA 0x2c2c310
void HealthModifiers::ChangeEnemyTerritoryHeal(Simulation::Int delta) {
    enemy = Simulation::add(enemy, delta);
}

// Linux XP2 RVA 0x2c2c320
void HealthReligionModifiers::ChangeUniversalHealingReligion(Simulation::Int delta) {
    enemy = Simulation::add(enemy, delta);
    neutral = Simulation::add(neutral, delta);
    friendly = Simulation::add(friendly, delta);
}

// Linux XP2 RVA 0x2c2c330
void HealthReligionModifiers::ChangeFriendlyTerritoryHealReligion(Simulation::Int delta) {
    friendly = Simulation::add(friendly, delta);
}

// Linux XP2 RVA 0x2c2c340
void HealthReligionModifiers::ChangeNeutralTerritoryHealReligion(Simulation::Int delta) {
    neutral = Simulation::add(neutral, delta);
}

// Linux XP2 RVA 0x2c2c350
void HealthReligionModifiers::ChangeEnemyTerritoryHealReligion(Simulation::Int delta) {
    enemy = Simulation::add(enemy, delta);
}

} // namespace GameCore::Unit

namespace Simulation::Combat {

// Linux XP2 RVA 0x2c27640
void MeleeUnit::ChangeTerritoryHealing(Territory territory, Int delta) {
    switch (territory) {
    case Territory::all: return healing.ChangeUniversalHealing(delta);
    case Territory::friendly: return healing.ChangeFriendlyTerritoryHeal(delta);
    case Territory::neutral: return healing.ChangeNeutralTerritoryHeal(delta);
    case Territory::enemy: return healing.ChangeEnemyTerritoryHeal(delta);
    default: return;
    }
}

// Linux XP2 RVA 0x2c276c0
void MeleeUnit::ChangeTerritoryHealingReligion(Territory territory, Int delta) {
    switch (territory) {
    case Territory::all: return religious_healing.ChangeUniversalHealingReligion(delta);
    case Territory::friendly: return religious_healing.ChangeFriendlyTerritoryHealReligion(delta);
    case Territory::neutral: return religious_healing.ChangeNeutralTerritoryHealReligion(delta);
    case Territory::enemy: return religious_healing.ChangeEnemyTerritoryHealReligion(delta);
    default: return;
    }
}

// Linux XP2 RVA 0x26b0c70
const GameCore::Unit::HealthModifiers& MeleeUnit::GetHealthModifiers() const { return healing; }

// Linux XP2 RVA 0x2bf5630
const GameCore::Unit::HealthReligionModifiers& MeleeUnit::GetHealthReligionModifiers() const { return religious_healing; }

} // namespace Simulation::Combat

namespace GameCore::Unit {

// Linux XP2 RVA 0x2bf55d0
Simulation::Int HealthModifiers::GetExtraFriendlyHeal() const { return friendly; }

// Linux XP2 RVA 0x2bf55f0
Simulation::Int HealthModifiers::GetExtraEnemyHeal() const { return enemy; }

// Linux XP2 RVA 0x2bf5610
Simulation::Int HealthModifiers::GetExtraNeutralHeal() const { return neutral; }

// Linux XP2 RVA 0x2bf5640
Simulation::Int HealthReligionModifiers::GetExtraFriendlyHealReligion() const { return friendly; }

// Linux XP2 RVA 0x2bf5650
Simulation::Int HealthReligionModifiers::GetExtraEnemyHealReligion() const { return enemy; }

// Linux XP2 RVA 0x2bf5660
Simulation::Int HealthReligionModifiers::GetExtraNeutralHealReligion() const { return neutral; }

} // namespace GameCore::Unit

namespace Simulation {

namespace Combat {

// Linux XP2 RVA 0x24287a0
void PlayerHealing::SetNoForeignHeal(bool value) { no_foreign_heal = value; }

// Linux XP2 RVA 0x24287c0
void PlayerHealing::SetNoNeutralHeal(bool value) { no_neutral_heal = value; }

// Linux XP2 RVA 0x2bf55a0
bool PlayerHealing::IsNoForeignHeal() const { return no_foreign_heal; }

// Linux XP2 RVA 0x2bf55b0
bool PlayerHealing::IsNoNeutralHeal() const { return no_neutral_heal; }

// Linux XP2 RVA 0x2a41fc0
const GameCore::City::Instance* HealingWorld::GetPurchasedByCity(PlotCoord location) const {
    const auto* plot = plots.map.GetPlot(location);
    if (!plot) return nullptr;
    const auto id = TeleportOperations::GetOwningCity(plots.plots.at(plot->index));
    if (!id.IsValid()) return nullptr;
    const auto owner = cities.players.find(id.owner);
    if (owner == cities.players.end()) return nullptr;
    return TeleportOperations::FindCity(owner->second, id.id);
}

// Linux XP2 RVA 0x2bcc770
bool CanAccessResourceForUnitHealing(const HealingResource& resource) {
    return resource.ignores_requirement || add(resource.owned, resource.imported) >= 1;
}

Territory HealingContext::current_territory(Int owner, PlotCoord current) const {
    if (!world || !world->diplomacy) return territory;
    const auto* plot = world->plots.map.GetPlot(current);
    const auto* tile = plot ? &world->cities.plots.at(plot->index) : nullptr;
    return static_cast<Territory>(world->diplomacy->GetDiplomaticTerritory(owner, tile));
}

// A preview can use a different target plot while retaining the current territory.
Int HealingContext::religious_rate(const MeleeUnit& unit, Territory current) const {
    Int district = district_religious_rate;
    Int improvement = 0;
    bool owned = owned_plot;
    if (world) {
        const auto* plot = world->plots.map.GetPlot(location);
        if (!plot) return 0;
        district = RestRepair::GetReligionHealRate(world->plots.map, world->districts, location);
        const auto& tile = world->plots.plots.at(plot->index);
        owned = tile.owner == unit.owner;
        if (owned && !tile.pillaged && static_cast<std::size_t>(tile.improvement) < world->improvement_rates.size())
            improvement = std::max(0, world->improvement_rates[tile.improvement]);
    } else if (owned && !improvement_pillaged) {
        improvement = std::max(0, improvement_religious_rate);
    }
    Int rate = std::max(district, improvement);
    const auto& extra = unit.GetHealthReligionModifiers();
    switch (current) {
    case Territory::friendly: rate = add(rate, extra.GetExtraFriendlyHealReligion()); break;
    case Territory::neutral: rate = add(rate, extra.GetExtraNeutralHealReligion()); break;
    case Territory::enemy: rate = add(rate, extra.GetExtraEnemyHealReligion()); break;
    default: break;
    }
    if (owned && world) {
        if (const auto* buyer = world->GetPurchasedByCity(location))
            rate = add(rate, buyer->faith.GetExtraReligiousHeal());
    }
    return rate;
}

// Linux XP2 RVA 0x2bf4c10
void HealUnit(MeleeUnit* unit, const HealingContext& context, HealthEffects& effects) {
    if (!unit || !unit->eligible_to_heal || unit->delayed_death || !context.has_plot) return;
    const auto* world = context.world;
    const auto* plot = world ? world->plots.map.GetPlot(context.location) : nullptr;
    if (world && !plot) return;

    bool eligible = true;
    if (context.strategic_resource) {
        const auto& resource = *context.strategic_resource;
        eligible = CanAccessResourceForUnitHealing(resource) || resource.owned > 0;
    }
    const auto territory = context.current_territory(unit->owner, context.location);
    if (territory == Territory::enemy && context.restrictions().IsNoForeignHeal()) return;
    if (territory == Territory::neutral && context.restrictions().IsNoNeutralHeal()) return;
    if (!eligible) return;

    Int rate = 0;
    if (unit->naval_domain) {
        const auto& extra = unit->GetHealthModifiers();
        switch (territory) {
        case Territory::friendly: rate = add(20, extra.GetExtraFriendlyHeal()); break;
        case Territory::enemy: rate = extra.GetExtraEnemyHeal(); break;
        case Territory::neutral: rate = extra.GetExtraNeutralHeal(); break;
        default: return;
        }
    } else if (unit->religious_strength > 0) {
        rate = context.religious_rate(*unit, territory);
    } else {
        const auto* tile = world ? &world->plots.plots.at(plot->index) : nullptr;
        const auto& extra = unit->GetHealthModifiers();
        if (territory == Territory::friendly) {
            const bool city = tile ? tile->IsCity(world->plots.defs) : context.city;
            rate = add(city ? 20 : 15, extra.GetExtraFriendlyHeal());
        } else if (territory == Territory::enemy && !unit->embarked) {
            rate = add(5, extra.GetExtraEnemyHeal());
        } else if (territory == Territory::neutral && !unit->embarked) {
            rate = add(10, extra.GetExtraNeutralHeal());
        }
        if (tile && tile->owner == unit->owner) {
            if (const auto* city = world->GetPurchasedByCity(context.location)) {
                const auto it = world->governors.find(city->key.owner);
                if (it != world->governors.end() && it->second) {
                    const auto* governor = it->second->GetAssignedGovernor(city->key);
                    if (governor && governor->IsEstablished()) rate = add(rate, governor->GetExtraHeal());
                }
            }
        }
    }
    if (rate <= 0) return;
    const auto previous = unit->damage;
    unit->ChangeDamage(-rate, effects);
    effects.UnitHealed(*unit, rate, add(previous, negate(unit->damage)));
}

} // namespace Combat

}

namespace GameCore::City {

// Linux XP2 RVA 0x24286a0
void Religion::ChangeExtraReligiousHeal(Simulation::Int delta) {
    extra_religious_heal = Simulation::add(extra_religious_heal, delta);
}

// Linux XP2 RVA 0x2bf5670
Simulation::Int Religion::GetExtraReligiousHeal() const { return extra_religious_heal; }

} // namespace GameCore::City

namespace GameCore::Governor {

// Linux XP2 RVA 0x242b700
void Instance::ChangeExtraHeal(Simulation::Governors::Int delta) { extra_heal = Simulation::add(extra_heal, delta); }

// Linux XP2 RVA 0x2bf56b0
Simulation::Int Instance::GetExtraHeal() const { return extra_heal; }

} // namespace GameCore::Governor

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d0300
bool AdjustExtraHealGovernor::Initialize(std::optional<Simulation::Governors::Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23d0380
bool AdjustExtraHealGovernor::Apply(GameCore::Player::Governors&, GameCore::Governor::Instance& governor) const {
    governor.ChangeExtraHeal(amount);
    return true;
}

// Linux XP2 RVA 0x23d03a0
bool AdjustExtraHealGovernor::Remove(GameCore::Player::Governors&, GameCore::Governor::Instance& governor) const {
    governor.ChangeExtraHeal(Simulation::negate(amount));
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::Combat {

// Linux XP2 RVA 0x2423e70
void SetHealAfterAction(Simulation::Movement::Unit& unit, bool value) { unit.can_heal_after_action = value; }

// Linux XP2 RVA 0x26b0c80
bool CanHealAfterAction(const Simulation::Movement::Unit& unit) { return unit.can_heal_after_action; }

} // namespace Simulation::Combat

namespace Simulation::Combat {

// Linux XP2 RVA 0x2422dd0
void ChangePostCombatHeal(RangedOperations::Actor& actor, Int delta) {
    actor.post_combat_heal = add(actor.post_combat_heal, delta);
}

} // namespace Simulation::Combat

namespace Simulation::Combat {

// Linux XP2 RVA 0x236d660
bool ProposedCombat::PlayerIsAttacking(Int owner) const {
    return (attacker && attacker->owner == owner) || attacking_district_owner == owner;
}

bool CombatQueries::Register(GameEffects::RequirementSystem& system, std::uint32_t type,
                             std::string_view name) const {
    if (name == GameEffects::Requirements::OpponentIsWounded::GetTypeName())
        system.leaf_types[type].create = [q = *this] { return std::make_shared<GameEffects::Requirements::OpponentIsWounded>(q); };
    else if (name == GameEffects::Requirements::PlayerIsAttacking::GetTypeName())
        system.leaf_types[type].create = [q = *this] { return std::make_shared<GameEffects::Requirements::PlayerIsAttacking>(q); };
    else if (name == GameEffects::Requirements::UnitDamageMinimum::GetTypeName())
        system.leaf_types[type].create = [q = *this] { return std::make_shared<GameEffects::Requirements::UnitDamageMinimum>(q); };
    else return false;
    return true;
}

} // namespace Simulation::Combat

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2385df0
std::string_view PlayerIsAttacking::GetTypeName() { return "REQUIREMENT_PLAYER_IS_ATTACKING"; }

// Linux XP2 RVA 0x2385e10
bool PlayerIsAttacking::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    const auto player = queries_.player(parameters.context);
    const auto* combat = queries_.proposal(parameters.subject);
    SetState(player && combat && combat->PlayerIsAttacking(*player)
        ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x237b8b0
std::string_view OpponentIsWounded::GetTypeName() { return "REQUIREMENT_OPPONENT_IS_WOUNDED"; }

// Linux XP2 RVA 0x237b8d0
bool OpponentIsWounded::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    const auto player = queries_.player(parameters.context);
    const auto* combat = queries_.proposal(parameters.subject);
    SetState(player && combat && combat->PlayerIsAttacking(*player) && combat->defender &&
        combat->defender->damage > 0 ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23961b0
std::string_view UnitDamageMinimum::GetTypeName() { return "REQUIREMENT_UNIT_DAMAGE_MINIMUM"; }

// Linux XP2 RVA 0x23961d0
bool UnitDamageMinimum::OnInitialize(const Simulation::Requirements::Parameters& parameters) {
    const auto minimum = queries_.minimum_amount_q8 ? queries_.minimum_amount_q8(parameters).value_or(0) >> 8 : 0;
    const auto* combat = queries_.proposal(parameters.subject);
    if (!combat) return false;
    SetState(combat->defender && combat->defender->damage >= minimum
        ? GameEffects::RequirementState::AlwaysMet : GameEffects::RequirementState::NeverMet);
    return true;
}

} // namespace GameEffects::Requirements

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237b8c0
void OpponentIsWounded::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2514da0
void OpponentIsWounded::Construct() {
    /* XP2 assembly
    0x2514da0: push   rbx
    0x2514da1: mov    rbx,rdi
    0x2514da4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2514da9: mov    rax,QWORD PTR [rip+0x15f2ce0]        # 3b07a90 <vtable for GameEffects::Requirements::OpponentIsWounded+0xbb9a8>
    0x2514db0: add    rax,0x10
    0x2514db4: mov    QWORD PTR [rbx],rax
    0x2514db7: pop    rbx
    0x2514db8: ret
    */
    ::xp2::unimplemented(0x2514da0);
}

// Linux XP2 RVA 0x2385e00
void PlayerIsAttacking::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x252c540
void PlayerIsAttacking::Construct() {
    /* XP2 assembly
    0x252c540: push   rbx
    0x252c541: mov    rbx,rdi
    0x252c544: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x252c549: mov    rax,QWORD PTR [rip+0x15eb688]        # 3b17bd8 <vtable for GameEffects::Requirements::PlayerIsAttacking+0xcb0b0>
    0x252c550: add    rax,0x10
    0x252c554: mov    QWORD PTR [rbx],rax
    0x252c557: pop    rbx
    0x252c558: ret
    */
    ::xp2::unimplemented(0x252c540);
}

// Linux XP2 RVA 0x23961c0
void UnitDamageMinimum::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2555ca0
void UnitDamageMinimum::Construct() {
    /* XP2 assembly
    0x2555ca0: push   rbx
    0x2555ca1: mov    rbx,rdi
    0x2555ca4: call   1e49240 <GameEffects::Requirements::ConstRequirement::ConstRequirement()@plt>
    0x2555ca9: mov    rax,QWORD PTR [rip+0x15c6920]        # 3b1c5d0 <vtable for GameEffects::Requirements::UnitDamageMinimum+0xcdb38>
    0x2555cb0: add    rax,0x10
    0x2555cb4: mov    QWORD PTR [rbx],rax
    0x2555cb7: pop    rbx
    0x2555cb8: ret
    */
    ::xp2::unimplemented(0x2555ca0);
}

} // namespace GameEffects::Requirements
