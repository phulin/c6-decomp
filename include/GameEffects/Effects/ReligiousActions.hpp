#pragma once

#include "GameCore/Unit/Operations/Apostle.hpp"
#include "GameCore/Unit/Operations/ReligiousActions.hpp"
#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2437430 0x25e5430
struct AdjustAnyoneCondemnsFavor : BaseEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    bool Initialize(const EffectParameters&) override;
    bool Apply(const ModifierObjectReference&, int) override;
    bool Remove(const ModifierObjectReference&, int) override;

private:
    int m_iAmount;
    GameCore::ReligionTypes m_eReligion;
};

// Linux XP2 RVA 0x2437810 0x25efaa0
struct AdjustCondemnProhibited : BaseEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    bool Initialize(const EffectParameters&) override;
    bool Apply(const ModifierObjectReference&, int) override;
    bool Remove(const ModifierObjectReference&, int) override;

private:
    bool m_Prohibited;
    GameCore::ReligionTypes m_eReligion;
};

// Linux XP2 RVA 0x24328e0 0x24a99a0
struct AdjustReligiousCombatLoss : BeliefEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using BeliefEffect::Apply;
    using BeliefEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(BeliefReference) override;
    bool Remove(BeliefReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    int m_iReductionPercent;
};

// Linux XP2 RVA 0x2435bf0 0x257d2f0
struct AdjustCityReligiousCombatBonus : CityEffect {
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

// Linux XP2 RVA 0x24386c0 0x2615900
struct AdjustUnitsReligiousStrengthByRelionType : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::ReligionTypes m_eReligion;
    int m_Amount;
};

// Linux XP2 RVA 0x2435b90 0x257c2d0
struct AdjustCityReligionIgnoreCombat : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    bool m_bEnable;
};

// Linux XP2 RVA 0x2436520 0x2594880
struct AdjustUnitDirectLoyaltyDamage : UnitEffect {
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

// Linux XP2 RVA 0x2435ed0 0x2583fd0
struct AdjustInquisitionStartCharges : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x2432d40 0x2432d70
struct AdjustUnitConvertsBarbarians {
    Simulation::ApostleOperations::Id converts = 0;
    const GameEffects::ModifierObjectReference owner{};
    bool Initialize(std::optional<bool> value = {});
    bool Apply(Simulation::ApostleOperations::Unit&) const;
    bool Remove(Simulation::ApostleOperations::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b4710
    static void Construct();
};

} // namespace GameEffects::Effects
