#pragma once

#include "xp2/types.hpp"

#include "c6/modifiers/attachment_effects.hpp"
#include "c6/modifiers/collections/diplomatic.hpp"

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

public:
    // XP2 declaration 0x234de10
    static const char * GetTypeName();
    // XP2 declaration 0x234de20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2431f60
    void Destruct();
    // XP2 declaration 0x2492140
    static void Construct();
};

struct AdjustUnitAttackRange {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(initialization::StartingUnit&) const;
    bool Remove(initialization::StartingUnit&) const;

public:
    // XP2 declaration 0x23554d0
    static const char * GetTypeName();
    // XP2 declaration 0x23554e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2432bd0
    void Destruct();
    // XP2 declaration 0x24b1140
    static void Construct();
};

struct AdjustUnitBypassWallsPromotionClass {
    std::int32_t index = -1;
    bool Initialize(std::int32_t promotion_class = -1);
    bool Apply(ranged_operations::Actor&, const ranged_operations::PromotionClasses&) const;
    bool Remove(ranged_operations::Actor&, const ranged_operations::PromotionClasses&) const;

public:
    // XP2 declaration 0x23d7890
    static const char * GetTypeName();
    // XP2 declaration 0x23d78a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24384a0
    void Destruct();
    // XP2 declaration 0x2610da0
    static void Construct();
};

struct AdjustUnitEnableWallAttackPromotionClass {
    std::int32_t index = -1;
    bool Initialize(std::int32_t promotion_class = -1);
    bool Apply(ranged_operations::Actor&, const ranged_operations::PromotionClasses&) const;
    bool Remove(ranged_operations::Actor&, const ranged_operations::PromotionClasses&) const;

public:
    // XP2 declaration 0x23d7af0
    static const char * GetTypeName();
    // XP2 declaration 0x23d7b00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438510
    void Destruct();
    // XP2 declaration 0x2611860
    static void Construct();
};

struct AdjustUnitEnableWallAttackWholeGamePromotionClass {
    std::int32_t index = -1;
    bool Initialize(std::int32_t promotion_class = -1);
    bool Apply(initialization::GrantPlayer&) const;
    bool Remove(initialization::GrantPlayer&) const;

public:
    // XP2 declaration 0x23d7ca0
    static const char * GetTypeName();
    // XP2 declaration 0x23d7cb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2438550
    void Destruct();
    // XP2 declaration 0x2612320
    static void Construct();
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

public:
    // XP2 declaration 0x2350290
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2350940
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2350970
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    bool GetMetaDataValue(const ::xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x2350980
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;
    bool GetMetaDataValue(const ::xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, ::xp2::Type<"std::__1::string"> & value) const;
    // XP2 declaration 0x24323a0
    // XP2 declaration 0x24323d0
    void Destruct();
    // XP2 declaration 0x249cfe0
    static void Construct();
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

public:
    // XP2 declaration 0x23a1a50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435870
    // XP2 declaration 0x24358a0
    void Destruct();
    // XP2 declaration 0x2574c30
    static void Construct();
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

public:
    // XP2 declaration 0x23a1c50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24358c0
    // XP2 declaration 0x24358f0
    void Destruct();
    // XP2 declaration 0x25751a0
    static void Construct();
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

public:
    // XP2 declaration 0x23a4350
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2435d10
    // XP2 declaration 0x2435d40
    void Destruct();
    // XP2 declaration 0x25803a0
    static void Construct();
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

public:
    // XP2 declaration 0x23a9020
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24364b0
    // XP2 declaration 0x24364e0
    void Destruct();
    // XP2 declaration 0x2593db0
    static void Construct();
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

public:
    // XP2 declaration 0x23d83f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23d8630
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x23d8640
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    bool GetMetaDataValue(const ::xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const;
    // XP2 declaration 0x23d8650
    // DWARF: virtual bool GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const;
    bool GetMetaDataValue(const ::xp2::Type<"std::__1::string"> & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, ::xp2::Type<"std::__1::string"> & value) const;
    // XP2 declaration 0x2438660
    // XP2 declaration 0x2438680
    void Destruct();
    // XP2 declaration 0x2614e40
    static void Construct();
};

} // namespace c6::combat
