#pragma once

#include "c6/attachment_effects.hpp"
#include "c6/diplomatic_collections.hpp"

namespace c6::city_transfer { struct World; }
namespace c6::found_city { struct Record; }
namespace c6::initialization { struct GrantPlayer; struct Initializer; }
namespace c6::ranged_operations { struct Actor; struct PromotionClasses; }

namespace c6::combat {

// The host supplies definition indices and signed Q8 numeric arguments.
struct AdjustNumUnitsSupported {
    std::int32_t building = -1, amount = 0;
    bool Initialize(std::int32_t building_type = -1, std::int32_t amount_q8 = 0);
    bool Apply(found_city::Record&, const city_transfer::World&);
    bool Remove(found_city::Record&, const city_transfer::World&);

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustNumUnitsSupported
public:
    // XP2 declaration 0x2431f60
    virtual ~AdjustNumUnitsSupported();  // virtual slot 0
    // XP2 declaration 0x2492140
    AdjustNumUnitsSupported();
    // XP2 declaration 0x234de10
    static const char * GetTypeName();
    // XP2 declaration 0x234de20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitAttackRange {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(initialization::StartingUnit&) const;
    bool Remove(initialization::StartingUnit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAttackRange
public:
    // XP2 declaration 0x2432bd0
    virtual ~AdjustUnitAttackRange();  // virtual slot 0
    // XP2 declaration 0x24b1140
    AdjustUnitAttackRange();
    // XP2 declaration 0x23554d0
    static const char * GetTypeName();
    // XP2 declaration 0x23554e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitBypassWallsPromotionClass {
    std::int32_t index = -1;
    bool Initialize(std::int32_t promotion_class = -1);
    bool Apply(ranged_operations::Actor&, const ranged_operations::PromotionClasses&) const;
    bool Remove(ranged_operations::Actor&, const ranged_operations::PromotionClasses&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitBypassWallsPromotionClass
public:
    // XP2 declaration 0x24384a0
    virtual ~AdjustUnitBypassWallsPromotionClass();  // virtual slot 0
    // XP2 declaration 0x2610da0
    AdjustUnitBypassWallsPromotionClass();
    // XP2 declaration 0x23d7890
    static const char * GetTypeName();
    // XP2 declaration 0x23d78a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitEnableWallAttackPromotionClass {
    std::int32_t index = -1;
    bool Initialize(std::int32_t promotion_class = -1);
    bool Apply(ranged_operations::Actor&, const ranged_operations::PromotionClasses&) const;
    bool Remove(ranged_operations::Actor&, const ranged_operations::PromotionClasses&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass
public:
    // XP2 declaration 0x2438510
    virtual ~AdjustUnitEnableWallAttackPromotionClass();  // virtual slot 0
    // XP2 declaration 0x2611860
    AdjustUnitEnableWallAttackPromotionClass();
    // XP2 declaration 0x23d7af0
    static const char * GetTypeName();
    // XP2 declaration 0x23d7b00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitEnableWallAttackWholeGamePromotionClass {
    std::int32_t index = -1;
    bool Initialize(std::int32_t promotion_class = -1);
    bool Apply(initialization::GrantPlayer&) const;
    bool Remove(initialization::GrantPlayer&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass
public:
    // XP2 declaration 0x2438550
    virtual ~AdjustUnitEnableWallAttackWholeGamePromotionClass();  // virtual slot 0
    // XP2 declaration 0x2612320
    AdjustUnitEnableWallAttackWholeGamePromotionClass();
    // XP2 declaration 0x23d7ca0
    static const char * GetTypeName();
    // XP2 declaration 0x23d7cb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

// Resolve the owner interfaces on each call. The global game provides the
// calendar and player counts. Property fallback requires the owner's game.
struct ProposalBindings {
    const initialization::Initializer& game;
    std::function<const initialization::Player*(const modifiers::Object&)> player{};
    std::function<const initialization::StartingUnit*(const modifiers::Object&)> unit{};
    std::function<const initialization::Initializer*(const modifiers::Object&)> owner_game{};
    std::function<std::optional<modifiers::collections::AllianceReference>(const modifiers::Object&)> alliance{};
    std::function<std::int32_t(std::string_view)> unit_type{}, yield_type{};
    std::span<const modifiers::ArgumentFunction> functions{};
    [[nodiscard]] std::optional<modifiers::EffectFactory> Factory(std::uint32_t type, std::string_view name) const;
};

class ProposalEffect : public modifiers::BaseEffect {
public:
    explicit ProposalEffect(const ProposalBindings& bindings) : data_(bindings) {}
protected:
    using Object = modifiers::Object;
    using Definition = modifiers::Definition;
    using Id = modifiers::Id;
    const ProposalBindings& data_;
};

class AdjustPlayerStrengthModifier final : public ProposalEffect {
public:
    using ProposalEffect::ProposalEffect;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    void AttachModifier(Id) override;
    void DetachModifier(Id) override;
    void BeforeUpdate(Id) override;
    void AfterUpdate(Id) override;
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
    bool SupportsRemove() const override;
private:
    std::string name_;
    Id amount_ = 0, stack_percent_ = 100, max_ = INT32_MAX;
    std::uint32_t key_ = UINT32_MAX;
    Id scalar_q8_ = 256, advanced_start_ = 0;
    bool inverse_ = false;
    Id total_ = 0;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerStrengthModifier
public:
    // XP2 declaration 0x249cfe0
    AdjustPlayerStrengthModifier();
    // No separate body
    AdjustPlayerStrengthModifier(const GameEffects::Effects::AdjustPlayerStrengthModifier &);
    // No separate body
    AdjustPlayerStrengthModifier(GameEffects::Effects::AdjustPlayerStrengthModifier &&);
    // No separate body
    GameEffects::Effects::AdjustPlayerStrengthModifier & operator=(const GameEffects::Effects::AdjustPlayerStrengthModifier &);
    // No separate body
    GameEffects::Effects::AdjustPlayerStrengthModifier & operator=(GameEffects::Effects::AdjustPlayerStrengthModifier &&);
    // XP2 declaration 0x24323a0
    // XP2 declaration 0x24323d0
    virtual ~AdjustPlayerStrengthModifier();  // virtual slot 0
    // XP2 declaration 0x2350290
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2350940
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
    // XP2 declaration 0x2350970
    virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;  // virtual slot 9
    // XP2 declaration 0x2350980
    virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;  // virtual slot 10
#endif // XP2 scaffold
};

class AdjustAlliancePlayerStrengthModifier final : public ProposalEffect {
public:
    using ProposalEffect::ProposalEffect;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
private:
    Id amount_ = 0;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAlliancePlayerStrengthModifier
public:
    // XP2 declaration 0x2574c30
    AdjustAlliancePlayerStrengthModifier();
    // No separate body
    AdjustAlliancePlayerStrengthModifier(const GameEffects::Effects::AdjustAlliancePlayerStrengthModifier &);
    // No separate body
    AdjustAlliancePlayerStrengthModifier(GameEffects::Effects::AdjustAlliancePlayerStrengthModifier &&);
    // No separate body
    GameEffects::Effects::AdjustAlliancePlayerStrengthModifier & operator=(const GameEffects::Effects::AdjustAlliancePlayerStrengthModifier &);
    // No separate body
    GameEffects::Effects::AdjustAlliancePlayerStrengthModifier & operator=(GameEffects::Effects::AdjustAlliancePlayerStrengthModifier &&);
    // XP2 declaration 0x2435870
    // XP2 declaration 0x24358a0
    virtual ~AdjustAlliancePlayerStrengthModifier();  // virtual slot 0
    // XP2 declaration 0x23a1a50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class AdjustAttackerStrengthModifier final : public ProposalEffect {
public:
    using ProposalEffect::ProposalEffect;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
private:
    std::string name_;
    Id amount_ = 0, stack_percent_ = 100;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAttackerStrengthModifier
public:
    // XP2 declaration 0x25751a0
    AdjustAttackerStrengthModifier();
    // No separate body
    AdjustAttackerStrengthModifier(const GameEffects::Effects::AdjustAttackerStrengthModifier &);
    // No separate body
    AdjustAttackerStrengthModifier(GameEffects::Effects::AdjustAttackerStrengthModifier &&);
    // No separate body
    GameEffects::Effects::AdjustAttackerStrengthModifier & operator=(const GameEffects::Effects::AdjustAttackerStrengthModifier &);
    // No separate body
    GameEffects::Effects::AdjustAttackerStrengthModifier & operator=(GameEffects::Effects::AdjustAttackerStrengthModifier &&);
    // XP2 declaration 0x24358c0
    // XP2 declaration 0x24358f0
    virtual ~AdjustAttackerStrengthModifier();  // virtual slot 0
    // XP2 declaration 0x23a1c50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class AdjustDefenderStrengthModifier final : public ProposalEffect {
public:
    using ProposalEffect::ProposalEffect;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
private:
    std::string name_;
    Id amount_ = 0, stack_percent_ = 100;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDefenderStrengthModifier
public:
    // XP2 declaration 0x25803a0
    AdjustDefenderStrengthModifier();
    // No separate body
    AdjustDefenderStrengthModifier(const GameEffects::Effects::AdjustDefenderStrengthModifier &);
    // No separate body
    AdjustDefenderStrengthModifier(GameEffects::Effects::AdjustDefenderStrengthModifier &&);
    // No separate body
    GameEffects::Effects::AdjustDefenderStrengthModifier & operator=(const GameEffects::Effects::AdjustDefenderStrengthModifier &);
    // No separate body
    GameEffects::Effects::AdjustDefenderStrengthModifier & operator=(GameEffects::Effects::AdjustDefenderStrengthModifier &&);
    // XP2 declaration 0x2435d10
    // XP2 declaration 0x2435d40
    virtual ~AdjustDefenderStrengthModifier();  // virtual slot 0
    // XP2 declaration 0x23a4350
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class AdjustUnitCombatUnitCapture final : public ProposalEffect {
public:
    using ProposalEffect::ProposalEffect;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Object&) override;
    bool Remove(const Object&) override;
private:
    bool capture_ = false;
    Id type_ = -1;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitCombatUnitCapture
public:
    // XP2 declaration 0x2593db0
    AdjustUnitCombatUnitCapture();
    // No separate body
    AdjustUnitCombatUnitCapture(const GameEffects::Effects::AdjustUnitCombatUnitCapture &);
    // No separate body
    AdjustUnitCombatUnitCapture(GameEffects::Effects::AdjustUnitCombatUnitCapture &&);
    // No separate body
    GameEffects::Effects::AdjustUnitCombatUnitCapture & operator=(const GameEffects::Effects::AdjustUnitCombatUnitCapture &);
    // No separate body
    GameEffects::Effects::AdjustUnitCombatUnitCapture & operator=(GameEffects::Effects::AdjustUnitCombatUnitCapture &&);
    // XP2 declaration 0x24364b0
    // XP2 declaration 0x24364e0
    virtual ~AdjustUnitCombatUnitCapture();  // virtual slot 0
    // XP2 declaration 0x23a9020
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class AdjustUnitPostCombatYield final : public ProposalEffect {
public:
    using ProposalEffect::ProposalEffect;
    static std::string_view GetTypeName();
    bool Initialize(const Definition&) override;
    bool Apply(const Object&) override;
    void AttachModifier(Id) override;
    void DetachModifier(Id) override;
    bool Remove(const Object&) override;
    void BeforeUpdate(Id) override;
    void AfterUpdate(Id) override;
    bool SupportsRemove() const override;
private:
    Id yield_ = -1, percent_ = 0;
    bool earlier_ = false, religious_ = false;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPostCombatYield
public:
    // XP2 declaration 0x2614e40
    AdjustUnitPostCombatYield();
    // No separate body
    AdjustUnitPostCombatYield(const GameEffects::Effects::AdjustUnitPostCombatYield &);
    // No separate body
    AdjustUnitPostCombatYield(GameEffects::Effects::AdjustUnitPostCombatYield &&);
    // No separate body
    GameEffects::Effects::AdjustUnitPostCombatYield & operator=(const GameEffects::Effects::AdjustUnitPostCombatYield &);
    // No separate body
    GameEffects::Effects::AdjustUnitPostCombatYield & operator=(GameEffects::Effects::AdjustUnitPostCombatYield &&);
    // XP2 declaration 0x2438660
    // XP2 declaration 0x2438680
    virtual ~AdjustUnitPostCombatYield();  // virtual slot 0
    // XP2 declaration 0x23d83f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d8630
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
    // XP2 declaration 0x23d8640
    virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;  // virtual slot 9
    // XP2 declaration 0x23d8650
    virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;  // virtual slot 10
#endif // XP2 scaffold
};

} // namespace c6::combat
