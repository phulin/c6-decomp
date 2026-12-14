#pragma once

#include "c6/initialization/starting_grants.hpp"

namespace c6 {
struct CityTraining;
struct PlayerUnitProduction;
namespace unit_owner { struct Manager; }
namespace unit_upgrade { struct Manager; }
namespace unit_lifetime { struct Manager; }
}

namespace c6::unit_progression {

using initialization::Id;
using initialization::Hash;
using initialization::GrantPlayer;
using Unit = initialization::StartingUnit;

[[nodiscard]] const initialization::Player* GetPlayer(const UnitExperience&, const initialization::Initializer&);
[[nodiscard]] initialization::Player* EditPlayer(UnitExperience&, initialization::Initializer&);
[[nodiscard]] UnitExperience& EditExperience(initialization::StartingGrants&, Unit&);
[[nodiscard]] religious_units::UnitReligion& EditReligion(Unit&);
[[nodiscard]] Id GetInitialLevel(const initialization::UnitType&);
[[nodiscard]] Id NameToMilitaryFormationType(Hash);

// Definition arguments are resolved collection indices. Numeric arguments are signed Q8.
struct AdjustCorpsArmyPrereq {
    bool corps = true;
    Id domain = 2, civic = -1, tech = -1;
    bool Initialize(bool is_corps = true, const std::string& domain_name = "DOMAIN_LAND",
                    Id civic_type = -1, Id technology_type = -1);
    bool Apply(PlayerUnitProduction&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustCorpsArmyModifiedStrength {
    bool corps = true;
    Id domain = 2, amount = 0;
    bool Initialize(bool is_corps = true, const std::string& domain_name = "DOMAIN_LAND", Id amount_q8 = 0);
    bool Apply(GrantPlayer&) const;
    bool Remove(GrantPlayer&) const;

};

struct AdjustUnitAttackExperienceModifier {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(UnitExperience&) const;
    bool Remove(UnitExperience&) const;

};

struct AdjustUnitBuildCharges {
    // Query the retained modifier owner at attachment and detachment. A missing
    // interface or player yields null. The affected unit may have a different owner.
    using Owner = std::function<GrantPlayer*()>;
    Owner owner{};
    Id amount = 0, type = -1;
    bool Initialize(const initialization::StartingGrants&, Owner, Id amount_q8 = 0, Id unit_type = -1);
    void AttachModifier(Id) const;
    void DetachModifier(Id) const;
    bool Apply(Unit&, skip_turn::Effects&, unit_lifetime::Manager&) const;
    bool Remove(Unit&, skip_turn::Effects&, unit_lifetime::Manager&) const;

};

struct AdjustUnitExperienceLevel {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(UnitExperience*) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustUnitExperienceModifier {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(UnitExperience&) const;
    bool Remove(UnitExperience&) const;

};

struct AdjustUnitMilitaryFormation {
    Id formation = -1;
    bool Initialize(const std::string& name = "NO_MILITARY_FORMATION");
    bool Apply(Unit*, const CityTraining&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustUnitNWDeferredCharges {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

};

struct AdjustUnitOwner {
    Id owner = -1;
    bool Initialize(std::optional<Id> modifier_player);
    bool Apply(Unit*, const unit_owner::Manager&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct AdjustUnitRelicUponDeath {
    Id source = -1;
    bool Initialize(const std::string& relic_source = {});
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

};

struct GrantAbility {
    Id ability = -1;
    bool Initialize(Id ability_type = -1);
    bool Apply(Unit&, unit_upgrade::Manager&) const;
    bool Remove(Unit&, unit_upgrade::Manager&) const;

};

struct GrantPromotion {
    std::vector<Id> promotions{};
    bool Initialize(std::span<const Id> indices = {});
    bool Apply(UnitExperience&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct GrantUnitWithExperience {
    Id type = -1, experience = 0;
    bool unique_override = false;
    bool Initialize(Id experience_q8 = 0, Id unit_type = -1, bool unique = false);
    // Bind the source owner's stats and creation signal. There is no originating city.
    bool Apply(const Unit&, const CityTraining&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

};

struct ChangeUnitOperationAvailable {
    Id operation = -1;
    bool available = false;
    bool Initialize(Id operation_type = -1, bool is_available = false);
    bool Apply(unit_operations::Disabled&) const;
    bool Remove(unit_operations::Disabled&) const;

};

} // namespace c6::unit_progression
