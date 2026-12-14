#pragma once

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

};

struct AdjustUnitAttackRange {
    std::int32_t amount = 0;
    bool Initialize(std::int32_t amount_q8 = 0);
    bool Apply(initialization::StartingUnit&) const;
    bool Remove(initialization::StartingUnit&) const;

};

struct AdjustUnitBypassWallsPromotionClass {
    std::int32_t index = -1;
    bool Initialize(std::int32_t promotion_class = -1);
    bool Apply(ranged_operations::Actor&, const ranged_operations::PromotionClasses&) const;
    bool Remove(ranged_operations::Actor&, const ranged_operations::PromotionClasses&) const;

};

struct AdjustUnitEnableWallAttackPromotionClass {
    std::int32_t index = -1;
    bool Initialize(std::int32_t promotion_class = -1);
    bool Apply(ranged_operations::Actor&, const ranged_operations::PromotionClasses&) const;
    bool Remove(ranged_operations::Actor&, const ranged_operations::PromotionClasses&) const;

};

struct AdjustUnitEnableWallAttackWholeGamePromotionClass {
    std::int32_t index = -1;
    bool Initialize(std::int32_t promotion_class = -1);
    bool Apply(initialization::GrantPlayer&) const;
    bool Remove(initialization::GrantPlayer&) const;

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

};

} // namespace c6::combat
