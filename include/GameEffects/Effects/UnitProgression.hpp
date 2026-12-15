#pragma once

#include "GameCore/Unit/Progression.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"

namespace GameEffects::Effects {

// Definition arguments are resolved collection indices. Numeric arguments are signed Q8.
// Linux XP2 RVA 0x24317d0
struct AdjustCorpsArmyPrereq {
    bool corps = true;
    Simulation::UnitProgression::Id domain = 2, civic = -1, tech = -1;
    bool Initialize(bool is_corps = true, const std::string& domain_name = "DOMAIN_LAND",
                    Simulation::UnitProgression::Id civic_type = -1, Simulation::UnitProgression::Id technology_type = -1);
    bool Apply(Simulation::PlayerUnitProduction&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x247fda0
    static void Construct();
};

// Linux XP2 RVA 0x2435cf0
struct AdjustCorpsArmyModifiedStrength {
    bool corps = true;
    Simulation::UnitProgression::Id domain = 2, amount = 0;
    bool Initialize(bool is_corps = true, const std::string& domain_name = "DOMAIN_LAND", Simulation::UnitProgression::Id amount_q8 = 0);
    bool Apply(Simulation::Initialization::GrantPlayer&) const;
    bool Remove(Simulation::Initialization::GrantPlayer&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x257fe30
    static void Construct();
};

// Linux XP2 RVA 0x2432bb0
struct AdjustUnitAttackExperienceModifier {
    Simulation::UnitProgression::Id amount = 0;
    bool Initialize(Simulation::UnitProgression::Id amount_q8 = 0);
    bool Apply(GameCore::Unit::Experience&) const;
    bool Remove(GameCore::Unit::Experience&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b0be0
    static void Construct();
};

// Linux XP2 RVA 0x2432c10 0x2432c40
struct AdjustUnitBuildCharges {
    // Query the retained modifier owner at attachment and detachment. A missing
    // interface or player yields null. The affected unit may have a different owner.
    using Owner = std::function<Simulation::Initialization::GrantPlayer*()>;
    Owner owner{};
    Simulation::UnitProgression::Id amount = 0, type = -1;
    bool Initialize(const Simulation::Initialization::StartingGrants&, Owner, Simulation::UnitProgression::Id amount_q8 = 0, Simulation::UnitProgression::Id unit_type = -1);
    void AttachModifier(Simulation::UnitProgression::Id) const;
    void DetachModifier(Simulation::UnitProgression::Id) const;
    bool Apply(Simulation::UnitProgression::Unit&, Simulation::SkipTurn::Effects&, GameCore::Unit::Manager&) const;
    bool Remove(Simulation::UnitProgression::Unit&, Simulation::SkipTurn::Effects&, GameCore::Unit::Manager&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b1c00
    static void Construct();
};

// Linux XP2 RVA 0x2432f30
struct AdjustUnitExperienceLevel {
    Simulation::UnitProgression::Id amount = 0;
    bool Initialize(Simulation::UnitProgression::Id amount_q8 = 0);
    bool Apply(GameCore::Unit::Experience*) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b8250
    static void Construct();
};

// Linux XP2 RVA 0x2432f50
struct AdjustUnitExperienceModifier {
    Simulation::UnitProgression::Id amount = 0;
    bool Initialize(Simulation::UnitProgression::Id amount_q8 = 0);
    bool Apply(GameCore::Unit::Experience&) const;
    bool Remove(GameCore::Unit::Experience&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b87b0
    static void Construct();
};

// Linux XP2 RVA 0x24332f0
struct AdjustUnitMilitaryFormation {
    Simulation::UnitProgression::Id formation = -1;
    bool Initialize(const std::string& name = "NO_MILITARY_FORMATION");
    bool Apply(Simulation::UnitProgression::Unit*, const Simulation::CityTraining&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c1380
    static void Construct();
};

// Linux XP2 RVA 0x2433370 0x24333a0
struct AdjustUnitNWDeferredCharges {
    Simulation::UnitProgression::Id amount = 0;
    const GameEffects::ModifierObjectReference owner{};
    bool Initialize(Simulation::UnitProgression::Id amount_q8 = 0);
    bool Apply(Simulation::UnitProgression::Unit&) const;
    bool Remove(Simulation::UnitProgression::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c2900
    static void Construct();
};

// Linux XP2 RVA 0x2433470
struct AdjustUnitOwner {
    Simulation::UnitProgression::Id owner = -1;
    bool Initialize(std::optional<Simulation::UnitProgression::Id> modifier_player);
    bool Apply(Simulation::UnitProgression::Unit*, const Simulation::UnitOwner::Manager&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c43e0
    static void Construct();
};

// Linux XP2 RVA 0x2433620
struct AdjustUnitRelicUponDeath {
    Simulation::UnitProgression::Id source = -1;
    bool Initialize(const std::string& relic_source = {});
    bool Apply(Simulation::UnitProgression::Unit&) const;
    bool Remove(Simulation::UnitProgression::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c7570
    static void Construct();
};

// Linux XP2 RVA 0x2434330
struct GrantAbility {
    Simulation::UnitProgression::Id ability = -1;
    bool Initialize(Simulation::UnitProgression::Id ability_type = -1);
    bool Apply(Simulation::UnitProgression::Unit&, GameCore::Unit::Upgrade::Manager&) const;
    bool Remove(Simulation::UnitProgression::Unit&, GameCore::Unit::Upgrade::Manager&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24e19a0
    static void Construct();
};

// Linux XP2 RVA 0x2434790 0x24347c0
struct GrantPromotion {
    std::vector<Simulation::UnitProgression::Id> promotions{};
    bool Initialize(std::span<const Simulation::UnitProgression::Id> indices = {});
    bool Apply(GameCore::Unit::Experience&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24ecd10
    static void Construct();
};

// Linux XP2 RVA 0x2434a10
struct GrantUnitWithExperience {
    Simulation::UnitProgression::Id type = -1, experience = 0;
    bool unique_override = false;
    bool Initialize(Simulation::UnitProgression::Id experience_q8 = 0, Simulation::UnitProgression::Id unit_type = -1, bool unique = false);
    // Bind the source owner's stats and creation signal. There is no originating city.
    bool Apply(const Simulation::UnitProgression::Unit&, const Simulation::CityTraining&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24f1ff0
    static void Construct();
};

// Linux XP2 RVA 0x2438830
struct ChangeUnitOperationAvailable {
    Simulation::UnitProgression::Id operation = -1;
    bool available = false;
    bool Initialize(Simulation::UnitProgression::Id operation_type = -1, bool is_available = false);
    bool Apply(Simulation::UnitOperations::Disabled&) const;
    bool Remove(Simulation::UnitOperations::Disabled&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2617ef0
    static void Construct();
};

// Linux XP2 RVA 0x2433570
struct AdjustUnitPromoteNoFinishMoves {
    bool enabled = false;
    bool Initialize(std::optional<bool> no_finish_moves);
    bool Apply(GameCore::Unit::Experience&) const;
    bool Remove(GameCore::Unit::Experience&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24c5f50
    static void Construct();
};

// Linux XP2 RVA 0x2438180 0x2608740
struct AdjustPlayerUnitUpgradeResourceCostDiscount : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_iCostDiscount;
};

} // namespace GameEffects::Effects
