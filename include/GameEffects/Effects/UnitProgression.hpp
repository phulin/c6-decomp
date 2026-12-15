#pragma once
#include "GameEffects/Effects/Attachment.hpp"

#include "GameCore/Unit/Progression.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"

namespace Simulation::UnitOperations { struct Disabled; }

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

// Linux XP2 RVA 0x2432bb0 0x24b0be0
struct AdjustUnitAttackExperienceModifier : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_iAmount;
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

// Linux XP2 RVA 0x2432f30 0x24b8250
struct AdjustUnitExperienceLevel : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2432f50 0x24b87b0
struct AdjustUnitExperienceModifier : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x24332f0 0x24c1380
struct AdjustUnitMilitaryFormation : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::MilitaryFormationTypes m_eFormationType;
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

// Linux XP2 RVA 0x2433470 0x24c43e0
struct AdjustUnitOwner : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::PlayerTypes m_OwnerID;
};

// Linux XP2 RVA 0x2433620 0x24c7570
struct AdjustUnitRelicUponDeath : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    GameCore::RelicSource m_eRelicSource;
};

// Linux XP2 RVA 0x2434330 0x24e19a0
struct GrantAbility : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    GameCore::UnitAbilityTypes m_Ability;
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

// Linux XP2 RVA 0x2434a10 0x24f1ff0
struct GrantUnitWithExperience : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::UnitTypes m_UnitType;
    int m_Experience;
    bool m_UniqueOverride;
};

// Linux XP2 RVA 0x2438830 0x2617ef0
struct ChangeUnitOperationAvailable : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    GameCore::UnitOperationTypes m_eOperationType;
    bool m_bAvailable;
};

// Linux XP2 RVA 0x2433570 0x24c5f50
struct AdjustUnitPromoteNoFinishMoves : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    bool m_NoFinishMoves;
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
