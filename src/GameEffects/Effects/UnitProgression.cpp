#include "GameEffects/Effects/UnitProgression.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Owner.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameEffects/TypeInfo.hpp"

#include <algorithm>
#include <utility>

namespace Simulation::UnitProgression {
namespace {
Id negate(Id value) { return Id(0u - Hash(value)); }

void change_charges(Unit& unit, Id amount, SkipTurn::Effects& effects, GameCore::Unit::Manager& lifetime) {
    Builder::ChangeBuildCharges(unit, amount, effects);
    if (!Builder::GetBuildCharges(unit) && !unit.health.GetCombat(true)) lifetime.Kill(&unit, true, -1);
}
} // namespace
} // namespace Simulation::UnitProgression

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2349bd0
bool AdjustCorpsArmyPrereq::Initialize(bool is_corps, const std::string& domain_name,
                                       Simulation::UnitProgression::Id civic_type, Simulation::UnitProgression::Id technology_type) {
    corps = is_corps;
    domain = Simulation::NameToDomainType(GameCore::Utilities::MakeHash(domain_name.c_str()));
    civic = civic_type;
    tech = technology_type;
    return true;
}

// Linux XP2 RVA 0x2349d20
bool AdjustCorpsArmyPrereq::Apply(Simulation::PlayerUnitProduction& player) const {
    if (civic != -1) player.SetCorpsArmyUnlockCivic(domain == 2, corps, civic);
    if (tech != -1) player.SetCorpsArmyUnlockTech(domain == 2, corps, tech);
    return true;
}

// Linux XP2 RVA 0x2349d90
bool AdjustCorpsArmyPrereq::Remove() const { return false; }

// Linux XP2 RVA 0x2349da0
bool AdjustCorpsArmyPrereq::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2355410
bool AdjustUnitAttackExperienceModifier::Initialize(Simulation::UnitProgression::Id amount_q8) {
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x2355490
bool AdjustUnitAttackExperienceModifier::Apply(GameCore::Unit::Experience& xp) const {
    xp.ChangeAttackingExperienceModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23554b0
bool AdjustUnitAttackExperienceModifier::Remove(GameCore::Unit::Experience& xp) const {
    xp.ChangeAttackingExperienceModifier(Simulation::UnitProgression::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2355690
bool AdjustUnitBuildCharges::Initialize(const Simulation::Initialization::StartingGrants& grants, Owner modifier_owner,
                                        Simulation::UnitProgression::Id amount_q8, Simulation::UnitProgression::Id unit_type) {
    owner = std::move(modifier_owner);
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    type = unit_type;
    if (type == -1) {
        if (const auto* builder = grants.FindUnitDefinition(0x11d57532))
            type = Simulation::UnitProgression::Id(builder - grants.types.data());
    }
    return true;
}

// Linux XP2 RVA 0x23557d0
void AdjustUnitBuildCharges::AttachModifier(Simulation::UnitProgression::Id) const {
    if (auto* player = owner ? owner() : nullptr) player->ChangeExtraBuildCharges(type, amount);
}

// Linux XP2 RVA 0x2355830
void AdjustUnitBuildCharges::DetachModifier(Simulation::UnitProgression::Id) const {
    if (auto* player = owner ? owner() : nullptr) player->ChangeExtraBuildCharges(type, Simulation::UnitProgression::negate(amount));
}

// Linux XP2 RVA 0x23558b0
bool AdjustUnitBuildCharges::Apply(Simulation::UnitProgression::Unit& unit, Simulation::SkipTurn::Effects& effects, GameCore::Unit::Manager& lifetime) const {
    Simulation::UnitProgression::change_charges(unit, amount, effects, lifetime);
    return true;
}

// Linux XP2 RVA 0x2355900
bool AdjustUnitBuildCharges::Remove(Simulation::UnitProgression::Unit& unit, Simulation::SkipTurn::Effects& effects, GameCore::Unit::Manager& lifetime) const {
    Simulation::UnitProgression::change_charges(unit, Simulation::UnitProgression::negate(amount), effects, lifetime);
    return true;
}

// Linux XP2 RVA 0x23574b0
bool AdjustUnitExperienceLevel::Initialize(Simulation::UnitProgression::Id amount_q8) {
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x2357530
bool AdjustUnitExperienceLevel::Apply(GameCore::Unit::Experience* xp) const {
    if (!xp) return false;
    Simulation::UnitUpgrade::SetLevel(*xp, Simulation::UnitProgression::Id(Simulation::UnitProgression::Hash(xp->GetLevel()) + Simulation::UnitProgression::Hash(amount)));
    return true;
}

// Linux XP2 RVA 0x2357580
bool AdjustUnitExperienceLevel::Remove() const { return false; }

// Linux XP2 RVA 0x2357590
bool AdjustUnitExperienceLevel::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23575c0
bool AdjustUnitExperienceModifier::Initialize(Simulation::UnitProgression::Id amount_q8) {
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x2357640
bool AdjustUnitExperienceModifier::Apply(GameCore::Unit::Experience& xp) const {
    xp.ChangeGeneralExperienceModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2357660
bool AdjustUnitExperienceModifier::Remove(GameCore::Unit::Experience& xp) const {
    xp.ChangeGeneralExperienceModifier(Simulation::UnitProgression::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2359700
bool AdjustUnitMilitaryFormation::Initialize(const std::string& name) {
    formation = Simulation::UnitProgression::NameToMilitaryFormationType(GameCore::Utilities::MakeHash(name.c_str()));
    return true;
}

// Linux XP2 RVA 0x23597b0
bool AdjustUnitMilitaryFormation::Apply(Simulation::UnitProgression::Unit* unit, const Simulation::CityTraining& live) const {
    if (!unit) return false;
    live.SetMilitaryFormation(*unit, formation);
    return true;
}

// Linux XP2 RVA 0x23597d0
bool AdjustUnitMilitaryFormation::Remove() const { return false; }

// Linux XP2 RVA 0x23597e0
bool AdjustUnitMilitaryFormation::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2359a90
bool AdjustUnitNWDeferredCharges::Initialize(Simulation::UnitProgression::Id amount_q8) {
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x2359b10
bool AdjustUnitNWDeferredCharges::Apply(Simulation::UnitProgression::Unit& unit) const {
    Simulation::UnitProgression::EditReligion(unit).ChangeNWDeferredCharges(amount);
    return true;
}

// Linux XP2 RVA 0x2359b30
bool AdjustUnitNWDeferredCharges::Remove(Simulation::UnitProgression::Unit& unit) const {
    Simulation::UnitProgression::EditReligion(unit).ChangeNWDeferredCharges(Simulation::UnitProgression::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2359ee0
bool AdjustUnitOwner::Initialize(std::optional<Simulation::UnitProgression::Id> modifier_player) {
    if (!modifier_player) return false;
    owner = *modifier_player;
    return true;
}

// Linux XP2 RVA 0x2359f10
bool AdjustUnitOwner::Apply(Simulation::UnitProgression::Unit* unit, const Simulation::UnitOwner::Manager& manager) const {
    manager.ChangeOwner(unit, owner, false, false, nullptr);
    return true;
}

// Linux XP2 RVA 0x2359f50
bool AdjustUnitOwner::Remove() const { return false; }

// Linux XP2 RVA 0x2359f60
bool AdjustUnitOwner::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x235afc0
bool AdjustUnitRelicUponDeath::Initialize(const std::string& relic_source) {
    source = relic_source.empty() ? -1 : Simulation::UnitProgression::Id(GameCore::Utilities::MakeHash(relic_source.c_str()));
    return true;
}

// Linux XP2 RVA 0x235b0c0
bool AdjustUnitRelicUponDeath::Apply(Simulation::UnitProgression::Unit& unit) const {
    Simulation::UnitProgression::EditReligion(unit).SetRelicUponDeath(source);
    return true;
}

// Linux XP2 RVA 0x235b0e0
bool AdjustUnitRelicUponDeath::Remove(Simulation::UnitProgression::Unit& unit) const {
    Simulation::UnitProgression::EditReligion(unit).SetRelicUponDeath(-1);
    return true;
}

// Linux XP2 RVA 0x2369930
bool GrantAbility::Initialize(Simulation::UnitProgression::Id ability_type) {
    ability = ability_type;
    return true;
}

// Linux XP2 RVA 0x23699a0
bool GrantAbility::Apply(Simulation::UnitProgression::Unit& unit, GameCore::Unit::Upgrade::Manager& manager) const {
    manager.AddAbilityCount(unit, ability);
    return true;
}

// Linux XP2 RVA 0x23699c0
bool GrantAbility::Remove(Simulation::UnitProgression::Unit& unit, GameCore::Unit::Upgrade::Manager& manager) const {
    manager.RemoveAbilityCount(unit, ability);
    return true;
}

// Linux XP2 RVA 0x236c7c0
bool GrantPromotion::Initialize(std::span<const Simulation::UnitProgression::Id> indices) {
    promotions.clear();
    promotions.reserve(32);
    for (Simulation::UnitProgression::Id index : indices.first(std::min<std::size_t>(indices.size(), 32))) promotions.push_back(index);
    return true;
}

// Linux XP2 RVA 0x236c890
bool GrantPromotion::Apply(GameCore::Unit::Experience& xp) const {
    for (std::size_t i = 0; i < promotions.size(); ++i) xp.GrantPromotion(promotions[i], true);
    return true;
}

// Linux XP2 RVA 0x236c900
bool GrantPromotion::Remove() const { return false; }

// Linux XP2 RVA 0x236c910
bool GrantPromotion::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236e960
bool GrantUnitWithExperience::Initialize(Simulation::UnitProgression::Id experience_q8, Simulation::UnitProgression::Id unit_type, bool unique) {
    experience = Simulation::PlayerEffects::AsInt(experience_q8);
    type = unit_type;
    unique_override = unique;
    return true;
}

// Linux XP2 RVA 0x236ea50
bool GrantUnitWithExperience::Apply(const Simulation::UnitProgression::Unit& source, const Simulation::CityTraining& live) const {
    auto& grants = live.grants;
    const Simulation::UnitProgression::Id owner = source.GetOwner();
    Simulation::UnitProgression::Id build = type;
    if (owner != -1 && unique_override) build = grants.players.at(owner).GetBuildUnit(type);
    // The original type lookup does not gate creation or replace a missing override.
    (void)grants.FindUnitDefinition(Simulation::UnitProgression::Hash(type));
    const auto* plot = source.GetPlot(*grants.game.map);
    const auto location = plot ? plot->GetLocation() : Simulation::Initialization::invalid;
    if (!location.IsValid()) return true;
    auto* unit = grants.InitUnit(owner, build, Simulation::PlotCoord::Copy(location));
    if (!unit) return true;
    Simulation::UnitProgression::Id delta = experience;
    if (delta < 0) {
        const Simulation::UnitProgression::Id threshold = grants.GetExperience(*unit).GetExperienceForNextLevel();
        delta = Simulation::UnitProgression::Id(Simulation::UnitProgression::Hash(threshold) - Simulation::UnitProgression::Hash(grants.GetExperience(*unit).GetExperiencePoints()));
    }
    Simulation::UnitProgression::EditExperience(grants, *unit).ChangeExperience(delta);
    if (live.created) live.created(*unit, Simulation::Initialization::none);
    const auto& moving = grants.players.at(owner).movement.units.at(unit->id);
    live.stats.UnitConstructed({unit->health, unit->type, moving.domain, moving.ranged_combat,
                                moving.bombard_combat, 0, 0, unit->levied, unit->military_formation == -1});
    return true;
}

// Linux XP2 RVA 0x236ebb0
bool GrantUnitWithExperience::Remove() const { return false; }

// Linux XP2 RVA 0x236ebc0
bool GrantUnitWithExperience::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23a41b0
bool AdjustCorpsArmyModifiedStrength::Initialize(bool is_corps, const std::string& domain_name, Simulation::UnitProgression::Id amount_q8) {
    corps = is_corps;
    domain = Simulation::NameToDomainType(GameCore::Utilities::MakeHash(domain_name.c_str()));
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a42e0
bool AdjustCorpsArmyModifiedStrength::Apply(Simulation::Initialization::GrantPlayer& player) const {
    player.SetModifiedArmyCorpsStrength(domain == 2, corps, amount);
    return true;
}

// Linux XP2 RVA 0x23a4310
bool AdjustCorpsArmyModifiedStrength::Remove(Simulation::Initialization::GrantPlayer& player) const {
    player.SetModifiedArmyCorpsStrength(domain == 2, corps, Simulation::UnitProgression::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d9800
bool ChangeUnitOperationAvailable::Initialize(Simulation::UnitProgression::Id operation_type, bool is_available) {
    operation = operation_type;
    available = is_available;
    return true;
}

// Linux XP2 RVA 0x23d98a0
bool ChangeUnitOperationAvailable::Apply(Simulation::UnitOperations::Disabled& disabled) const {
    disabled.SetOperationDisabled(operation, !available);
    return true;
}

// Linux XP2 RVA 0x23d98c0
bool ChangeUnitOperationAvailable::Remove(Simulation::UnitOperations::Disabled& disabled) const {
    disabled.SetOperationDisabled(operation, available);
    return true;
}

// Linux XP2 RVA 0x23a4190
const char* AdjustCorpsArmyModifiedStrength::GetTypeName() { return "EFFECT_ADJUST_CORPS_ARMY_MODIFIED_STRENGTH"; }

// Linux XP2 RVA 0x23a41a0
void AdjustCorpsArmyModifiedStrength::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x257fe30
void AdjustCorpsArmyModifiedStrength::Construct() {
    /* XP2 assembly
    0x257fe30: push   rbx
    0x257fe31: mov    rbx,rdi
    0x257fe34: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x257fe39: mov    rax,QWORD PTR [rip+0x1591710]        # 3b11550 <vtable for GameEffects::Effects::AdjustCorpsArmyModifiedStrength+0xc0088>
    0x257fe40: add    rax,0x10
    0x257fe44: mov    QWORD PTR [rbx],rax
    0x257fe47: pop    rbx
    0x257fe48: ret
    */
    ::xp2::unimplemented(0x257fe30);
}

// Linux XP2 RVA 0x2349bb0
const char* AdjustCorpsArmyPrereq::GetTypeName() { return "EFFECT_ADJUST_CORPS_ARMY_PREREQ"; }

// Linux XP2 RVA 0x2349bc0
void AdjustCorpsArmyPrereq::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x247fda0
void AdjustCorpsArmyPrereq::Construct() {
    /* XP2 assembly
    0x247fda0: push   rbx
    0x247fda1: mov    rbx,rdi
    0x247fda4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x247fda9: mov    rax,QWORD PTR [rip+0x1688ac8]        # 3b08878 <vtable for GameEffects::Effects::AdjustCorpsArmyPrereq+0xcc4d0>
    0x247fdb0: add    rax,0x10
    0x247fdb4: mov    QWORD PTR [rbx],rax
    0x247fdb7: pop    rbx
    0x247fdb8: ret
    */
    ::xp2::unimplemented(0x247fda0);
}

// Linux XP2 RVA 0x23553f0
const char* AdjustUnitAttackExperienceModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_ATTACK_EXPERIENCE_MODIFIER"; }

// Linux XP2 RVA 0x2355400
void AdjustUnitAttackExperienceModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b0be0
void AdjustUnitAttackExperienceModifier::Construct() {
    /* XP2 assembly
    0x24b0be0: push   rbx
    0x24b0be1: mov    rbx,rdi
    0x24b0be4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b0be9: mov    rax,QWORD PTR [rip+0x1665968]        # 3b16558 <vtable for GameEffects::Effects::AdjustUnitAttackExperienceModifier+0xd4880>
    0x24b0bf0: add    rax,0x10
    0x24b0bf4: mov    QWORD PTR [rbx],rax
    0x24b0bf7: pop    rbx
    0x24b0bf8: ret
    */
    ::xp2::unimplemented(0x24b0be0);
}

// Linux XP2 RVA 0x2355890
const char* AdjustUnitBuildCharges::GetTypeName() { return "EFFECT_ADJUST_UNIT_BUILD_CHARGES"; }

// Linux XP2 RVA 0x23558a0
void AdjustUnitBuildCharges::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b1c00
void AdjustUnitBuildCharges::Construct() {
    /* XP2 assembly
    0x24b1c00: push   rbx
    0x24b1c01: mov    rbx,rdi
    0x24b1c04: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b1c09: mov    rax,QWORD PTR [rip+0x166d6f8]        # 3b1f308 <vtable for GameEffects::Effects::AdjustUnitBuildCharges+0xdd450>
    0x24b1c10: add    rax,0x10
    0x24b1c14: mov    QWORD PTR [rbx],rax
    0x24b1c17: xorps  xmm0,xmm0
    0x24b1c1a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24b1c1e: pop    rbx
    0x24b1c1f: ret
    */
    ::xp2::unimplemented(0x24b1c00);
}

// Linux XP2 RVA 0x2357490
const char* AdjustUnitExperienceLevel::GetTypeName() { return "EFFECT_ADJUST_UNIT_EXPERIENCE_LEVEL"; }

// Linux XP2 RVA 0x23574a0
void AdjustUnitExperienceLevel::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b8250
void AdjustUnitExperienceLevel::Construct() {
    /* XP2 assembly
    0x24b8250: push   rbx
    0x24b8251: mov    rbx,rdi
    0x24b8254: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b8259: mov    rax,QWORD PTR [rip+0x1657578]        # 3b0f7d8 <vtable for GameEffects::Effects::AdjustUnitExperienceLevel+0xccd40>
    0x24b8260: add    rax,0x10
    0x24b8264: mov    QWORD PTR [rbx],rax
    0x24b8267: pop    rbx
    0x24b8268: ret
    */
    ::xp2::unimplemented(0x24b8250);
}

// Linux XP2 RVA 0x23575a0
const char* AdjustUnitExperienceModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_EXPERIENCE_MODIFIER"; }

// Linux XP2 RVA 0x23575b0
void AdjustUnitExperienceModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b87b0
void AdjustUnitExperienceModifier::Construct() {
    /* XP2 assembly
    0x24b87b0: push   rbx
    0x24b87b1: mov    rbx,rdi
    0x24b87b4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b87b9: mov    rax,QWORD PTR [rip+0x1659d40]        # 3b12500 <vtable for GameEffects::Effects::AdjustUnitExperienceModifier+0xcf9c8>
    0x24b87c0: add    rax,0x10
    0x24b87c4: mov    QWORD PTR [rbx],rax
    0x24b87c7: pop    rbx
    0x24b87c8: ret
    */
    ::xp2::unimplemented(0x24b87b0);
}

// Linux XP2 RVA 0x23596e0
const char* AdjustUnitMilitaryFormation::GetTypeName() { return "EFFECT_ADJUST_UNIT_MILITARY_FORMATION"; }

// Linux XP2 RVA 0x23596f0
void AdjustUnitMilitaryFormation::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c1380
void AdjustUnitMilitaryFormation::Construct() {
    /* XP2 assembly
    0x24c1380: push   rbx
    0x24c1381: mov    rbx,rdi
    0x24c1384: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c1389: mov    rax,QWORD PTR [rip+0x1660740]        # 3b21ad0 <vtable for GameEffects::Effects::AdjustUnitMilitaryFormation+0xddf58>
    0x24c1390: add    rax,0x10
    0x24c1394: mov    QWORD PTR [rbx],rax
    0x24c1397: pop    rbx
    0x24c1398: ret
    */
    ::xp2::unimplemented(0x24c1380);
}

// Linux XP2 RVA 0x2359a70
const char* AdjustUnitNWDeferredCharges::GetTypeName() { return "EFFECT_ADJUST_UNIT_NATURAL_WONDER_DEFERRED_CHARGES"; }

// Linux XP2 RVA 0x2359a80
void AdjustUnitNWDeferredCharges::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c2900
void AdjustUnitNWDeferredCharges::Construct() {
    /* XP2 assembly
    0x24c2900: push   rbx
    0x24c2901: mov    rbx,rdi
    0x24c2904: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c2909: mov    rax,QWORD PTR [rip+0x1656180]        # 3b18a90 <vtable for GameEffects::Effects::AdjustUnitNWDeferredCharges+0xd4c98>
    0x24c2910: add    rax,0x10
    0x24c2914: mov    QWORD PTR [rbx],rax
    0x24c2917: xorps  xmm0,xmm0
    0x24c291a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24c291e: pop    rbx
    0x24c291f: ret
    */
    ::xp2::unimplemented(0x24c2900);
}

// Linux XP2 RVA 0x2359ec0
const char* AdjustUnitOwner::GetTypeName() { return "EFFECT_ADJUST_UNIT_OWNER"; }

// Linux XP2 RVA 0x2359ed0
void AdjustUnitOwner::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c43e0
void AdjustUnitOwner::Construct() {
    /* XP2 assembly
    0x24c43e0: push   rbx
    0x24c43e1: mov    rbx,rdi
    0x24c43e4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c43e9: mov    rax,QWORD PTR [rip+0x1659f00]        # 3b1e2f0 <vtable for GameEffects::Effects::AdjustUnitOwner+0xda1d8>
    0x24c43f0: add    rax,0x10
    0x24c43f4: mov    QWORD PTR [rbx],rax
    0x24c43f7: pop    rbx
    0x24c43f8: ret
    */
    ::xp2::unimplemented(0x24c43e0);
}

// Linux XP2 RVA 0x235afa0
const char* AdjustUnitRelicUponDeath::GetTypeName() { return "EFFECT_ADJUST_UNIT_RELIC_UPON_DEATH"; }

// Linux XP2 RVA 0x235afb0
void AdjustUnitRelicUponDeath::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c7570
void AdjustUnitRelicUponDeath::Construct() {
    /* XP2 assembly
    0x24c7570: push   rbx
    0x24c7571: mov    rbx,rdi
    0x24c7574: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c7579: mov    rax,QWORD PTR [rip+0x1654ba0]        # 3b1c120 <vtable for GameEffects::Effects::AdjustUnitRelicUponDeath+0xd7a78>
    0x24c7580: add    rax,0x10
    0x24c7584: mov    QWORD PTR [rbx],rax
    0x24c7587: pop    rbx
    0x24c7588: ret
    */
    ::xp2::unimplemented(0x24c7570);
}

// Linux XP2 RVA 0x23d97e0
const char* ChangeUnitOperationAvailable::GetTypeName() { return "EFFECT_CHANGE_UNIT_OPERATION_AVAILABILITY"; }

// Linux XP2 RVA 0x23d97f0
void ChangeUnitOperationAvailable::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2617ef0
void ChangeUnitOperationAvailable::Construct() {
    /* XP2 assembly
    0x2617ef0: push   rbx
    0x2617ef1: mov    rbx,rdi
    0x2617ef4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2617ef9: mov    rax,QWORD PTR [rip+0x14f57d0]        # 3b0d6d0 <vtable for GameEffects::Effects::ChangeUnitOperationAvailable+0xaf818>
    0x2617f00: add    rax,0x10
    0x2617f04: mov    QWORD PTR [rbx],rax
    0x2617f07: pop    rbx
    0x2617f08: ret
    */
    ::xp2::unimplemented(0x2617ef0);
}

// Linux XP2 RVA 0x2369910
const char* GrantAbility::GetTypeName() { return "EFFECT_GRANT_ABILITY"; }

// Linux XP2 RVA 0x2369920
void GrantAbility::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e19a0
void GrantAbility::Construct() {
    /* XP2 assembly
    0x24e19a0: push   rbx
    0x24e19a1: mov    rbx,rdi
    0x24e19a4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24e19a9: mov    rax,QWORD PTR [rip+0x163c280]        # 3b1dc30 <vtable for GameEffects::Effects::GrantAbility+0xd6140>
    0x24e19b0: add    rax,0x10
    0x24e19b4: mov    QWORD PTR [rbx],rax
    0x24e19b7: pop    rbx
    0x24e19b8: ret
    */
    ::xp2::unimplemented(0x24e19a0);
}

// Linux XP2 RVA 0x236c770
const char* GrantPromotion::GetTypeName() { return "EFFECT_GRANT_PROMOTION"; }

// Linux XP2 RVA 0x236c780
void GrantPromotion::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("PromotionType")
        .ArgumentType("database")
        .DatabaseKind("KIND_UNITPROMOTION")
        .IsRequired();
}

// XP2 pending 0x24ecd10
void GrantPromotion::Construct() {
    /* XP2 assembly
    0x24ecd10: push   r14
    0x24ecd12: push   rbx
    0x24ecd13: push   rax
    0x24ecd14: mov    rbx,rdi
    0x24ecd17: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24ecd1c: mov    rax,QWORD PTR [rip+0x1631eb5]        # 3b1ebd8 <vtable for GameEffects::Effects::GrantPromotion+0xd5c90>
    0x24ecd23: add    rax,0x10
    0x24ecd27: mov    QWORD PTR [rbx],rax
    0x24ecd2a: lea    rdi,[rbx+0x8]
    0x24ecd2e: call   1eef2a0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x24ecd33: add    rsp,0x8
    0x24ecd37: pop    rbx
    0x24ecd38: pop    r14
    0x24ecd3a: ret
    0x24ecd3b: mov    r14,rax
    0x24ecd3e: mov    rdi,rbx
    0x24ecd41: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24ecd46: mov    rdi,r14
    0x24ecd49: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x24ecd10);
}

// Linux XP2 RVA 0x236e8b0
const char* GrantUnitWithExperience::GetTypeName() { return "EFFECT_GRANT_UNIT_WITH_EXPERIENCE"; }

// Linux XP2 RVA 0x236e8c0
void GrantUnitWithExperience::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Experience")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("UnitType")
        .ArgumentType("database")
        .DatabaseKind("KIND_UNIT")
        .IsRequired();
    info.Argument("UniqueOverride")
        .Description("Whether or not to override with unique units")
        .ArgumentType("bool")
        .DefaultValue("False");
}

// XP2 pending 0x24f1ff0
void GrantUnitWithExperience::Construct() {
    /* XP2 assembly
    0x24f1ff0: push   rbx
    0x24f1ff1: mov    rbx,rdi
    0x24f1ff4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24f1ff9: mov    rax,QWORD PTR [rip+0x162d580]        # 3b1f580 <vtable for GameEffects::Effects::GrantUnitWithExperience+0xd5cf8>
    0x24f2000: add    rax,0x10
    0x24f2004: mov    QWORD PTR [rbx],rax
    0x24f2007: pop    rbx
    0x24f2008: ret
    */
    ::xp2::unimplemented(0x24f1ff0);
}

// Linux XP2 RVA 0x235a860
bool AdjustUnitPromoteNoFinishMoves::Initialize(std::optional<bool> no_finish_moves) {
    enabled = no_finish_moves.value_or(false);
    return true;
}

// Linux XP2 RVA 0x235a8c0
bool AdjustUnitPromoteNoFinishMoves::Apply(GameCore::Unit::Experience& xp) const {
    xp.ChangePromoteNoFinishMoves(enabled ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x235a8f0
bool AdjustUnitPromoteNoFinishMoves::Remove(GameCore::Unit::Experience& xp) const {
    xp.ChangePromoteNoFinishMoves(enabled ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x235a920
bool AdjustUnitPromoteNoFinishMoves::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x235a840
const char* AdjustUnitPromoteNoFinishMoves::GetTypeName() { return "EFFECT_ADJUST_UNIT_PROMOTE_NO_FINISH_MOVES"; }

// Linux XP2 RVA 0x235a850
void AdjustUnitPromoteNoFinishMoves::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c5f50
void AdjustUnitPromoteNoFinishMoves::Construct() {
    /* XP2 assembly
    0x24c5f50: push   rbx
    0x24c5f51: mov    rbx,rdi
    0x24c5f54: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c5f59: mov    rax,QWORD PTR [rip+0x164c8a8]        # 3b12808 <vtable for GameEffects::Effects::AdjustUnitPromoteNoFinishMoves+0xce3e0>
    0x24c5f60: add    rax,0x10
    0x24c5f64: mov    QWORD PTR [rbx],rax
    0x24c5f67: pop    rbx
    0x24c5f68: ret
    */
    ::xp2::unimplemented(0x24c5f50);
}

// Linux XP2 RVA 0x23d5f10
bool AdjustPlayerUnitUpgradeResourceCostDiscount::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iCostDiscount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d5f90
bool AdjustPlayerUnitUpgradeResourceCostDiscount::Apply(PlayerReference player) {
    player->EditUnits()->ChangeUpgradeCostModifier(m_iCostDiscount);
    return true;
}

// Linux XP2 RVA 0x23d5fb0
bool AdjustPlayerUnitUpgradeResourceCostDiscount::Remove(PlayerReference player) {
    player->EditUnits()->ChangeUpgradeCostModifier(static_cast<int>(0u - m_iCostDiscount));
    return true;
}

// Linux XP2 RVA 0x23d5ea0
const char* AdjustPlayerUnitUpgradeResourceCostDiscount::GetTypeName() { return "EFFECT_ADJUST_PLAYER_UNIT_UPGRADE_RESOURCE_COST_DISCOUNT"; }

// Linux XP2 RVA 0x23d5eb0
void AdjustPlayerUnitUpgradeResourceCostDiscount::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustPlayerUnitUpgradeResourceCostDiscount");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Description("Game Effect for adjusting the strategic resource cost for unit upgrades");
    info.Argument("Amount")
        .Description("The integer percent value of discount on strategic resources required for unit upgrades")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

} // namespace GameEffects::Effects
