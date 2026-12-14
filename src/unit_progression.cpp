#include "c6/unit_progression.hpp"

#include "c6/builder.hpp"
#include "c6/player_effects.hpp"
#include "c6/unit_operations.hpp"
#include "c6/unit_owner.hpp"
#include "c6/unit_upgrade.hpp"

#include <algorithm>
#include <utility>

namespace c6::unit_progression {
namespace {
Id negate(Id value) { return Id(0u - Hash(value)); }
} // namespace

// Linux XP2 RVA 0x2c18140
const initialization::Player* GetPlayer(const UnitExperience& xp, const initialization::Initializer& game) {
    return game.GetPlayerManager().GetPlayer(xp.unit.GetOwner());
}

// Linux XP2 RVA 0x2c18180
initialization::Player* EditPlayer(UnitExperience& xp, initialization::Initializer& game) {
    return game.EditPlayerManager().GetPlayer(xp.unit.GetOwner());
}

// Linux XP2 RVA 0x213d020
UnitExperience& EditExperience(initialization::StartingGrants& grants, Unit& unit) {
    return grants.experience(unit);
}

// Linux XP2 RVA 0x241fee0
religious_units::UnitReligion& EditReligion(Unit& unit) { return unit.religion; }

// Linux XP2 RVA 0x2c2c130
Id GetInitialLevel(const initialization::UnitType& type) { return type.initial_level; }

// Linux XP2 RVA 0x21f15f0
Id NameToMilitaryFormationType(Hash hash) {
    switch (hash) {
    case 0xa30096d7: return 1;
    case 0x36f9d4a2: return 0;
    case 0x55f026f3: return 2;
    default: return -1;
    }
}

// Linux XP2 RVA 0x2349bd0
bool AdjustCorpsArmyPrereq::Initialize(bool is_corps, const std::string& domain_name,
                                       Id civic_type, Id technology_type) {
    corps = is_corps;
    domain = NameToDomainType(initialization::MakeHash(domain_name.c_str()));
    civic = civic_type;
    tech = technology_type;
    return true;
}

// Linux XP2 RVA 0x2349d20
bool AdjustCorpsArmyPrereq::Apply(PlayerUnitProduction& player) const {
    if (civic != -1) player.SetCorpsArmyUnlockCivic(domain == 2, corps, civic);
    if (tech != -1) player.SetCorpsArmyUnlockTech(domain == 2, corps, tech);
    return true;
}

// Linux XP2 RVA 0x2349d90
bool AdjustCorpsArmyPrereq::Remove() const { return false; }

// Linux XP2 RVA 0x2349da0
bool AdjustCorpsArmyPrereq::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2355410
bool AdjustUnitAttackExperienceModifier::Initialize(Id amount_q8) {
    amount = player_effects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x2355490
bool AdjustUnitAttackExperienceModifier::Apply(UnitExperience& xp) const {
    xp.ChangeAttackingExperienceModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23554b0
bool AdjustUnitAttackExperienceModifier::Remove(UnitExperience& xp) const {
    xp.ChangeAttackingExperienceModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2355690
bool AdjustUnitBuildCharges::Initialize(const initialization::StartingGrants& grants, Owner modifier_owner,
                                        Id amount_q8, Id unit_type) {
    owner = std::move(modifier_owner);
    amount = player_effects::AsInt(amount_q8);
    type = unit_type;
    if (type == -1) {
        if (const auto* builder = grants.FindUnitDefinition(0x11d57532))
            type = Id(builder - grants.types.data());
    }
    return true;
}

// Linux XP2 RVA 0x23557d0
void AdjustUnitBuildCharges::AttachModifier(Id) const {
    if (auto* player = owner ? owner() : nullptr) player->ChangeExtraBuildCharges(type, amount);
}

// Linux XP2 RVA 0x2355830
void AdjustUnitBuildCharges::DetachModifier(Id) const {
    if (auto* player = owner ? owner() : nullptr) player->ChangeExtraBuildCharges(type, negate(amount));
}

namespace {
void change_charges(Unit& unit, Id amount, skip_turn::Effects& effects, unit_lifetime::Manager& lifetime) {
    builder::ChangeBuildCharges(unit, amount, effects);
    if (!builder::GetBuildCharges(unit) && !unit.health.GetCombat(true)) lifetime.Kill(&unit, true, -1);
}
} // namespace

// Linux XP2 RVA 0x23558b0
bool AdjustUnitBuildCharges::Apply(Unit& unit, skip_turn::Effects& effects, unit_lifetime::Manager& lifetime) const {
    change_charges(unit, amount, effects, lifetime);
    return true;
}

// Linux XP2 RVA 0x2355900
bool AdjustUnitBuildCharges::Remove(Unit& unit, skip_turn::Effects& effects, unit_lifetime::Manager& lifetime) const {
    change_charges(unit, negate(amount), effects, lifetime);
    return true;
}

// Linux XP2 RVA 0x23574b0
bool AdjustUnitExperienceLevel::Initialize(Id amount_q8) {
    amount = player_effects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x2357530
bool AdjustUnitExperienceLevel::Apply(UnitExperience* xp) const {
    if (!xp) return false;
    unit_upgrade::SetLevel(*xp, Id(Hash(xp->GetLevel()) + Hash(amount)));
    return true;
}

// Linux XP2 RVA 0x2357580
bool AdjustUnitExperienceLevel::Remove() const { return false; }

// Linux XP2 RVA 0x2357590
bool AdjustUnitExperienceLevel::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23575c0
bool AdjustUnitExperienceModifier::Initialize(Id amount_q8) {
    amount = player_effects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x2357640
bool AdjustUnitExperienceModifier::Apply(UnitExperience& xp) const {
    xp.ChangeGeneralExperienceModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2357660
bool AdjustUnitExperienceModifier::Remove(UnitExperience& xp) const {
    xp.ChangeGeneralExperienceModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2359700
bool AdjustUnitMilitaryFormation::Initialize(const std::string& name) {
    formation = NameToMilitaryFormationType(initialization::MakeHash(name.c_str()));
    return true;
}

// Linux XP2 RVA 0x23597b0
bool AdjustUnitMilitaryFormation::Apply(Unit* unit, const CityTraining& live) const {
    if (!unit) return false;
    live.SetMilitaryFormation(*unit, formation);
    return true;
}

// Linux XP2 RVA 0x23597d0
bool AdjustUnitMilitaryFormation::Remove() const { return false; }

// Linux XP2 RVA 0x23597e0
bool AdjustUnitMilitaryFormation::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2359a90
bool AdjustUnitNWDeferredCharges::Initialize(Id amount_q8) {
    amount = player_effects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x2359b10
bool AdjustUnitNWDeferredCharges::Apply(Unit& unit) const {
    EditReligion(unit).ChangeNWDeferredCharges(amount);
    return true;
}

// Linux XP2 RVA 0x2359b30
bool AdjustUnitNWDeferredCharges::Remove(Unit& unit) const {
    EditReligion(unit).ChangeNWDeferredCharges(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2359ee0
bool AdjustUnitOwner::Initialize(std::optional<Id> modifier_player) {
    if (!modifier_player) return false;
    owner = *modifier_player;
    return true;
}

// Linux XP2 RVA 0x2359f10
bool AdjustUnitOwner::Apply(Unit* unit, const unit_owner::Manager& manager) const {
    manager.ChangeOwner(unit, owner, false, false, nullptr);
    return true;
}

// Linux XP2 RVA 0x2359f50
bool AdjustUnitOwner::Remove() const { return false; }

// Linux XP2 RVA 0x2359f60
bool AdjustUnitOwner::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x235afc0
bool AdjustUnitRelicUponDeath::Initialize(const std::string& relic_source) {
    source = relic_source.empty() ? -1 : Id(initialization::MakeHash(relic_source.c_str()));
    return true;
}

// Linux XP2 RVA 0x235b0c0
bool AdjustUnitRelicUponDeath::Apply(Unit& unit) const {
    EditReligion(unit).SetRelicUponDeath(source);
    return true;
}

// Linux XP2 RVA 0x235b0e0
bool AdjustUnitRelicUponDeath::Remove(Unit& unit) const {
    EditReligion(unit).SetRelicUponDeath(-1);
    return true;
}

// Linux XP2 RVA 0x2369930
bool GrantAbility::Initialize(Id ability_type) {
    ability = ability_type;
    return true;
}

// Linux XP2 RVA 0x23699a0
bool GrantAbility::Apply(Unit& unit, unit_upgrade::Manager& manager) const {
    manager.AddAbilityCount(unit, ability);
    return true;
}

// Linux XP2 RVA 0x23699c0
bool GrantAbility::Remove(Unit& unit, unit_upgrade::Manager& manager) const {
    manager.RemoveAbilityCount(unit, ability);
    return true;
}

// Linux XP2 RVA 0x236c7c0
bool GrantPromotion::Initialize(std::span<const Id> indices) {
    promotions.clear();
    promotions.reserve(32);
    for (Id index : indices.first(std::min<std::size_t>(indices.size(), 32))) promotions.push_back(index);
    return true;
}

// Linux XP2 RVA 0x236c890
bool GrantPromotion::Apply(UnitExperience& xp) const {
    for (std::size_t i = 0; i < promotions.size(); ++i) xp.GrantPromotion(promotions[i], true);
    return true;
}

// Linux XP2 RVA 0x236c900
bool GrantPromotion::Remove() const { return false; }

// Linux XP2 RVA 0x236c910
bool GrantPromotion::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236e960
bool GrantUnitWithExperience::Initialize(Id experience_q8, Id unit_type, bool unique) {
    experience = player_effects::AsInt(experience_q8);
    type = unit_type;
    unique_override = unique;
    return true;
}

// Linux XP2 RVA 0x236ea50
bool GrantUnitWithExperience::Apply(const Unit& source, const CityTraining& live) const {
    auto& grants = live.grants;
    const Id owner = source.GetOwner();
    Id build = type;
    if (owner != -1 && unique_override) build = grants.players.at(owner).GetBuildUnit(type);
    // The original type lookup does not gate creation or replace a missing override.
    (void)grants.FindUnitDefinition(Hash(type));
    const auto* plot = source.GetPlot(*grants.game.map);
    const auto location = plot ? plot->GetLocation() : initialization::invalid;
    if (!location.IsValid()) return true;
    auto* unit = grants.InitUnit(owner, build, PlotCoord::Copy(location));
    if (!unit) return true;
    Id delta = experience;
    if (delta < 0) {
        const Id threshold = grants.GetExperience(*unit).GetExperienceForNextLevel();
        delta = Id(Hash(threshold) - Hash(grants.GetExperience(*unit).GetExperiencePoints()));
    }
    EditExperience(grants, *unit).ChangeExperience(delta);
    if (live.created) live.created(*unit, initialization::none);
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
bool AdjustCorpsArmyModifiedStrength::Initialize(bool is_corps, const std::string& domain_name, Id amount_q8) {
    corps = is_corps;
    domain = NameToDomainType(initialization::MakeHash(domain_name.c_str()));
    amount = player_effects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a42e0
bool AdjustCorpsArmyModifiedStrength::Apply(GrantPlayer& player) const {
    player.SetModifiedArmyCorpsStrength(domain == 2, corps, amount);
    return true;
}

// Linux XP2 RVA 0x23a4310
bool AdjustCorpsArmyModifiedStrength::Remove(GrantPlayer& player) const {
    player.SetModifiedArmyCorpsStrength(domain == 2, corps, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d9800
bool ChangeUnitOperationAvailable::Initialize(Id operation_type, bool is_available) {
    operation = operation_type;
    available = is_available;
    return true;
}

// Linux XP2 RVA 0x23d98a0
bool ChangeUnitOperationAvailable::Apply(unit_operations::Disabled& disabled) const {
    disabled.SetOperationDisabled(operation, !available);
    return true;
}

// Linux XP2 RVA 0x23d98c0
bool ChangeUnitOperationAvailable::Remove(unit_operations::Disabled& disabled) const {
    disabled.SetOperationDisabled(operation, available);
    return true;
}

} // namespace c6::unit_progression

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCorpsArmyModifiedStrength
// XP2 pending 0x2435cf0
c6::unit_progression::AdjustCorpsArmyModifiedStrength::~AdjustCorpsArmyModifiedStrength() {
    /* XP2 assembly
    0x2435cf0: push   rbx
    0x2435cf1: mov    rbx,rdi
    0x2435cf4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435cf9: mov    rdi,rbx
    0x2435cfc: pop    rbx
    0x2435cfd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435cf0";
}
// XP2 pending 0x257fe30
c6::unit_progression::AdjustCorpsArmyModifiedStrength::AdjustCorpsArmyModifiedStrength() {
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
    throw "TODO: reconstruct 0x257fe30";
}
// XP2 pending 0x23a4190
const char * c6::unit_progression::AdjustCorpsArmyModifiedStrength::GetTypeName() {
    /* XP2 assembly
    0x23a4190: lea    rax,[rip+0xaf9ed9]        # 2e9e070 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x8940>
    0x23a4197: ret
    */
    throw "TODO: reconstruct 0x23a4190";
}
// XP2 pending 0x23a41a0
void c6::unit_progression::AdjustCorpsArmyModifiedStrength::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a41a0: ret
    */
    throw "TODO: reconstruct 0x23a41a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCorpsArmyPrereq
// XP2 pending 0x24317d0
c6::unit_progression::AdjustCorpsArmyPrereq::~AdjustCorpsArmyPrereq() {
    /* XP2 assembly
    0x24317d0: push   rbx
    0x24317d1: mov    rbx,rdi
    0x24317d4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24317d9: mov    rdi,rbx
    0x24317dc: pop    rbx
    0x24317dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24317d0";
}
// XP2 pending 0x247fda0
c6::unit_progression::AdjustCorpsArmyPrereq::AdjustCorpsArmyPrereq() {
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
    throw "TODO: reconstruct 0x247fda0";
}
// XP2 pending 0x2349bb0
const char * c6::unit_progression::AdjustCorpsArmyPrereq::GetTypeName() {
    /* XP2 assembly
    0x2349bb0: lea    rax,[rip+0xb4dc65]        # 2e9781c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x20ec>
    0x2349bb7: ret
    */
    throw "TODO: reconstruct 0x2349bb0";
}
// XP2 pending 0x2349bc0
void c6::unit_progression::AdjustCorpsArmyPrereq::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2349bc0: ret
    */
    throw "TODO: reconstruct 0x2349bc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAttackExperienceModifier
// XP2 pending 0x2432bb0
c6::unit_progression::AdjustUnitAttackExperienceModifier::~AdjustUnitAttackExperienceModifier() {
    /* XP2 assembly
    0x2432bb0: push   rbx
    0x2432bb1: mov    rbx,rdi
    0x2432bb4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432bb9: mov    rdi,rbx
    0x2432bbc: pop    rbx
    0x2432bbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432bb0";
}
// XP2 pending 0x24b0be0
c6::unit_progression::AdjustUnitAttackExperienceModifier::AdjustUnitAttackExperienceModifier() {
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
    throw "TODO: reconstruct 0x24b0be0";
}
// XP2 pending 0x23553f0
const char * c6::unit_progression::AdjustUnitAttackExperienceModifier::GetTypeName() {
    /* XP2 assembly
    0x23553f0: lea    rax,[rip+0xb43654]        # 2e98a4b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x331b>
    0x23553f7: ret
    */
    throw "TODO: reconstruct 0x23553f0";
}
// XP2 pending 0x2355400
void c6::unit_progression::AdjustUnitAttackExperienceModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2355400: ret
    */
    throw "TODO: reconstruct 0x2355400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitBuildCharges
// XP2 pending 0x2432c10
c6::unit_progression::AdjustUnitBuildCharges::~AdjustUnitBuildCharges() {
    /* XP2 assembly
    0x2432c10: push   rbx
    0x2432c11: mov    rbx,rdi
    0x2432c14: mov    rax,QWORD PTR [rip+0x16ec6ed]        # 3b1f308 <vtable for GameEffects::Effects::AdjustUnitBuildCharges+0xdd450>
    0x2432c1b: add    rax,0x10
    0x2432c1f: mov    QWORD PTR [rbx],rax
    0x2432c22: lea    rdi,[rbx+0x10]
    0x2432c26: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x2432c2b: mov    rdi,rbx
    0x2432c2e: pop    rbx
    0x2432c2f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2432c10";
}
// XP2 pending 0x2432c40
c6::unit_progression::AdjustUnitBuildCharges::~AdjustUnitBuildCharges() {
    /* XP2 assembly
    0x2432c40: push   rbx
    0x2432c41: mov    rbx,rdi
    0x2432c44: call   1eb3820 <GameEffects::Effects::AdjustUnitBuildCharges::~AdjustUnitBuildCharges()@plt>
    0x2432c49: mov    rdi,rbx
    0x2432c4c: pop    rbx
    0x2432c4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432c40";
}
// XP2 pending 0x24b1c00
c6::unit_progression::AdjustUnitBuildCharges::AdjustUnitBuildCharges() {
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
    throw "TODO: reconstruct 0x24b1c00";
}
// XP2 pending 0x2355890
const char * c6::unit_progression::AdjustUnitBuildCharges::GetTypeName() {
    /* XP2 assembly
    0x2355890: lea    rax,[rip+0xabd87d]        # 2e13114 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1664>
    0x2355897: ret
    */
    throw "TODO: reconstruct 0x2355890";
}
// XP2 pending 0x23558a0
void c6::unit_progression::AdjustUnitBuildCharges::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23558a0: ret
    */
    throw "TODO: reconstruct 0x23558a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitExperienceLevel
// XP2 pending 0x2432f30
c6::unit_progression::AdjustUnitExperienceLevel::~AdjustUnitExperienceLevel() {
    /* XP2 assembly
    0x2432f30: push   rbx
    0x2432f31: mov    rbx,rdi
    0x2432f34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432f39: mov    rdi,rbx
    0x2432f3c: pop    rbx
    0x2432f3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432f30";
}
// XP2 pending 0x24b8250
c6::unit_progression::AdjustUnitExperienceLevel::AdjustUnitExperienceLevel() {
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
    throw "TODO: reconstruct 0x24b8250";
}
// XP2 pending 0x2357490
const char * c6::unit_progression::AdjustUnitExperienceLevel::GetTypeName() {
    /* XP2 assembly
    0x2357490: lea    rax,[rip+0xb418ef]        # 2e98d86 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3656>
    0x2357497: ret
    */
    throw "TODO: reconstruct 0x2357490";
}
// XP2 pending 0x23574a0
void c6::unit_progression::AdjustUnitExperienceLevel::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23574a0: ret
    */
    throw "TODO: reconstruct 0x23574a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitExperienceModifier
// XP2 pending 0x2432f50
c6::unit_progression::AdjustUnitExperienceModifier::~AdjustUnitExperienceModifier() {
    /* XP2 assembly
    0x2432f50: push   rbx
    0x2432f51: mov    rbx,rdi
    0x2432f54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432f59: mov    rdi,rbx
    0x2432f5c: pop    rbx
    0x2432f5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432f50";
}
// XP2 pending 0x24b87b0
c6::unit_progression::AdjustUnitExperienceModifier::AdjustUnitExperienceModifier() {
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
    throw "TODO: reconstruct 0x24b87b0";
}
// XP2 pending 0x23575a0
const char * c6::unit_progression::AdjustUnitExperienceModifier::GetTypeName() {
    /* XP2 assembly
    0x23575a0: lea    rax,[rip+0xabbb46]        # 2e130ed <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x163d>
    0x23575a7: ret
    */
    throw "TODO: reconstruct 0x23575a0";
}
// XP2 pending 0x23575b0
void c6::unit_progression::AdjustUnitExperienceModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23575b0: ret
    */
    throw "TODO: reconstruct 0x23575b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitMilitaryFormation
// XP2 pending 0x24332f0
c6::unit_progression::AdjustUnitMilitaryFormation::~AdjustUnitMilitaryFormation() {
    /* XP2 assembly
    0x24332f0: push   rbx
    0x24332f1: mov    rbx,rdi
    0x24332f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24332f9: mov    rdi,rbx
    0x24332fc: pop    rbx
    0x24332fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24332f0";
}
// XP2 pending 0x24c1380
c6::unit_progression::AdjustUnitMilitaryFormation::AdjustUnitMilitaryFormation() {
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
    throw "TODO: reconstruct 0x24c1380";
}
// XP2 pending 0x23596e0
const char * c6::unit_progression::AdjustUnitMilitaryFormation::GetTypeName() {
    /* XP2 assembly
    0x23596e0: lea    rax,[rip+0xb3fad0]        # 2e991b7 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3a87>
    0x23596e7: ret
    */
    throw "TODO: reconstruct 0x23596e0";
}
// XP2 pending 0x23596f0
void c6::unit_progression::AdjustUnitMilitaryFormation::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23596f0: ret
    */
    throw "TODO: reconstruct 0x23596f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitNWDeferredCharges
// XP2 pending 0x2433370
c6::unit_progression::AdjustUnitNWDeferredCharges::~AdjustUnitNWDeferredCharges() {
    /* XP2 assembly
    0x2433370: push   rbx
    0x2433371: mov    rbx,rdi
    0x2433374: mov    rax,QWORD PTR [rip+0x16e5715]        # 3b18a90 <vtable for GameEffects::Effects::AdjustUnitNWDeferredCharges+0xd4c98>
    0x243337b: add    rax,0x10
    0x243337f: mov    QWORD PTR [rbx],rax
    0x2433382: lea    rdi,[rbx+0x10]
    0x2433386: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x243338b: mov    rdi,rbx
    0x243338e: pop    rbx
    0x243338f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2433370";
}
// XP2 pending 0x24333a0
c6::unit_progression::AdjustUnitNWDeferredCharges::~AdjustUnitNWDeferredCharges() {
    /* XP2 assembly
    0x24333a0: push   rbx
    0x24333a1: mov    rbx,rdi
    0x24333a4: call   1f86d70 <GameEffects::Effects::AdjustUnitNWDeferredCharges::~AdjustUnitNWDeferredCharges()@plt>
    0x24333a9: mov    rdi,rbx
    0x24333ac: pop    rbx
    0x24333ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24333a0";
}
// XP2 pending 0x24c2900
c6::unit_progression::AdjustUnitNWDeferredCharges::AdjustUnitNWDeferredCharges() {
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
    throw "TODO: reconstruct 0x24c2900";
}
// XP2 pending 0x2359a70
const char * c6::unit_progression::AdjustUnitNWDeferredCharges::GetTypeName() {
    /* XP2 assembly
    0x2359a70: lea    rax,[rip+0xb3f7b1]        # 2e99228 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3af8>
    0x2359a77: ret
    */
    throw "TODO: reconstruct 0x2359a70";
}
// XP2 pending 0x2359a80
void c6::unit_progression::AdjustUnitNWDeferredCharges::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359a80: ret
    */
    throw "TODO: reconstruct 0x2359a80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitOwner
// XP2 pending 0x2433470
c6::unit_progression::AdjustUnitOwner::~AdjustUnitOwner() {
    /* XP2 assembly
    0x2433470: push   rbx
    0x2433471: mov    rbx,rdi
    0x2433474: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433479: mov    rdi,rbx
    0x243347c: pop    rbx
    0x243347d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433470";
}
// XP2 pending 0x24c43e0
c6::unit_progression::AdjustUnitOwner::AdjustUnitOwner() {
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
    throw "TODO: reconstruct 0x24c43e0";
}
// XP2 pending 0x2359ec0
const char * c6::unit_progression::AdjustUnitOwner::GetTypeName() {
    /* XP2 assembly
    0x2359ec0: lea    rax,[rip+0xb3f412]        # 2e992d9 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3ba9>
    0x2359ec7: ret
    */
    throw "TODO: reconstruct 0x2359ec0";
}
// XP2 pending 0x2359ed0
void c6::unit_progression::AdjustUnitOwner::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2359ed0: ret
    */
    throw "TODO: reconstruct 0x2359ed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitRelicUponDeath
// XP2 pending 0x2433620
c6::unit_progression::AdjustUnitRelicUponDeath::~AdjustUnitRelicUponDeath() {
    /* XP2 assembly
    0x2433620: push   rbx
    0x2433621: mov    rbx,rdi
    0x2433624: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433629: mov    rdi,rbx
    0x243362c: pop    rbx
    0x243362d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433620";
}
// XP2 pending 0x24c7570
c6::unit_progression::AdjustUnitRelicUponDeath::AdjustUnitRelicUponDeath() {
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
    throw "TODO: reconstruct 0x24c7570";
}
// XP2 pending 0x235afa0
const char * c6::unit_progression::AdjustUnitRelicUponDeath::GetTypeName() {
    /* XP2 assembly
    0x235afa0: lea    rax,[rip+0xb3e43c]        # 2e993e3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3cb3>
    0x235afa7: ret
    */
    throw "TODO: reconstruct 0x235afa0";
}
// XP2 pending 0x235afb0
void c6::unit_progression::AdjustUnitRelicUponDeath::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235afb0: ret
    */
    throw "TODO: reconstruct 0x235afb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::ChangeUnitOperationAvailable
// XP2 pending 0x2438830
c6::unit_progression::ChangeUnitOperationAvailable::~ChangeUnitOperationAvailable() {
    /* XP2 assembly
    0x2438830: push   rbx
    0x2438831: mov    rbx,rdi
    0x2438834: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438839: mov    rdi,rbx
    0x243883c: pop    rbx
    0x243883d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438830";
}
// XP2 pending 0x2617ef0
c6::unit_progression::ChangeUnitOperationAvailable::ChangeUnitOperationAvailable() {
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
    throw "TODO: reconstruct 0x2617ef0";
}
// XP2 pending 0x23d97e0
const char * c6::unit_progression::ChangeUnitOperationAvailable::GetTypeName() {
    /* XP2 assembly
    0x23d97e0: lea    rax,[rip+0xaca964]        # 2ea414b <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xea1b>
    0x23d97e7: ret
    */
    throw "TODO: reconstruct 0x23d97e0";
}
// XP2 pending 0x23d97f0
void c6::unit_progression::ChangeUnitOperationAvailable::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d97f0: ret
    */
    throw "TODO: reconstruct 0x23d97f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantAbility
// XP2 pending 0x2434330
c6::unit_progression::GrantAbility::~GrantAbility() {
    /* XP2 assembly
    0x2434330: push   rbx
    0x2434331: mov    rbx,rdi
    0x2434334: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434339: mov    rdi,rbx
    0x243433c: pop    rbx
    0x243433d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434330";
}
// XP2 pending 0x24e19a0
c6::unit_progression::GrantAbility::GrantAbility() {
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
    throw "TODO: reconstruct 0x24e19a0";
}
// XP2 pending 0x2369910
const char * c6::unit_progression::GrantAbility::GetTypeName() {
    /* XP2 assembly
    0x2369910: lea    rax,[rip+0xaa9fb5]        # 2e138cc <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1e1c>
    0x2369917: ret
    */
    throw "TODO: reconstruct 0x2369910";
}
// XP2 pending 0x2369920
void c6::unit_progression::GrantAbility::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2369920: ret
    */
    throw "TODO: reconstruct 0x2369920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPromotion
// XP2 pending 0x2434790
c6::unit_progression::GrantPromotion::~GrantPromotion() {
    /* XP2 assembly
    0x2434790: push   rbx
    0x2434791: mov    rbx,rdi
    0x2434794: mov    rax,QWORD PTR [rip+0x16ea43d]        # 3b1ebd8 <vtable for GameEffects::Effects::GrantPromotion+0xd5c90>
    0x243479b: add    rax,0x10
    0x243479f: mov    QWORD PTR [rbx],rax
    0x24347a2: lea    rdi,[rbx+0x8]
    0x24347a6: call   1eb7f90 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x24347ab: mov    rdi,rbx
    0x24347ae: pop    rbx
    0x24347af: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2434790";
}
// XP2 pending 0x24347c0
c6::unit_progression::GrantPromotion::~GrantPromotion() {
    /* XP2 assembly
    0x24347c0: push   rbx
    0x24347c1: mov    rbx,rdi
    0x24347c4: call   1e1f720 <GameEffects::Effects::GrantPromotion::~GrantPromotion()@plt>
    0x24347c9: mov    rdi,rbx
    0x24347cc: pop    rbx
    0x24347cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24347c0";
}
// XP2 pending 0x24ecd10
c6::unit_progression::GrantPromotion::GrantPromotion() {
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
    throw "TODO: reconstruct 0x24ecd10";
}
// XP2 pending 0x236c770
const char * c6::unit_progression::GrantPromotion::GetTypeName() {
    /* XP2 assembly
    0x236c770: lea    rax,[rip+0xb2e9fe]        # 2e9b175 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a45>
    0x236c777: ret
    */
    throw "TODO: reconstruct 0x236c770";
}
// XP2 pending 0x236c780
void c6::unit_progression::GrantPromotion::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236c780: push   rax
    0x236c781: lea    rsi,[rip+0xb3310c]        # 2e9f894 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa164>
    0x236c788: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236c78d: lea    rsi,[rip+0xb2bf49]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x236c794: mov    rdi,rax
    0x236c797: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236c79c: lea    rsi,[rip+0xb2e9e9]        # 2e9b18c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5a5c>
    0x236c7a3: mov    rdi,rax
    0x236c7a6: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x236c7ab: mov    rdi,rax
    0x236c7ae: pop    rax
    0x236c7af: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x236c780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantUnitWithExperience
// XP2 pending 0x2434a10
c6::unit_progression::GrantUnitWithExperience::~GrantUnitWithExperience() {
    /* XP2 assembly
    0x2434a10: push   rbx
    0x2434a11: mov    rbx,rdi
    0x2434a14: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434a19: mov    rdi,rbx
    0x2434a1c: pop    rbx
    0x2434a1d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434a10";
}
// XP2 pending 0x24f1ff0
c6::unit_progression::GrantUnitWithExperience::GrantUnitWithExperience() {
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
    throw "TODO: reconstruct 0x24f1ff0";
}
// XP2 pending 0x236e8b0
const char * c6::unit_progression::GrantUnitWithExperience::GetTypeName() {
    /* XP2 assembly
    0x236e8b0: lea    rax,[rip+0xb2cb27]        # 2e9b3de <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5cae>
    0x236e8b7: ret
    */
    throw "TODO: reconstruct 0x236e8b0";
}
// XP2 pending 0x236e8c0
void c6::unit_progression::GrantUnitWithExperience::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236e8c0: push   rbx
    0x236e8c1: mov    rbx,rdi
    0x236e8c4: lea    rsi,[rip+0xc14291]        # 2f82b5c <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IPlayerTrade, GameCore::Player::Trade>+0x25c>
    0x236e8cb: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236e8d0: lea    rsi,[rip+0xc11c15]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x236e8d7: mov    rdi,rax
    0x236e8da: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236e8df: mov    rdi,rax
    0x236e8e2: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x236e8e7: lea    rsi,[rip+0xb9b18c]        # 2f09a7a <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IAiGrandStrategic, GameCore::Cache::AI::GrandStrategic>+0x21a>
    0x236e8ee: mov    rdi,rbx
    0x236e8f1: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236e8f6: lea    rsi,[rip+0xb29de0]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x236e8fd: mov    rdi,rax
    0x236e900: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236e905: lea    rsi,[rip+0xb2ca0d]        # 2e9b319 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5be9>
    0x236e90c: mov    rdi,rax
    0x236e90f: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x236e914: mov    rdi,rax
    0x236e917: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x236e91c: lea    rsi,[rip+0xb2c67c]        # 2e9af9f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x586f>
    0x236e923: mov    rdi,rbx
    0x236e926: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236e92b: lea    rsi,[rip+0xb2c9f1]        # 2e9b323 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5bf3>
    0x236e932: mov    rdi,rax
    0x236e935: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x236e93a: lea    rsi,[rip+0xb296a2]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x236e941: mov    rdi,rax
    0x236e944: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236e949: lea    rsi,[rip+0xac0f13]        # 2e2f863 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Research, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Research*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Research::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x1d3>
    0x236e950: mov    rdi,rax
    0x236e953: pop    rbx
    0x236e954: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    throw "TODO: reconstruct 0x236e8c0";
}
#endif // XP2 scaffold
