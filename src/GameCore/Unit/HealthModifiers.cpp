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
namespace {

bool read_territory(std::string_view type, Territory& result) {
    if (type == "ALL") result = Territory::all;
    else if (type == "FRIENDLY") result = Territory::friendly;
    else if (type == "NEUTRAL") result = Territory::neutral;
    else if (type == "ENEMY") result = Territory::enemy;
    else return false;
    return true;
}

} // namespace

} // namespace Simulation::Combat

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2358080
bool AdjustUnitHeal::Initialize(std::optional<Simulation::Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2358100
bool AdjustUnitHeal::Apply(Simulation::Combat::MeleeUnit& unit, Simulation::Combat::HealthEffects& effects) const {
    if (unit.damage > 0) unit.SetDamage(std::max(0, Simulation::add(unit.damage, Simulation::negate(amount))), effects);
    return false;
}

// Linux XP2 RVA 0x2358140
bool AdjustUnitHeal::Remove(Simulation::Combat::MeleeUnit&) const { return false; }

// Linux XP2 RVA 0x2358150
bool AdjustUnitHeal::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2358180
bool AdjustUnitHealingModifiers::Initialize(std::optional<Simulation::Int> amount_q8, std::string_view type) {
    amount = amount_q8.value_or(0) >> 8;
    return Simulation::Combat::read_territory(type, territory);
}

// Linux XP2 RVA 0x23583b0
bool AdjustUnitHealingModifiers::Apply(Simulation::Combat::MeleeUnit* unit) const {
    if (unit) unit->ChangeTerritoryHealing(territory, amount);
    return true;
}

// Linux XP2 RVA 0x23583d0
bool AdjustUnitHealingModifiers::Remove(Simulation::Combat::MeleeUnit* unit) const {
    if (unit) unit->ChangeTerritoryHealing(territory, Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2358410
bool AdjustUnitHealingReligionModifiers::Initialize(std::optional<Simulation::Int> amount_q8, std::string_view type) {
    amount = amount_q8.value_or(0) >> 8;
    return Simulation::Combat::read_territory(type, territory);
}

// Linux XP2 RVA 0x2358640
bool AdjustUnitHealingReligionModifiers::Apply(Simulation::Combat::MeleeUnit* unit) const {
    if (unit) unit->ChangeTerritoryHealingReligion(territory, amount);
    return true;
}

// Linux XP2 RVA 0x2358660
bool AdjustUnitHealingReligionModifiers::Remove(Simulation::Combat::MeleeUnit* unit) const {
    if (unit) unit->ChangeTerritoryHealingReligion(territory, Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a38e0
bool AdjustCityReligiousHeal::Initialize(std::optional<Simulation::Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a3960
bool AdjustCityReligiousHeal::Apply(GameCore::City::Religion& city) const {
    city.ChangeExtraReligiousHeal(amount);
    return true;
}

// Linux XP2 RVA 0x23a3980
bool AdjustCityReligiousHeal::Remove(GameCore::City::Religion& city) const {
    city.ChangeExtraReligiousHeal(Simulation::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a4600
bool AdjustDisableHealing::Initialize(std::optional<bool> disabled, std::optional<bool> abroad) {
    disable = disabled.value_or(false);
    foreign = abroad.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23a4690
bool AdjustDisableHealing::Apply(Simulation::Combat::PlayerHealing& player) const {
    if (foreign) player.SetNoForeignHeal(disable);
    else player.SetNoNeutralHeal(disable);
    return true;
}

// Linux XP2 RVA 0x23a46d0
bool AdjustDisableHealing::Remove(Simulation::Combat::PlayerHealing& player) const {
    if (foreign) player.SetNoForeignHeal(!disable);
    else player.SetNoNeutralHeal(!disable);
    return true;
}

// Linux XP2 RVA 0x23a4720
bool AdjustDisableHealing::SupportsRemove() const { return true; }

} // namespace GameEffects::Effects

namespace Simulation::Combat {

// Linux XP2 RVA 0x2423e70
void SetHealAfterAction(Simulation::Movement::Unit& unit, bool value) { unit.can_heal_after_action = value; }

// Linux XP2 RVA 0x26b0c80
bool CanHealAfterAction(const Simulation::Movement::Unit& unit) { return unit.can_heal_after_action; }

} // namespace Simulation::Combat

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236b9c0
bool GrantHealAfterAction::Apply(Simulation::Movement::Unit& unit) const {
    Simulation::Combat::SetHealAfterAction(unit, true);
    return true;
}

// Linux XP2 RVA 0x236b9e0
bool GrantHealAfterAction::Remove(Simulation::Movement::Unit& unit) const {
    Simulation::Combat::SetHealAfterAction(unit, false);
    return true;
}

// Linux XP2 RVA 0x236ba00
bool GrantHealAfterAction::SupportsRemove() const { return false; }

} // namespace GameEffects::Effects

namespace Simulation::Combat {

// Linux XP2 RVA 0x2422dd0
void ChangePostCombatHeal(RangedOperations::Actor& actor, Int delta) {
    actor.post_combat_heal = add(actor.post_combat_heal, delta);
}

} // namespace Simulation::Combat

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235a150
bool AdjustUnitPostCombatHeal::Initialize(std::optional<Simulation::Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x235a1d0
bool AdjustUnitPostCombatHeal::Apply(Simulation::RangedOperations::Actor& actor) const {
    Simulation::Combat::ChangePostCombatHeal(actor, amount);
    return true;
}

// Linux XP2 RVA 0x235a1f0
bool AdjustUnitPostCombatHeal::Remove(Simulation::RangedOperations::Actor& actor) const {
    Simulation::Combat::ChangePostCombatHeal(actor, Simulation::negate(amount));
    return true;
}

} // namespace GameEffects::Effects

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

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a38c0
const char* AdjustCityReligiousHeal::GetTypeName() { return "EFFECT_ADJUST_CITY_RELIGIOUS_HEAL"; }

// Linux XP2 RVA 0x23a38d0
void AdjustCityReligiousHeal::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x257d850
void AdjustCityReligiousHeal::Construct() {
    /* XP2 assembly
    0x257d850: push   rbx
    0x257d851: mov    rbx,rdi
    0x257d854: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257d859: mov    rax,QWORD PTR [rip+0x1589f78]        # 3b077d8 <vtable for GameEffects::Effects::AdjustCityReligiousHeal+0xb6760>
    0x257d860: add    rax,0x10
    0x257d864: mov    QWORD PTR [rbx],rax
    0x257d867: pop    rbx
    0x257d868: ret
    */
    ::xp2::unimplemented(0x257d850);
}

// Linux XP2 RVA 0x23a45e0
const char* AdjustDisableHealing::GetTypeName() { return "EFFECT_ADJUST_DISABLE_HEALING"; }

// Linux XP2 RVA 0x23a45f0
void AdjustDisableHealing::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2580910
void AdjustDisableHealing::Construct() {
    /* XP2 assembly
    0x2580910: push   rbx
    0x2580911: mov    rbx,rdi
    0x2580914: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2580919: mov    rax,QWORD PTR [rip+0x15917f0]        # 3b12110 <vtable for GameEffects::Effects::AdjustDisableHealing+0xc0b18>
    0x2580920: add    rax,0x10
    0x2580924: mov    QWORD PTR [rbx],rax
    0x2580927: pop    rbx
    0x2580928: ret
    */
    ::xp2::unimplemented(0x2580910);
}

// Linux XP2 RVA 0x2358060
const char* AdjustUnitHeal::GetTypeName() { return "EFFECT_ADJUST_UNIT_HEAL"; }

// Linux XP2 RVA 0x2358070
void AdjustUnitHeal::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24bc2d0
void AdjustUnitHeal::Construct() {
    /* XP2 assembly
    0x24bc2d0: push   rbx
    0x24bc2d1: mov    rbx,rdi
    0x24bc2d4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bc2d9: mov    rax,QWORD PTR [rip+0x164ac28]        # 3b06f08 <vtable for GameEffects::Effects::AdjustUnitHeal+0xc3cf0>
    0x24bc2e0: add    rax,0x10
    0x24bc2e4: mov    QWORD PTR [rbx],rax
    0x24bc2e7: pop    rbx
    0x24bc2e8: ret
    */
    ::xp2::unimplemented(0x24bc2d0);
}

// Linux XP2 RVA 0x2358160
const char* AdjustUnitHealingModifiers::GetTypeName() { return "EFFECT_ADJUST_UNIT_HEALING_MODIFIERS"; }

// Linux XP2 RVA 0x2358170
void AdjustUnitHealingModifiers::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24bc830
void AdjustUnitHealingModifiers::Construct() {
    /* XP2 assembly
    0x24bc830: push   rbx
    0x24bc831: mov    rbx,rdi
    0x24bc834: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bc839: mov    rax,QWORD PTR [rip+0x16590d0]        # 3b15910 <vtable for GameEffects::Effects::AdjustUnitHealingModifiers+0xd2658>
    0x24bc840: add    rax,0x10
    0x24bc844: mov    QWORD PTR [rbx],rax
    0x24bc847: pop    rbx
    0x24bc848: ret
    */
    ::xp2::unimplemented(0x24bc830);
}

// Linux XP2 RVA 0x23583f0
const char* AdjustUnitHealingReligionModifiers::GetTypeName() { return "EFFECT_ADJUST_UNIT_HEALING_RELIGION_MODIFIERS"; }

// Linux XP2 RVA 0x2358400
void AdjustUnitHealingReligionModifiers::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24bcd90
void AdjustUnitHealingReligionModifiers::Construct() {
    /* XP2 assembly
    0x24bcd90: push   rbx
    0x24bcd91: mov    rbx,rdi
    0x24bcd94: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bcd99: mov    rax,QWORD PTR [rip+0x1654078]        # 3b10e18 <vtable for GameEffects::Effects::AdjustUnitHealingReligionModifiers+0xcdac0>
    0x24bcda0: add    rax,0x10
    0x24bcda4: mov    QWORD PTR [rbx],rax
    0x24bcda7: pop    rbx
    0x24bcda8: ret
    */
    ::xp2::unimplemented(0x24bcd90);
}

// Linux XP2 RVA 0x235a130
const char* AdjustUnitPostCombatHeal::GetTypeName() { return "EFFECT_ADJUST_UNIT_POST_COMBAT_HEAL"; }

// Linux XP2 RVA 0x235a140
void AdjustUnitPostCombatHeal::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c5400
void AdjustUnitPostCombatHeal::Construct() {
    /* XP2 assembly
    0x24c5400: push   rbx
    0x24c5401: mov    rbx,rdi
    0x24c5404: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c5409: mov    rax,QWORD PTR [rip+0x1646790]        # 3b0bba0 <vtable for GameEffects::Effects::AdjustUnitPostCombatHeal+0xc78a8>
    0x24c5410: add    rax,0x10
    0x24c5414: mov    QWORD PTR [rbx],rax
    0x24c5417: pop    rbx
    0x24c5418: ret
    */
    ::xp2::unimplemented(0x24c5400);
}

// Linux XP2 RVA 0x236b9a0
const char* GrantHealAfterAction::GetTypeName() { return "EFFECT_GRANT_HEAL_AFTER_ACTION"; }

// Linux XP2 RVA 0x236b9b0
void GrantHealAfterAction::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e8c50
void GrantHealAfterAction::Construct() {
    /* XP2 assembly
    0x24e8c50: push   rbx
    0x24e8c51: mov    rbx,rdi
    0x24e8c54: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24e8c59: mov    rax,QWORD PTR [rip+0x1625370]        # 3b0dfd0 <vtable for GameEffects::Effects::GrantHealAfterAction+0xc57c8>
    0x24e8c60: add    rax,0x10
    0x24e8c64: mov    QWORD PTR [rbx],rax
    0x24e8c67: pop    rbx
    0x24e8c68: ret
    */
    ::xp2::unimplemented(0x24e8c50);
}

} // namespace GameEffects::Effects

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
