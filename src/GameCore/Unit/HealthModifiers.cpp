#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "Simulation/Movement/Unit.hpp"
#include "Simulation/Combat/Healing.hpp"
#include "GameEffects/ProposedCombat.hpp"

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

// Linux XP2 RVA 0x2c27640
void Instance::ChangeTerritoryHealing(TerritoryTypes territory, int delta) {
    switch (territory) {
    case TerritoryTypes::ALL_TERRITORIES: return EditHealthModifiers().ChangeUniversalHealing(delta);
    case TerritoryTypes::FRIENDLY_TERRITORY: return EditHealthModifiers().ChangeFriendlyTerritoryHeal(delta);
    case TerritoryTypes::NEUTRAL_TERRITORY: return EditHealthModifiers().ChangeNeutralTerritoryHeal(delta);
    case TerritoryTypes::ENEMY_TERRITORY: return EditHealthModifiers().ChangeEnemyTerritoryHeal(delta);
    default: return;
    }
}

} // namespace GameCore::Unit

namespace Simulation::Combat {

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
    const auto owner = cities.players.find(int(id.GetOwner()));
    if (owner == cities.players.end()) return nullptr;
    return TeleportOperations::FindCity(owner->second, id.GetID());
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
    if (territory == Territory::enemy && context.restrictions(*unit).IsNoForeignHeal()) return;
    if (territory == Territory::neutral && context.restrictions(*unit).IsNoNeutralHeal()) return;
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



namespace Simulation::Combat {

// Linux XP2 RVA 0x2423e70
void SetHealAfterAction(Simulation::Movement::Unit& unit, bool value) { unit.can_heal_after_action = value; }

// Linux XP2 RVA 0x26b0c80
bool CanHealAfterAction(const Simulation::Movement::Unit& unit) { return unit.can_heal_after_action; }

} // namespace Simulation::Combat

namespace Simulation::Combat {

// Linux XP2 RVA 0x2422dd0
void MeleeUnit::ChangePostCombatHeal(Int delta) {
    post_combat_heal = add(post_combat_heal, delta);
}

} // namespace Simulation::Combat

namespace Simulation::Combat {

// Linux XP2 RVA 0x236d660
bool ProposedCombat::PlayerIsAttacking(Int owner) const {
    return (attacker && attacker->owner == owner) || attacking_district_owner == owner;
}

} // namespace Simulation::Combat

namespace GameCore::Unit {

// XP2 pending 0x2c2ca00
AutoVariableString HealthModifiers::toString() const {
    /* XP2 assembly
    0x2c2ca00: push   r14
    0x2c2ca02: push   rbx
    0x2c2ca03: push   rax
    0x2c2ca04: mov    rbx,rsi
    0x2c2ca07: mov    r14,rdi
    0x2c2ca0a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c2ca0f: mov    esi,0x80
    0x2c2ca14: mov    rdi,r14
    0x2c2ca17: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c2ca1c: mov    edx,DWORD PTR [rbx]
    0x2c2ca1e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2c2ca21: mov    r8d,DWORD PTR [rbx+0x8]
    0x2c2ca25: movzx  r9d,BYTE PTR [rbx+0xc]
    0x2c2ca2a: lea    rsi,[rip+0x345cca]        # 2f726fb <typeinfo name for GameCore::Unit::Instance+0x90b>
    0x2c2ca31: xor    eax,eax
    0x2c2ca33: mov    rdi,r14
    0x2c2ca36: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c2ca3b: mov    rax,r14
    0x2c2ca3e: add    rsp,0x8
    0x2c2ca42: pop    rbx
    0x2c2ca43: pop    r14
    0x2c2ca45: ret
    0x2c2ca46: mov    rbx,rax
    0x2c2ca49: mov    rdi,r14
    0x2c2ca4c: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c2ca51: mov    rdi,rbx
    0x2c2ca54: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c2ca00);
}

// XP2 pending 0x2c2ca60
AutoVariableString HealthReligionModifiers::toString() const {
    /* XP2 assembly
    0x2c2ca60: push   r14
    0x2c2ca62: push   rbx
    0x2c2ca63: push   rax
    0x2c2ca64: mov    rbx,rsi
    0x2c2ca67: mov    r14,rdi
    0x2c2ca6a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c2ca6f: mov    esi,0x80
    0x2c2ca74: mov    rdi,r14
    0x2c2ca77: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c2ca7c: mov    edx,DWORD PTR [rbx]
    0x2c2ca7e: mov    ecx,DWORD PTR [rbx+0x4]
    0x2c2ca81: mov    r8d,DWORD PTR [rbx+0x8]
    0x2c2ca85: movzx  r9d,BYTE PTR [rbx+0xc]
    0x2c2ca8a: lea    rsi,[rip+0x345cce]        # 2f7275f <typeinfo name for GameCore::Unit::Instance+0x96f>
    0x2c2ca91: xor    eax,eax
    0x2c2ca93: mov    rdi,r14
    0x2c2ca96: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c2ca9b: mov    rax,r14
    0x2c2ca9e: add    rsp,0x8
    0x2c2caa2: pop    rbx
    0x2c2caa3: pop    r14
    0x2c2caa5: ret
    0x2c2caa6: mov    rbx,rax
    0x2c2caa9: mov    rdi,r14
    0x2c2caac: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c2cab1: mov    rdi,rbx
    0x2c2cab4: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c2ca60);
}

} // namespace GameCore::Unit
