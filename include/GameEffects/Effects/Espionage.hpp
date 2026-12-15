#pragma once
#include "GameEffects/Effects/Attachment.hpp"

#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24314a0 0x24789f0
struct AdjustCitySpyBonus : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x24319e0 0x2484ed0
struct AdjustDistrictWithinOneHexEspionageDefenseBonus : DistrictEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using DistrictEffect::Apply;
    using DistrictEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(DistrictReference) override;
    bool Remove(DistrictReference) override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x2434880 0x24eef40
struct GrantSpy : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2432350 0x249c4d0
struct AdjustPlayerSpyBonus : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    bool m_bOffense;
    int m_iAmount;
};

// Linux XP2 RVA 0x2432370 0x249ca30
struct AdjustPlayerStealTechBoosts : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_iAmount;
};

// Linux XP2 RVA 0x2432000 0x2493c20
struct AdjustPlayerCounterSpyYieldAwardPerLevel : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::YieldTypes m_Yield;
    int m_Amount;
    int m_PerXLevel;
};

// Linux XP2 RVA 0x24323f0 0x249d560
struct AdjustPlayerTargetCitySpyYieldPercent : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::YieldTypes m_Yield;
    int m_Percent;
};

// Linux XP2 RVA 0x24329e0 0x24ac4a0
struct AdjustSpyOperationChance : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    GameCore::UnitOperationTypes m_eOperationType;
    bool m_bOffensive;
    int m_iAmount;
};

// Linux XP2 RVA 0x2432a00 0x24aca00
struct AdjustSpyOperationTime : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    GameCore::UnitOperationTypes m_eOperationType;
    int m_iReductionPercent;
};

// Linux XP2 RVA 0x2436410 0x2592210
struct AdjustSpyOffensiveOperationTime : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_iReductionPercent;
};

// Linux XP2 RVA 0x2431ae0 0x24879d0
struct AdjustEscapeBoost : UnitEffect {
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

// Linux XP2 RVA 0x2437510 0x25e79e0
struct AdjustBoostAllSpies : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_iAmount;
    bool m_bDefense;
};

// Linux XP2 RVA 0x24329c0 0x24abf40
struct AdjustSpyEstablishTime : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_iReductionPercent;
};

// Linux XP2 RVA 0x2438320 0x260cd20
struct AdjustSpyCounterspyAdjacentLevelBoost : UnitEffect {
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

// Linux XP2 RVA 0x2438340 0x260d280
struct AdjustSpyCounterspyEntireCity : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    bool m_bEntireCity;
};

// Linux XP2 RVA 0x2436dc0 0x2436df0
struct KillEmergencyTargetSpyInCity {
    Simulation::Modifiers::Object owner{};
    bool Initialize(Simulation::Modifiers::Object);
    bool Apply(GameCore::Rules::Espionage::Shared::Instance&, Simulation::Modifiers::Collections::DiplomaticRoster&, const GameCore::City::Instance&) const;
    bool Remove() const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25a1f70
    static void Construct();
};

// Linux XP2 RVA 0x24349f0 0x24f1a90
struct GrantUnitTypeUnlimitedPromotionChoices : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::UnitTypes m_UnitType;
};

// Linux XP2 RVA 0x2434d10 0x24f96c0
struct PlayerUnitsGrantRandomBasePromotion : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::UnitTypes m_eUnitType;
};

} // namespace GameEffects::Effects
