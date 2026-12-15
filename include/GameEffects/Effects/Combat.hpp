#pragma once
#include "GameEffects/Effects/PlayerEffect.hpp"

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Collections/Diplomatic.hpp"

#include <string>

namespace GameCore::City { struct Instance; }
namespace Simulation::Initialization { struct GrantPlayer; struct Initializer; }

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2431f60 0x2492140
struct AdjustNumUnitsSupported : CityEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using CityEffect::Apply;
    using CityEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(CityReference) override;
    bool Remove(CityReference) override;

private:
    GameCore::BuildingTypes m_eBuildingType;
    int m_iAmount;
};

// Linux XP2 RVA 0x2432bd0 0x24b1140
struct AdjustUnitAttackRange : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    int m_Amount;
};

// Linux XP2 RVA 0x24384a0 0x2610da0
struct AdjustUnitBypassWallsPromotionClass : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    GameCore::UnitPromotionClassTypes m_PromotionClass;
};

// Linux XP2 RVA 0x2438510 0x2611860
struct AdjustUnitEnableWallAttackPromotionClass : UnitEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using UnitEffect::Apply;
    using UnitEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(UnitReference) override;
    bool Remove(UnitReference) override;

private:
    GameCore::UnitPromotionClassTypes m_PromotionClass;
};

// Linux XP2 RVA 0x2438550 0x2612320
struct AdjustUnitEnableWallAttackWholeGamePromotionClass : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::UnitPromotionClassTypes m_PromotionClass;
};

} // namespace GameEffects::Effects

namespace Simulation::Combat {

struct ProposalBindings {
    const Initialization::Initializer& game;
    std::function<std::int32_t(std::string_view)> unit_type{};
    std::span<const GameEffects::ArgumentFunction> functions{};
    // Required by effects registered through the native IModifierEffectFactory.
    GameEffects::Instance* effects = nullptr;
    [[nodiscard]] Modifiers::EffectFactory AdjacentUnitFactory(std::uint32_t type) const;
    [[nodiscard]] std::optional<Modifiers::EffectFactory> Factory(std::uint32_t type, std::string_view name) const;
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24323a0 0x24323d0
class AdjustPlayerStrengthModifier final : public IModifierEffect {
public:
    AdjustPlayerStrengthModifier();
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool Initialize(const EffectParameters&) override;
    bool Apply(const ModifierObjectReference&, int) override;
    bool Remove(const ModifierObjectReference&, int) override;
    void AttachModifier(int) override;
    void DetachModifier(int) override;
    void BeforeUpdate(int) override;
    void AfterUpdate(int) override;
    bool SupportsRemove() const override;
    // XP2 declaration 0x2350940
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const override;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const override;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const override;
    virtual ~AdjustPlayerStrengthModifier() = default;
private:
    Instance* m_pGameEffects;
    ModifierId m_ModifierId;
    ModifierObjectReference m_Owner;
    int m_Amount;
    int m_StackPercent;
    int m_Max;
    uint32_t m_Key;
    GameCore::FixedPoint m_Scalar;
    int m_AdvanceStartMultiplier;
    bool m_bInversePlayerScaling;
    int m_AmountApplied;
};

// Linux XP2 RVA 0x2435870 0x24358a0
class AdjustAlliancePlayerStrengthModifier final : public BaseEffect {
public:
    AdjustAlliancePlayerStrengthModifier();
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool Initialize(const EffectParameters&) override;
    bool Apply(const ModifierObjectReference&, int) override;
    bool Remove(const ModifierObjectReference&, int) override;
private:
    ModifierObjectReference m_Owner;
    int m_Amount;
};

// Linux XP2 RVA 0x24358c0 0x24358f0
class AdjustAttackerStrengthModifier final : public BaseEffect {
public:
    AdjustAttackerStrengthModifier();
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool Initialize(const EffectParameters&) override;
    bool Apply(const ModifierObjectReference&, int) override;
    bool Remove(const ModifierObjectReference&, int) override;
private:
    Instance* m_pGameEffects;
    ModifierId m_ModifierId;
    int m_Amount;
    int m_StackPercent;
};

// Linux XP2 RVA 0x2435d10 0x2435d40
class AdjustDefenderStrengthModifier final : public BaseEffect {
public:
    AdjustDefenderStrengthModifier();
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool Initialize(const EffectParameters&) override;
    bool Apply(const ModifierObjectReference&, int) override;
    bool Remove(const ModifierObjectReference&, int) override;
private:
    Instance* m_pGameEffects;
    ModifierId m_ModifierId;
    int m_Amount;
    int m_StackPercent;
};

// Linux XP2 RVA 0x24364b0 0x24364e0
class AdjustUnitCombatUnitCapture final : public BaseEffect {
public:
    AdjustUnitCombatUnitCapture();
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool Initialize(const EffectParameters&) override;
    bool Apply(const ModifierObjectReference&, int) override;
    bool Remove(const ModifierObjectReference&, int) override;
private:
    Instance* m_pGameEffects;
    ModifierId m_ModifierId;
    ModifierObjectReference m_Owner;
    bool m_bCanCapture;
    GameCore::UnitTypes m_eCapturedUnitType;
};

// Linux XP2 RVA 0x2438660 0x2438680
class AdjustUnitPostCombatYield final : public IModifierEffect {
public:
    AdjustUnitPostCombatYield();
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    bool Initialize(const EffectParameters&) override;
    bool Apply(const ModifierObjectReference&, int) override;
    bool Remove(const ModifierObjectReference&, int) override;
    void AttachModifier(int) override;
    void DetachModifier(int) override;
    void BeforeUpdate(int) override;
    void AfterUpdate(int) override;
    bool SupportsRemove() const override;
    // XP2 declaration 0x23d8630
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const override;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const override;
    bool GetMetaDataValue(const std::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::string & value) const override;
    virtual ~AdjustUnitPostCombatYield() = default;
private:
    ModifierObjectReference m_Owner;
    GameCore::YieldTypes m_eYield;
    int m_iPercentDefeatedStrength;
    bool m_bOnlyWhenDefeatedEarlierEraUnit;
    bool m_bReligiousCombat;
};

} // namespace GameEffects::Effects
