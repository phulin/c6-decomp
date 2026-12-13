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
    throw "TODO: reconstruct 0x2435cf0";
}
// XP2 pending 0x257fe30
c6::unit_progression::AdjustCorpsArmyModifiedStrength::AdjustCorpsArmyModifiedStrength() {
    throw "TODO: reconstruct 0x257fe30";
}
// XP2 pending 0x23a4190
const char * c6::unit_progression::AdjustCorpsArmyModifiedStrength::GetTypeName() {
    throw "TODO: reconstruct 0x23a4190";
}
// XP2 pending 0x23a41a0
void c6::unit_progression::AdjustCorpsArmyModifiedStrength::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a41a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCorpsArmyPrereq
// XP2 pending 0x24317d0
c6::unit_progression::AdjustCorpsArmyPrereq::~AdjustCorpsArmyPrereq() {
    throw "TODO: reconstruct 0x24317d0";
}
// XP2 pending 0x247fda0
c6::unit_progression::AdjustCorpsArmyPrereq::AdjustCorpsArmyPrereq() {
    throw "TODO: reconstruct 0x247fda0";
}
// XP2 pending 0x2349bb0
const char * c6::unit_progression::AdjustCorpsArmyPrereq::GetTypeName() {
    throw "TODO: reconstruct 0x2349bb0";
}
// XP2 pending 0x2349bc0
void c6::unit_progression::AdjustCorpsArmyPrereq::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2349bc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAttackExperienceModifier
// XP2 pending 0x2432bb0
c6::unit_progression::AdjustUnitAttackExperienceModifier::~AdjustUnitAttackExperienceModifier() {
    throw "TODO: reconstruct 0x2432bb0";
}
// XP2 pending 0x24b0be0
c6::unit_progression::AdjustUnitAttackExperienceModifier::AdjustUnitAttackExperienceModifier() {
    throw "TODO: reconstruct 0x24b0be0";
}
// XP2 pending 0x23553f0
const char * c6::unit_progression::AdjustUnitAttackExperienceModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23553f0";
}
// XP2 pending 0x2355400
void c6::unit_progression::AdjustUnitAttackExperienceModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2355400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitBuildCharges
// XP2 pending 0x2432c10
c6::unit_progression::AdjustUnitBuildCharges::~AdjustUnitBuildCharges() {
    throw "TODO: reconstruct 0x2432c10";
}
// XP2 pending 0x2432c40
c6::unit_progression::AdjustUnitBuildCharges::~AdjustUnitBuildCharges() {
    throw "TODO: reconstruct 0x2432c40";
}
// XP2 pending 0x24b1c00
c6::unit_progression::AdjustUnitBuildCharges::AdjustUnitBuildCharges() {
    throw "TODO: reconstruct 0x24b1c00";
}
// XP2 pending 0x2355890
const char * c6::unit_progression::AdjustUnitBuildCharges::GetTypeName() {
    throw "TODO: reconstruct 0x2355890";
}
// XP2 pending 0x23558a0
void c6::unit_progression::AdjustUnitBuildCharges::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23558a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitExperienceLevel
// XP2 pending 0x2432f30
c6::unit_progression::AdjustUnitExperienceLevel::~AdjustUnitExperienceLevel() {
    throw "TODO: reconstruct 0x2432f30";
}
// XP2 pending 0x24b8250
c6::unit_progression::AdjustUnitExperienceLevel::AdjustUnitExperienceLevel() {
    throw "TODO: reconstruct 0x24b8250";
}
// XP2 pending 0x2357490
const char * c6::unit_progression::AdjustUnitExperienceLevel::GetTypeName() {
    throw "TODO: reconstruct 0x2357490";
}
// XP2 pending 0x23574a0
void c6::unit_progression::AdjustUnitExperienceLevel::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23574a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitExperienceModifier
// XP2 pending 0x2432f50
c6::unit_progression::AdjustUnitExperienceModifier::~AdjustUnitExperienceModifier() {
    throw "TODO: reconstruct 0x2432f50";
}
// XP2 pending 0x24b87b0
c6::unit_progression::AdjustUnitExperienceModifier::AdjustUnitExperienceModifier() {
    throw "TODO: reconstruct 0x24b87b0";
}
// XP2 pending 0x23575a0
const char * c6::unit_progression::AdjustUnitExperienceModifier::GetTypeName() {
    throw "TODO: reconstruct 0x23575a0";
}
// XP2 pending 0x23575b0
void c6::unit_progression::AdjustUnitExperienceModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23575b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitMilitaryFormation
// XP2 pending 0x24332f0
c6::unit_progression::AdjustUnitMilitaryFormation::~AdjustUnitMilitaryFormation() {
    throw "TODO: reconstruct 0x24332f0";
}
// XP2 pending 0x24c1380
c6::unit_progression::AdjustUnitMilitaryFormation::AdjustUnitMilitaryFormation() {
    throw "TODO: reconstruct 0x24c1380";
}
// XP2 pending 0x23596e0
const char * c6::unit_progression::AdjustUnitMilitaryFormation::GetTypeName() {
    throw "TODO: reconstruct 0x23596e0";
}
// XP2 pending 0x23596f0
void c6::unit_progression::AdjustUnitMilitaryFormation::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23596f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitNWDeferredCharges
// XP2 pending 0x2433370
c6::unit_progression::AdjustUnitNWDeferredCharges::~AdjustUnitNWDeferredCharges() {
    throw "TODO: reconstruct 0x2433370";
}
// XP2 pending 0x24333a0
c6::unit_progression::AdjustUnitNWDeferredCharges::~AdjustUnitNWDeferredCharges() {
    throw "TODO: reconstruct 0x24333a0";
}
// XP2 pending 0x24c2900
c6::unit_progression::AdjustUnitNWDeferredCharges::AdjustUnitNWDeferredCharges() {
    throw "TODO: reconstruct 0x24c2900";
}
// XP2 pending 0x2359a70
const char * c6::unit_progression::AdjustUnitNWDeferredCharges::GetTypeName() {
    throw "TODO: reconstruct 0x2359a70";
}
// XP2 pending 0x2359a80
void c6::unit_progression::AdjustUnitNWDeferredCharges::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2359a80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitOwner
// XP2 pending 0x2433470
c6::unit_progression::AdjustUnitOwner::~AdjustUnitOwner() {
    throw "TODO: reconstruct 0x2433470";
}
// XP2 pending 0x24c43e0
c6::unit_progression::AdjustUnitOwner::AdjustUnitOwner() {
    throw "TODO: reconstruct 0x24c43e0";
}
// XP2 pending 0x2359ec0
const char * c6::unit_progression::AdjustUnitOwner::GetTypeName() {
    throw "TODO: reconstruct 0x2359ec0";
}
// XP2 pending 0x2359ed0
void c6::unit_progression::AdjustUnitOwner::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2359ed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitRelicUponDeath
// XP2 pending 0x2433620
c6::unit_progression::AdjustUnitRelicUponDeath::~AdjustUnitRelicUponDeath() {
    throw "TODO: reconstruct 0x2433620";
}
// XP2 pending 0x24c7570
c6::unit_progression::AdjustUnitRelicUponDeath::AdjustUnitRelicUponDeath() {
    throw "TODO: reconstruct 0x24c7570";
}
// XP2 pending 0x235afa0
const char * c6::unit_progression::AdjustUnitRelicUponDeath::GetTypeName() {
    throw "TODO: reconstruct 0x235afa0";
}
// XP2 pending 0x235afb0
void c6::unit_progression::AdjustUnitRelicUponDeath::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235afb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::ChangeUnitOperationAvailable
// XP2 pending 0x2438830
c6::unit_progression::ChangeUnitOperationAvailable::~ChangeUnitOperationAvailable() {
    throw "TODO: reconstruct 0x2438830";
}
// XP2 pending 0x2617ef0
c6::unit_progression::ChangeUnitOperationAvailable::ChangeUnitOperationAvailable() {
    throw "TODO: reconstruct 0x2617ef0";
}
// XP2 pending 0x23d97e0
const char * c6::unit_progression::ChangeUnitOperationAvailable::GetTypeName() {
    throw "TODO: reconstruct 0x23d97e0";
}
// XP2 pending 0x23d97f0
void c6::unit_progression::ChangeUnitOperationAvailable::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d97f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantAbility
// XP2 pending 0x2434330
c6::unit_progression::GrantAbility::~GrantAbility() {
    throw "TODO: reconstruct 0x2434330";
}
// XP2 pending 0x24e19a0
c6::unit_progression::GrantAbility::GrantAbility() {
    throw "TODO: reconstruct 0x24e19a0";
}
// XP2 pending 0x2369910
const char * c6::unit_progression::GrantAbility::GetTypeName() {
    throw "TODO: reconstruct 0x2369910";
}
// XP2 pending 0x2369920
void c6::unit_progression::GrantAbility::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2369920";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPromotion
// XP2 pending 0x2434790
c6::unit_progression::GrantPromotion::~GrantPromotion() {
    throw "TODO: reconstruct 0x2434790";
}
// XP2 pending 0x24347c0
c6::unit_progression::GrantPromotion::~GrantPromotion() {
    throw "TODO: reconstruct 0x24347c0";
}
// XP2 pending 0x24ecd10
c6::unit_progression::GrantPromotion::GrantPromotion() {
    throw "TODO: reconstruct 0x24ecd10";
}
// XP2 pending 0x236c770
const char * c6::unit_progression::GrantPromotion::GetTypeName() {
    throw "TODO: reconstruct 0x236c770";
}
// XP2 pending 0x236c780
void c6::unit_progression::GrantPromotion::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236c780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantUnitWithExperience
// XP2 pending 0x2434a10
c6::unit_progression::GrantUnitWithExperience::~GrantUnitWithExperience() {
    throw "TODO: reconstruct 0x2434a10";
}
// XP2 pending 0x24f1ff0
c6::unit_progression::GrantUnitWithExperience::GrantUnitWithExperience() {
    throw "TODO: reconstruct 0x24f1ff0";
}
// XP2 pending 0x236e8b0
const char * c6::unit_progression::GrantUnitWithExperience::GetTypeName() {
    throw "TODO: reconstruct 0x236e8b0";
}
// XP2 pending 0x236e8c0
void c6::unit_progression::GrantUnitWithExperience::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x236e8c0";
}
#endif // XP2 scaffold
