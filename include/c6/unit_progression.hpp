#pragma once

#include "c6/starting_grants.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCorpsArmyPrereq
public:
    // XP2 declaration 0x24317d0
    virtual ~AdjustCorpsArmyPrereq();  // virtual slot 0
    // XP2 declaration 0x247fda0
    AdjustCorpsArmyPrereq();
    // XP2 declaration 0x2349bb0
    static const char * GetTypeName();
    // XP2 declaration 0x2349bc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustCorpsArmyModifiedStrength {
    bool corps = true;
    Id domain = 2, amount = 0;
    bool Initialize(bool is_corps = true, const std::string& domain_name = "DOMAIN_LAND", Id amount_q8 = 0);
    bool Apply(GrantPlayer&) const;
    bool Remove(GrantPlayer&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCorpsArmyModifiedStrength
public:
    // XP2 declaration 0x2435cf0
    virtual ~AdjustCorpsArmyModifiedStrength();  // virtual slot 0
    // XP2 declaration 0x257fe30
    AdjustCorpsArmyModifiedStrength();
    // XP2 declaration 0x23a4190
    static const char * GetTypeName();
    // XP2 declaration 0x23a41a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitAttackExperienceModifier {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(UnitExperience&) const;
    bool Remove(UnitExperience&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAttackExperienceModifier
public:
    // XP2 declaration 0x2432bb0
    virtual ~AdjustUnitAttackExperienceModifier();  // virtual slot 0
    // XP2 declaration 0x24b0be0
    AdjustUnitAttackExperienceModifier();
    // XP2 declaration 0x23553f0
    static const char * GetTypeName();
    // XP2 declaration 0x2355400
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitBuildCharges
public:
    // XP2 declaration 0x2432c10
    // XP2 declaration 0x2432c40
    virtual ~AdjustUnitBuildCharges();  // virtual slot 0
    // XP2 declaration 0x24b1c00
    AdjustUnitBuildCharges();
    // XP2 declaration 0x2355890
    static const char * GetTypeName();
    // XP2 declaration 0x23558a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitExperienceLevel {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(UnitExperience*) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitExperienceLevel
public:
    // XP2 declaration 0x2432f30
    virtual ~AdjustUnitExperienceLevel();  // virtual slot 0
    // XP2 declaration 0x24b8250
    AdjustUnitExperienceLevel();
    // XP2 declaration 0x2357490
    static const char * GetTypeName();
    // XP2 declaration 0x23574a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitExperienceModifier {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(UnitExperience&) const;
    bool Remove(UnitExperience&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitExperienceModifier
public:
    // XP2 declaration 0x2432f50
    virtual ~AdjustUnitExperienceModifier();  // virtual slot 0
    // XP2 declaration 0x24b87b0
    AdjustUnitExperienceModifier();
    // XP2 declaration 0x23575a0
    static const char * GetTypeName();
    // XP2 declaration 0x23575b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitMilitaryFormation {
    Id formation = -1;
    bool Initialize(const std::string& name = "NO_MILITARY_FORMATION");
    bool Apply(Unit*, const CityTraining&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitMilitaryFormation
public:
    // XP2 declaration 0x24332f0
    virtual ~AdjustUnitMilitaryFormation();  // virtual slot 0
    // XP2 declaration 0x24c1380
    AdjustUnitMilitaryFormation();
    // XP2 declaration 0x23596e0
    static const char * GetTypeName();
    // XP2 declaration 0x23596f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitNWDeferredCharges {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitNWDeferredCharges
public:
    // XP2 declaration 0x2433370
    // XP2 declaration 0x24333a0
    virtual ~AdjustUnitNWDeferredCharges();  // virtual slot 0
    // XP2 declaration 0x24c2900
    AdjustUnitNWDeferredCharges();
    // XP2 declaration 0x2359a70
    static const char * GetTypeName();
    // XP2 declaration 0x2359a80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitOwner {
    Id owner = -1;
    bool Initialize(std::optional<Id> modifier_player);
    bool Apply(Unit*, const unit_owner::Manager&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitOwner
public:
    // XP2 declaration 0x2433470
    virtual ~AdjustUnitOwner();  // virtual slot 0
    // XP2 declaration 0x24c43e0
    AdjustUnitOwner();
    // XP2 declaration 0x2359ec0
    static const char * GetTypeName();
    // XP2 declaration 0x2359ed0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitRelicUponDeath {
    Id source = -1;
    bool Initialize(const std::string& relic_source = {});
    bool Apply(Unit&) const;
    bool Remove(Unit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitRelicUponDeath
public:
    // XP2 declaration 0x2433620
    virtual ~AdjustUnitRelicUponDeath();  // virtual slot 0
    // XP2 declaration 0x24c7570
    AdjustUnitRelicUponDeath();
    // XP2 declaration 0x235afa0
    static const char * GetTypeName();
    // XP2 declaration 0x235afb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantAbility {
    Id ability = -1;
    bool Initialize(Id ability_type = -1);
    bool Apply(Unit&, unit_upgrade::Manager&) const;
    bool Remove(Unit&, unit_upgrade::Manager&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantAbility
public:
    // XP2 declaration 0x2434330
    virtual ~GrantAbility();  // virtual slot 0
    // XP2 declaration 0x24e19a0
    GrantAbility();
    // XP2 declaration 0x2369910
    static const char * GetTypeName();
    // XP2 declaration 0x2369920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantPromotion {
    std::vector<Id> promotions{};
    bool Initialize(std::span<const Id> indices = {});
    bool Apply(UnitExperience&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantPromotion
public:
    // XP2 declaration 0x2434790
    // XP2 declaration 0x24347c0
    virtual ~GrantPromotion();  // virtual slot 0
    // XP2 declaration 0x24ecd10
    GrantPromotion();
    // XP2 declaration 0x236c770
    static const char * GetTypeName();
    // XP2 declaration 0x236c780
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct GrantUnitWithExperience {
    Id type = -1, experience = 0;
    bool unique_override = false;
    bool Initialize(Id experience_q8 = 0, Id unit_type = -1, bool unique = false);
    // Bind the source owner's stats and creation signal. There is no originating city.
    bool Apply(const Unit&, const CityTraining&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantUnitWithExperience
public:
    // XP2 declaration 0x2434a10
    virtual ~GrantUnitWithExperience();  // virtual slot 0
    // XP2 declaration 0x24f1ff0
    GrantUnitWithExperience();
    // XP2 declaration 0x236e8b0
    static const char * GetTypeName();
    // XP2 declaration 0x236e8c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct ChangeUnitOperationAvailable {
    Id operation = -1;
    bool available = false;
    bool Initialize(Id operation_type = -1, bool is_available = false);
    bool Apply(unit_operations::Disabled&) const;
    bool Remove(unit_operations::Disabled&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::ChangeUnitOperationAvailable
public:
    // XP2 declaration 0x2438830
    virtual ~ChangeUnitOperationAvailable();  // virtual slot 0
    // XP2 declaration 0x2617ef0
    ChangeUnitOperationAvailable();
    // XP2 declaration 0x23d97e0
    static const char * GetTypeName();
    // XP2 declaration 0x23d97f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::unit_progression
