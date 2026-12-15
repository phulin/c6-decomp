#pragma once

#include "XP2/Types.hpp"
#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Collections/Diplomatic.hpp"

#include <string>

namespace Simulation::CityTransfer { struct World; }
namespace GameCore::City { struct Instance; }
namespace Simulation::Initialization { struct GrantPlayer; struct Initializer; }
namespace Simulation::RangedOperations { struct Actor; struct PromotionClasses; }

namespace GameEffects::Effects {

// The host supplies definition indices and signed Q8 numeric arguments.
// Linux XP2 RVA 0x2431f60
struct AdjustNumUnitsSupported {
    std::int32_t building = -1, amount = 0;
    bool Initialize(std::int32_t building_type = -1, std::int32_t amount_q8 = 0);
    bool Apply(GameCore::City::Instance&, const Simulation::CityTransfer::World&);
    bool Remove(GameCore::City::Instance&, const Simulation::CityTransfer::World&);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2492140
    static void Construct();
};

// Linux XP2 RVA 0x2432bd0
struct AdjustUnitAttackRange {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(GameCore::Unit::Instance&) const;
    bool Remove(GameCore::Unit::Instance&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24b1140
    static void Construct();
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

// Linux XP2 RVA 0x2438550
struct AdjustUnitEnableWallAttackWholeGamePromotionClass {
    std::int32_t index = -1;
    bool Initialize(std::int32_t promotion_class = -1);
    bool Apply(Simulation::Initialization::GrantPlayer&) const;
    bool Remove(Simulation::Initialization::GrantPlayer&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2612320
    static void Construct();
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

class ProposalEffect : public Simulation::Modifiers::ObjectEffectAdapter {
public:
    explicit ProposalEffect(const ProposalBindings& bindings, const Modifiers::Object& owner = {}) : data_(bindings) {
        context = owner;
    }
protected:
    using Object = Modifiers::Object;
    using Definition = Modifiers::Definition;
    using Id = Modifiers::Id;
    const ProposalBindings& data_;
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
