#pragma once
#include "GameEffects/Effects/PlayerEffect.hpp"

#include "XP2/Types.hpp"

#include <string>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2436d10
struct GrantBoostWithGreatPerson : PlayerEffect {
    GrantBoostWithGreatPerson();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::GreatPersonClassTypes m_eGreatPersonClass;
    bool m_bTechBoost;
    bool m_bOtherPlayers;
};

// Linux XP2 RVA 0x2431790 0x24317b0
struct AdjustCivicBoost : IModifierEffect {
    AdjustCivicBoost();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    bool Initialize(const EffectParameters&) override;
    void AttachModifier(int) override;
    void DetachModifier(int) override;
    void BeforeUpdate(int) override;
    void AfterUpdate(int) override;
    bool Apply(const ModifierObjectReference&, int) override;
    bool Remove(const ModifierObjectReference&, int) override;
    bool SupportsRemove() const override;
    // XP2 declaration 0x2349b80
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    bool GetMetaDataValue(const std::string&, ModifierObjectReference, int, GameCore::FixedPoint&) const override;
    bool GetMetaDataValue(const std::string&, ModifierObjectReference, int, std::string&) const override;
    virtual ~AdjustCivicBoost() = default;

private:
    ModifierObjectReference m_Owner;
    int m_Amount;
};

// Linux XP2 RVA 0x2432a30 0x2432a50
struct AdjustTechnologyBoost : IModifierEffect {
    AdjustTechnologyBoost();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    bool Initialize(const EffectParameters&) override;
    void AttachModifier(int) override;
    void DetachModifier(int) override;
    void BeforeUpdate(int) override;
    void AfterUpdate(int) override;
    bool Apply(const ModifierObjectReference&, int) override;
    bool Remove(const ModifierObjectReference&, int) override;
    bool SupportsRemove() const override;
    // XP2 declaration 0x23547a0
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    bool GetMetaDataValue(const std::string&, ModifierObjectReference, int, GameCore::FixedPoint&) const override;
    bool GetMetaDataValue(const std::string&, ModifierObjectReference, int, std::string&) const override;
    virtual ~AdjustTechnologyBoost() = default;

private:
    ModifierObjectReference m_Owner;
    int m_Amount;
};

// Linux XP2 RVA 0x2431ce0 0x248b520
struct AdjustFreeCivicBoostWonderEra : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x2431d20 0x248bfe0
struct AdjustFreeTechBoostWonderEra : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x24346b0
struct GrantPlayerRandomCivic : BaseEffect {
    GrantPlayerRandomCivic();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    bool Initialize(const EffectParameters&) override;
    bool Apply(const ModifierObjectReference&, int) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x24346d0
struct GrantPlayerRandomTechnology : BaseEffect {
    GrantPlayerRandomTechnology();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    bool Initialize(const EffectParameters&) override;
    bool Apply(const ModifierObjectReference&, int) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x24eb240 0x24eb1f0
struct GrantPlayerSpecificTechBoostGreatPerson : IModifierEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    bool Initialize(const EffectParameters&) override;
    void AttachModifier(int) override;
    void DetachModifier(int) override;
    void BeforeUpdate(int) override;
    void AfterUpdate(int) override;
    bool Apply(const ModifierObjectReference&, int) override;
    bool Remove(const ModifierObjectReference&, int) override;
    bool SupportsRemove() const override;
    // XP2 declaration 0x236c1c0
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    bool GetMetaDataValue(const std::string&, ModifierObjectReference, int, GameCore::FixedPoint&) const override;
    bool GetMetaDataValue(const std::string&, ModifierObjectReference, int, std::string&) const override;

private:
    ModifierObjectReference m_Owner;
    GameCore::TechTypes m_TechType;
    bool m_bGrantTechIfBoosted;
};

// Linux XP2 RVA 0x2434710
struct GrantPlayerSpecificTechnology : PlayerEffect {
    GrantPlayerSpecificTechnology();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::TechTypes m_TechType;
};

// Linux XP2 RVA 0x2434370
struct GrantAllTechnologyBoostByEra : PlayerEffect {
    GrantAllTechnologyBoostByEra();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::EraTypes m_StartEra;
    GameCore::EraTypes m_EndEra;
};

// Linux XP2 RVA 0x24347e0
struct GrantRandomCivicBoostByEra : PlayerEffect {
    GrantRandomCivicBoostByEra();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::EraTypes m_StartEra;
    GameCore::EraTypes m_EndEra;
    int m_Amount;
};

// Linux XP2 RVA 0x2434820
struct GrantRandomTechnologyBoostByEra : PlayerEffect {
    GrantRandomTechnologyBoostByEra();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    [[nodiscard]] bool SupportsRemove() const override;

private:
    GameCore::EraTypes m_StartEra;
    GameCore::EraTypes m_EndEra;
    int m_Amount;
};

// Linux XP2 RVA 0x2434800
struct GrantRandomCivicBoostsOnNewEra : PlayerEffect {
    GrantRandomCivicBoostsOnNewEra();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
    bool m_ApplyImmediately;
};

// Linux XP2 RVA 0x2434840
struct GrantRandomTechnologyBoostsOnNewEra : PlayerEffect {
    GrantRandomTechnologyBoostsOnNewEra();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    int m_Amount;
    bool m_ApplyImmediately;
};

} // namespace GameEffects::Effects
