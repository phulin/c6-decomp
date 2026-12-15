#pragma once

#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameEffects/Effects/Attachment.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24330e0 0x24bc2d0
struct AdjustUnitHeal : UnitEffect {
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

// Linux XP2 RVA 0x2433100
struct AdjustUnitHealingModifiers : UnitEffect {
    AdjustUnitHealingModifiers();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_Amount;
    GameCore::TerritoryTypes m_Territory;
};

// Linux XP2 RVA 0x2433120 0x24bcd90
struct AdjustUnitHealingReligionModifiers : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_Amount;
    GameCore::TerritoryTypes m_Territory;
};

// Linux XP2 RVA 0x2435c10 0x257d850
struct AdjustCityReligiousHeal : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2435d60
struct AdjustDisableHealing {
    bool disable = false, foreign = false;
    bool Initialize(std::optional<bool> disable, std::optional<bool> foreign);
    bool Apply(Simulation::Combat::PlayerHealing&) const;
    bool Remove(Simulation::Combat::PlayerHealing&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2580910
    static void Construct();
};

// Linux XP2 RVA 0x2434630 0x24e8c50
struct GrantHealAfterAction : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;
    [[nodiscard]] bool SupportsRemove() const override;
};

// Linux XP2 RVA 0x24334d0 0x24c5400
struct AdjustUnitPostCombatHeal : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_iHealAmount;
};

} // namespace GameEffects::Effects
