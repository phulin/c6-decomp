#include "c6/healing.hpp"

#include "c6/governors.hpp"
#include "c6/ranged_operations.hpp"
#include "c6/requirement_system.hpp"
#include "c6/rest_repair.hpp"
#include "c6/teleport_operations.hpp"

#include <algorithm>

namespace c6 {
namespace {

using Int = std::int32_t;

Int add(Int left, Int right) {
    return static_cast<Int>(static_cast<std::int64_t>(left) + right);
}

Int negate(Int value) {
    return static_cast<Int>(-static_cast<std::int64_t>(value));
}

} // namespace

namespace combat {

// Linux XP2 RVA 0x2c2bfe0
void HealingModifiers::Reset(movement::Unit& moving) {
    enemy = neutral = friendly = 0;
    moving.can_heal_after_action = false;
}

// Linux XP2 RVA 0x2c2bff0
void HealthReligionModifiers::Reset() {
    enemy = neutral = friendly = 0;
}

// Linux XP2 RVA 0x2c2c2e0
void HealingModifiers::ChangeUniversalHealing(Int delta) {
    enemy = add(enemy, delta);
    neutral = add(neutral, delta);
    friendly = add(friendly, delta);
}

// Linux XP2 RVA 0x2c2c2f0
void HealingModifiers::ChangeFriendlyTerritoryHeal(Int delta) {
    friendly = add(friendly, delta);
}

// Linux XP2 RVA 0x2c2c300
void HealingModifiers::ChangeNeutralTerritoryHeal(Int delta) {
    neutral = add(neutral, delta);
}

// Linux XP2 RVA 0x2c2c310
void HealingModifiers::ChangeEnemyTerritoryHeal(Int delta) {
    enemy = add(enemy, delta);
}

// Linux XP2 RVA 0x2c2c320
void HealthReligionModifiers::ChangeUniversalHealingReligion(Int delta) {
    enemy = add(enemy, delta);
    neutral = add(neutral, delta);
    friendly = add(friendly, delta);
}

// Linux XP2 RVA 0x2c2c330
void HealthReligionModifiers::ChangeFriendlyTerritoryHealReligion(Int delta) {
    friendly = add(friendly, delta);
}

// Linux XP2 RVA 0x2c2c340
void HealthReligionModifiers::ChangeNeutralTerritoryHealReligion(Int delta) {
    neutral = add(neutral, delta);
}

// Linux XP2 RVA 0x2c2c350
void HealthReligionModifiers::ChangeEnemyTerritoryHealReligion(Int delta) {
    enemy = add(enemy, delta);
}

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
const HealingModifiers& MeleeUnit::GetHealthModifiers() const { return healing; }

// Linux XP2 RVA 0x2bf5630
const HealthReligionModifiers& MeleeUnit::GetHealthReligionModifiers() const { return religious_healing; }

// Linux XP2 RVA 0x2bf55d0
Int HealingModifiers::GetExtraFriendlyHeal() const { return friendly; }

// Linux XP2 RVA 0x2bf55f0
Int HealingModifiers::GetExtraEnemyHeal() const { return enemy; }

// Linux XP2 RVA 0x2bf5610
Int HealingModifiers::GetExtraNeutralHeal() const { return neutral; }

// Linux XP2 RVA 0x2bf5640
Int HealthReligionModifiers::GetExtraFriendlyHealReligion() const { return friendly; }

// Linux XP2 RVA 0x2bf5650
Int HealthReligionModifiers::GetExtraEnemyHealReligion() const { return enemy; }

// Linux XP2 RVA 0x2bf5660
Int HealthReligionModifiers::GetExtraNeutralHealReligion() const { return neutral; }

// Linux XP2 RVA 0x24287a0
void PlayerHealing::SetNoForeignHeal(bool value) { no_foreign_heal = value; }

// Linux XP2 RVA 0x24287c0
void PlayerHealing::SetNoNeutralHeal(bool value) { no_neutral_heal = value; }

// Linux XP2 RVA 0x2bf55a0
bool PlayerHealing::IsNoForeignHeal() const { return no_foreign_heal; }

// Linux XP2 RVA 0x2bf55b0
bool PlayerHealing::IsNoNeutralHeal() const { return no_neutral_heal; }

// Linux XP2 RVA 0x2a41fc0
const found_city::Record* HealingWorld::GetPurchasedByCity(PlotCoord location) const {
    const auto* plot = plots.map.GetPlot(location);
    if (!plot) return nullptr;
    const auto id = teleport_operations::GetOwningCity(plots.plots.at(plot->index));
    if (!id.IsValid()) return nullptr;
    const auto owner = cities.players.find(id.owner);
    if (owner == cities.players.end()) return nullptr;
    return teleport_operations::FindCity(owner->second, id.id);
}

// Linux XP2 RVA 0x2bcc770
bool CanAccessResourceForUnitHealing(const HealingResource& resource) {
    return resource.ignores_requirement || add(resource.owned, resource.imported) >= 1;
}

// A preview can use a different target plot while retaining the current territory.
Int HealingContext::religious_rate(const MeleeUnit& unit, Territory current) const {
    Int district = district_religious_rate;
    Int improvement = 0;
    bool owned = owned_plot;
    if (world) {
        const auto* plot = world->plots.map.GetPlot(location);
        if (!plot) return 0;
        district = rest_repair::GetReligionHealRate(world->plots.map, world->districts, location);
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
    const auto territory = context.territory;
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

} // namespace combat

// Linux XP2 RVA 0x24286a0
void religion::CityReligion::ChangeExtraReligiousHeal(Int delta) {
    extra_religious_heal = add(extra_religious_heal, delta);
}

// Linux XP2 RVA 0x2bf5670
Int religion::CityReligion::GetExtraReligiousHeal() const { return extra_religious_heal; }

// Linux XP2 RVA 0x242b700
void governors::Instance::ChangeExtraHeal(Int delta) { extra_heal = add(extra_heal, delta); }

// Linux XP2 RVA 0x2bf56b0
Int governors::Instance::GetExtraHeal() const { return extra_heal; }

// Linux XP2 RVA 0x23d0300
bool governors::AdjustExtraHealGovernor::Initialize(std::optional<Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23d0380
bool governors::AdjustExtraHealGovernor::Apply(Governors&, Instance& governor) const {
    governor.ChangeExtraHeal(amount);
    return true;
}

// Linux XP2 RVA 0x23d03a0
bool governors::AdjustExtraHealGovernor::Remove(Governors&, Instance& governor) const {
    governor.ChangeExtraHeal(negate(amount));
    return true;
}

namespace combat {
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

// Linux XP2 RVA 0x2358080
bool AdjustUnitHeal::Initialize(std::optional<Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2358100
bool AdjustUnitHeal::Apply(MeleeUnit& unit, HealthEffects& effects) const {
    if (unit.damage > 0) unit.SetDamage(std::max(0, add(unit.damage, negate(amount))), effects);
    return false;
}

// Linux XP2 RVA 0x2358140
bool AdjustUnitHeal::Remove(MeleeUnit&) const { return false; }

// Linux XP2 RVA 0x2358150
bool AdjustUnitHeal::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2358180
bool AdjustUnitHealingModifiers::Initialize(std::optional<Int> amount_q8, std::string_view type) {
    amount = amount_q8.value_or(0) >> 8;
    return read_territory(type, territory);
}

// Linux XP2 RVA 0x23583b0
bool AdjustUnitHealingModifiers::Apply(MeleeUnit* unit) const {
    if (unit) unit->ChangeTerritoryHealing(territory, amount);
    return true;
}

// Linux XP2 RVA 0x23583d0
bool AdjustUnitHealingModifiers::Remove(MeleeUnit* unit) const {
    if (unit) unit->ChangeTerritoryHealing(territory, negate(amount));
    return true;
}

// Linux XP2 RVA 0x2358410
bool AdjustUnitHealingReligionModifiers::Initialize(std::optional<Int> amount_q8, std::string_view type) {
    amount = amount_q8.value_or(0) >> 8;
    return read_territory(type, territory);
}

// Linux XP2 RVA 0x2358640
bool AdjustUnitHealingReligionModifiers::Apply(MeleeUnit* unit) const {
    if (unit) unit->ChangeTerritoryHealingReligion(territory, amount);
    return true;
}

// Linux XP2 RVA 0x2358660
bool AdjustUnitHealingReligionModifiers::Remove(MeleeUnit* unit) const {
    if (unit) unit->ChangeTerritoryHealingReligion(territory, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a38e0
bool AdjustCityReligiousHeal::Initialize(std::optional<Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a3960
bool AdjustCityReligiousHeal::Apply(religion::CityReligion& city) const {
    city.ChangeExtraReligiousHeal(amount);
    return true;
}

// Linux XP2 RVA 0x23a3980
bool AdjustCityReligiousHeal::Remove(religion::CityReligion& city) const {
    city.ChangeExtraReligiousHeal(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a4600
bool AdjustDisableHealing::Initialize(std::optional<bool> disabled, std::optional<bool> abroad) {
    disable = disabled.value_or(false);
    foreign = abroad.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23a4690
bool AdjustDisableHealing::Apply(PlayerHealing& player) const {
    if (foreign) player.SetNoForeignHeal(disable);
    else player.SetNoNeutralHeal(disable);
    return true;
}

// Linux XP2 RVA 0x23a46d0
bool AdjustDisableHealing::Remove(PlayerHealing& player) const {
    if (foreign) player.SetNoForeignHeal(!disable);
    else player.SetNoNeutralHeal(!disable);
    return true;
}

// Linux XP2 RVA 0x23a4720
bool AdjustDisableHealing::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x2423e70
void SetHealAfterAction(movement::Unit& unit, bool value) { unit.can_heal_after_action = value; }

// Linux XP2 RVA 0x26b0c80
bool CanHealAfterAction(const movement::Unit& unit) { return unit.can_heal_after_action; }

// Linux XP2 RVA 0x236b9c0
bool GrantHealAfterAction::Apply(movement::Unit& unit) const {
    SetHealAfterAction(unit, true);
    return true;
}

// Linux XP2 RVA 0x236b9e0
bool GrantHealAfterAction::Remove(movement::Unit& unit) const {
    SetHealAfterAction(unit, false);
    return true;
}

// Linux XP2 RVA 0x236ba00
bool GrantHealAfterAction::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2422dd0
void ChangePostCombatHeal(ranged_operations::Actor& actor, Int delta) {
    actor.post_combat_heal = add(actor.post_combat_heal, delta);
}

// Linux XP2 RVA 0x235a150
bool AdjustUnitPostCombatHeal::Initialize(std::optional<Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x235a1d0
bool AdjustUnitPostCombatHeal::Apply(ranged_operations::Actor& actor) const {
    ChangePostCombatHeal(actor, amount);
    return true;
}

// Linux XP2 RVA 0x235a1f0
bool AdjustUnitPostCombatHeal::Remove(ranged_operations::Actor& actor) const {
    ChangePostCombatHeal(actor, negate(amount));
    return true;
}

// Linux XP2 RVA 0x236d660
bool ProposedCombat::PlayerIsAttacking(Int owner) const {
    return (attacker && attacker->owner == owner) || attacking_district_owner == owner;
}

bool CombatQueries::Register(modifiers::RequirementSystem& system, std::uint32_t type,
                             std::string_view name) const {
    if (name == OpponentIsWounded::GetTypeName())
        system.leaf_types[type].create = [q = *this] { return std::make_shared<OpponentIsWounded>(q); };
    else if (name == PlayerIsAttacking::GetTypeName())
        system.leaf_types[type].create = [q = *this] { return std::make_shared<PlayerIsAttacking>(q); };
    else if (name == UnitDamageMinimum::GetTypeName())
        system.leaf_types[type].create = [q = *this] { return std::make_shared<UnitDamageMinimum>(q); };
    else return false;
    return true;
}

// Linux XP2 RVA 0x2385df0
std::string_view PlayerIsAttacking::GetTypeName() { return "REQUIREMENT_PLAYER_IS_ATTACKING"; }

// Linux XP2 RVA 0x2385e10
bool PlayerIsAttacking::OnInitialize(const requirements::Parameters& parameters) {
    const auto player = queries_.player(parameters.context);
    const auto* combat = queries_.proposal(parameters.subject);
    SetState(player && combat && combat->PlayerIsAttacking(*player)
        ? requirements::AlwaysMet : requirements::NeverMet);
    return true;
}

// Linux XP2 RVA 0x237b8b0
std::string_view OpponentIsWounded::GetTypeName() { return "REQUIREMENT_OPPONENT_IS_WOUNDED"; }

// Linux XP2 RVA 0x237b8d0
bool OpponentIsWounded::OnInitialize(const requirements::Parameters& parameters) {
    const auto player = queries_.player(parameters.context);
    const auto* combat = queries_.proposal(parameters.subject);
    SetState(player && combat && combat->PlayerIsAttacking(*player) && combat->defender &&
        combat->defender->damage > 0 ? requirements::AlwaysMet : requirements::NeverMet);
    return true;
}

// Linux XP2 RVA 0x23961b0
std::string_view UnitDamageMinimum::GetTypeName() { return "REQUIREMENT_UNIT_DAMAGE_MINIMUM"; }

// Linux XP2 RVA 0x23961d0
bool UnitDamageMinimum::OnInitialize(const requirements::Parameters& parameters) {
    const auto minimum = queries_.minimum_amount_q8 ? queries_.minimum_amount_q8(parameters).value_or(0) >> 8 : 0;
    const auto* combat = queries_.proposal(parameters.subject);
    if (!combat) return false;
    SetState(combat->defender && combat->defender->damage >= minimum
        ? requirements::AlwaysMet : requirements::NeverMet);
    return true;
}

} // namespace combat
} // namespace c6

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityReligiousHeal
// XP2 pending 0x2435c10
c6::combat::AdjustCityReligiousHeal::~AdjustCityReligiousHeal() {
    /* XP2 assembly
    0x2435c10: push   rbx
    0x2435c11: mov    rbx,rdi
    0x2435c14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435c19: mov    rdi,rbx
    0x2435c1c: pop    rbx
    0x2435c1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435c10";
}
// XP2 pending 0x257d850
c6::combat::AdjustCityReligiousHeal::AdjustCityReligiousHeal() {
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
    throw "TODO: reconstruct 0x257d850";
}
// XP2 pending 0x23a38c0
const char * c6::combat::AdjustCityReligiousHeal::GetTypeName() {
    /* XP2 assembly
    0x23a38c0: lea    rax,[rip+0xafa701]        # 2e9dfc8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8898>
    0x23a38c7: ret
    */
    throw "TODO: reconstruct 0x23a38c0";
}
// XP2 pending 0x23a38d0
void c6::combat::AdjustCityReligiousHeal::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a38d0: ret
    */
    throw "TODO: reconstruct 0x23a38d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDisableHealing
// XP2 pending 0x2435d60
c6::combat::AdjustDisableHealing::~AdjustDisableHealing() {
    /* XP2 assembly
    0x2435d60: push   rbx
    0x2435d61: mov    rbx,rdi
    0x2435d64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435d69: mov    rdi,rbx
    0x2435d6c: pop    rbx
    0x2435d6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435d60";
}
// XP2 pending 0x2580910
c6::combat::AdjustDisableHealing::AdjustDisableHealing() {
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
    throw "TODO: reconstruct 0x2580910";
}
// XP2 pending 0x23a45e0
const char * c6::combat::AdjustDisableHealing::GetTypeName() {
    /* XP2 assembly
    0x23a45e0: lea    rax,[rip+0xaf9add]        # 2e9e0c4 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8994>
    0x23a45e7: ret
    */
    throw "TODO: reconstruct 0x23a45e0";
}
// XP2 pending 0x23a45f0
void c6::combat::AdjustDisableHealing::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a45f0: ret
    */
    throw "TODO: reconstruct 0x23a45f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitHeal
// XP2 pending 0x24330e0
c6::combat::AdjustUnitHeal::~AdjustUnitHeal() {
    /* XP2 assembly
    0x24330e0: push   rbx
    0x24330e1: mov    rbx,rdi
    0x24330e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24330e9: mov    rdi,rbx
    0x24330ec: pop    rbx
    0x24330ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24330e0";
}
// XP2 pending 0x24bc2d0
c6::combat::AdjustUnitHeal::AdjustUnitHeal() {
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
    throw "TODO: reconstruct 0x24bc2d0";
}
// XP2 pending 0x2358060
const char * c6::combat::AdjustUnitHeal::GetTypeName() {
    /* XP2 assembly
    0x2358060: lea    rax,[rip+0xb40ed0]        # 2e98f37 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3807>
    0x2358067: ret
    */
    throw "TODO: reconstruct 0x2358060";
}
// XP2 pending 0x2358070
void c6::combat::AdjustUnitHeal::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2358070: ret
    */
    throw "TODO: reconstruct 0x2358070";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitHealingModifiers
// XP2 pending 0x2433100
c6::combat::AdjustUnitHealingModifiers::~AdjustUnitHealingModifiers() {
    /* XP2 assembly
    0x2433100: push   rbx
    0x2433101: mov    rbx,rdi
    0x2433104: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433109: mov    rdi,rbx
    0x243310c: pop    rbx
    0x243310d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433100";
}
// XP2 pending 0x24bc830
c6::combat::AdjustUnitHealingModifiers::AdjustUnitHealingModifiers() {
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
    throw "TODO: reconstruct 0x24bc830";
}
// XP2 pending 0x2358160
const char * c6::combat::AdjustUnitHealingModifiers::GetTypeName() {
    /* XP2 assembly
    0x2358160: lea    rax,[rip+0xb40de8]        # 2e98f4f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x381f>
    0x2358167: ret
    */
    throw "TODO: reconstruct 0x2358160";
}
// XP2 pending 0x2358170
void c6::combat::AdjustUnitHealingModifiers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2358170: ret
    */
    throw "TODO: reconstruct 0x2358170";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitHealingReligionModifiers
// XP2 pending 0x2433120
c6::combat::AdjustUnitHealingReligionModifiers::~AdjustUnitHealingReligionModifiers() {
    /* XP2 assembly
    0x2433120: push   rbx
    0x2433121: mov    rbx,rdi
    0x2433124: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433129: mov    rdi,rbx
    0x243312c: pop    rbx
    0x243312d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433120";
}
// XP2 pending 0x24bcd90
c6::combat::AdjustUnitHealingReligionModifiers::AdjustUnitHealingReligionModifiers() {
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
    throw "TODO: reconstruct 0x24bcd90";
}
// XP2 pending 0x23583f0
const char * c6::combat::AdjustUnitHealingReligionModifiers::GetTypeName() {
    /* XP2 assembly
    0x23583f0: lea    rax,[rip+0xb40b7d]        # 2e98f74 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3844>
    0x23583f7: ret
    */
    throw "TODO: reconstruct 0x23583f0";
}
// XP2 pending 0x2358400
void c6::combat::AdjustUnitHealingReligionModifiers::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2358400: ret
    */
    throw "TODO: reconstruct 0x2358400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPostCombatHeal
// XP2 pending 0x24334d0
c6::combat::AdjustUnitPostCombatHeal::~AdjustUnitPostCombatHeal() {
    /* XP2 assembly
    0x24334d0: push   rbx
    0x24334d1: mov    rbx,rdi
    0x24334d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24334d9: mov    rdi,rbx
    0x24334dc: pop    rbx
    0x24334dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24334d0";
}
// XP2 pending 0x24c5400
c6::combat::AdjustUnitPostCombatHeal::AdjustUnitPostCombatHeal() {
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
    throw "TODO: reconstruct 0x24c5400";
}
// XP2 pending 0x235a130
const char * c6::combat::AdjustUnitPostCombatHeal::GetTypeName() {
    /* XP2 assembly
    0x235a130: lea    rax,[rip+0xb3f20b]        # 2e99342 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3c12>
    0x235a137: ret
    */
    throw "TODO: reconstruct 0x235a130";
}
// XP2 pending 0x235a140
void c6::combat::AdjustUnitPostCombatHeal::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235a140: ret
    */
    throw "TODO: reconstruct 0x235a140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantHealAfterAction
// XP2 pending 0x2434630
c6::combat::GrantHealAfterAction::~GrantHealAfterAction() {
    /* XP2 assembly
    0x2434630: push   rbx
    0x2434631: mov    rbx,rdi
    0x2434634: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434639: mov    rdi,rbx
    0x243463c: pop    rbx
    0x243463d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434630";
}
// XP2 pending 0x24e8c50
c6::combat::GrantHealAfterAction::GrantHealAfterAction() {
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
    throw "TODO: reconstruct 0x24e8c50";
}
// XP2 pending 0x236b9a0
const char * c6::combat::GrantHealAfterAction::GetTypeName() {
    /* XP2 assembly
    0x236b9a0: lea    rax,[rip+0xb2f63f]        # 2e9afe6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x58b6>
    0x236b9a7: ret
    */
    throw "TODO: reconstruct 0x236b9a0";
}
// XP2 pending 0x236b9b0
void c6::combat::GrantHealAfterAction::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236b9b0: ret
    */
    throw "TODO: reconstruct 0x236b9b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::OpponentIsWounded
// XP2 pending 0x2435180
c6::combat::OpponentIsWounded::~OpponentIsWounded() {
    /* XP2 assembly
    0x2435180: push   rbx
    0x2435181: mov    rbx,rdi
    0x2435184: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435189: mov    rdi,rbx
    0x243518c: pop    rbx
    0x243518d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435180";
}
// XP2 pending 0x2514da0
c6::combat::OpponentIsWounded::OpponentIsWounded() {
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
    throw "TODO: reconstruct 0x2514da0";
}
// XP2 pending 0x237b8c0
void c6::combat::OpponentIsWounded::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x237b8c0: ret
    */
    throw "TODO: reconstruct 0x237b8c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsAttacking
// XP2 pending 0x2435240
c6::combat::PlayerIsAttacking::~PlayerIsAttacking() {
    /* XP2 assembly
    0x2435240: push   rbx
    0x2435241: mov    rbx,rdi
    0x2435244: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x2435249: mov    rdi,rbx
    0x243524c: pop    rbx
    0x243524d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435240";
}
// XP2 pending 0x252c540
c6::combat::PlayerIsAttacking::PlayerIsAttacking() {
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
    throw "TODO: reconstruct 0x252c540";
}
// XP2 pending 0x2385e00
void c6::combat::PlayerIsAttacking::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2385e00: ret
    */
    throw "TODO: reconstruct 0x2385e00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::UnitDamageMinimum
// XP2 pending 0x24355b0
c6::combat::UnitDamageMinimum::~UnitDamageMinimum() {
    /* XP2 assembly
    0x24355b0: push   rbx
    0x24355b1: mov    rbx,rdi
    0x24355b4: call   1f6a070 <GameEffects::Requirements::ConstRequirement::~ConstRequirement()@plt>
    0x24355b9: mov    rdi,rbx
    0x24355bc: pop    rbx
    0x24355bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24355b0";
}
// XP2 pending 0x2555ca0
c6::combat::UnitDamageMinimum::UnitDamageMinimum() {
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
    throw "TODO: reconstruct 0x2555ca0";
}
// XP2 pending 0x23961c0
void c6::combat::UnitDamageMinimum::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23961c0: ret
    */
    throw "TODO: reconstruct 0x23961c0";
}
#endif // XP2 scaffold
