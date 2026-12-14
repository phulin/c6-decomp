#include "c6/unit_progression/unit_progression.hpp"

#include "c6/builder/builder.hpp"
#include "c6/player_effects/player_effects.hpp"
#include "c6/unit_operations/unit_operations.hpp"
#include "c6/unit_owner/unit_owner.hpp"
#include "c6/unit_upgrade/unit_upgrade.hpp"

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
