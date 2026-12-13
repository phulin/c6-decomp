#pragma once

#include "c6/diplomacy.hpp"
#include "c6/modifiers.hpp"

namespace c6::diplomacy {

// The host resolves the player interface of each modifier object.
struct DiplomacyEffectContext {
    DiplomaticRelations& relations;
    std::function<PlayerDiplomacy*(const modifiers::Object&)> player;
    Int turn = 0;
    bool unserializing = false, generating = false;
    modifiers::ModifierSystem* effects = nullptr;
};

// Resolved argument values. Numeric inputs are raw signed Q8.
struct DiplomacyArguments {
    Int score_visibility = 0, reason_visibility = 256;
    Int initial_value = 0;
    std::optional<Int> max_value{};
    Int increment_turns = 0, increment_value = 256, reduction_turns = 0, reduction_value = 256;
    bool accumulates = false, update_while_dead = true;
    std::string diplomacy_key{}, statement_key{}, description{};
    Int message_throttle = 20 * 256, message_threshold = 0;
    bool hidden_agenda = false;
    std::optional<Int> per_transgression{}, per_kept_promise{}, per_kept_pledge{};
};

struct DiplomacyBaseEffect {
    DiplomacyBaseEffect();
    virtual ~DiplomacyBaseEffect() = default;
    bool Initialize(DiplomacyEffectContext&, const modifiers::Object& source,
                    const modifiers::SimpleModifierDefinition&, const DiplomacyArguments&);
    virtual bool DiplomacyBaseEffect_Initialize(const modifiers::SimpleModifierDefinition&,
                                               const DiplomacyArguments&);
    void BeforeUpdate(Int id);
    void AfterUpdate(Int id);
    bool Apply(const modifiers::Object& subject, Int id);
    bool Remove(const modifiers::Object& subject, Int id);
    virtual bool Apply(Int other, Int id);
    virtual bool Remove(Int other, Int id);
    [[nodiscard]] PlayerDiplomacy& GetOwner() const;
    [[nodiscard]] modifiers::ModifierSystem* GetGameEffects() const;
    void SetInitialValue(Int);
    void SetMaxValue(Int);
    [[nodiscard]] Int GetMaxValue() const;
    void SetIncrementValue(Int);
    void SetIncrementTurns(Int);
    void SetModifierValue(Int);
    void AccumulateExtraValue(Int amount, Int other);
    [[nodiscard]] Int GetCurrentValue(Int other) const;
    bool GetMetaDataValue(std::string_view key, const modifiers::Object& subject, Int id, Int& out_q8) const;
    bool GetMetaDataValue(std::string_view key, const modifiers::Object& subject, Int id, std::string& out) const;

    DiplomacyEffectContext* context = nullptr;
    PlayerDiplomacy* owner = nullptr;
    Int score_visibility = 0, reason_visibility = 1, reduction_value = 0, reduction_turns = 0;
    Int modifier = 0, initial_value = 0, max_value = 0, increment_value = 0, increment_turns = 0;
    bool accumulates = false, update_while_dead = true;
    std::optional<Int> override_value{};
    std::string description{};
};

struct DiplomacySimpleEffect : DiplomacyBaseEffect {
    static constexpr Id message_sent_turn = 0x069a7776;
    DiplomacySimpleEffect();
    bool DiplomacyBaseEffect_Initialize(const modifiers::SimpleModifierDefinition&,
                                        const DiplomacyArguments&) override;
    virtual bool DiplomacySimpleEffect_Initialize(const DiplomacyArguments&);
    void AttachModifier(Int id);
    void DetachModifier(Int id);
    bool CanSendStatement(Int other, Int id) const;
    [[nodiscard]] Int GetMessageThrottleTurns() const;
    using DiplomacyBaseEffect::Apply;
    using DiplomacyBaseEffect::Remove;
    bool Apply(Int other, Int id) override;
    bool Remove(Int other, Int id) override;
    [[nodiscard]] virtual bool SupportsRemove() const;
    [[nodiscard]] modifiers::Effect Bind();

    std::string diplomacy_key{}, statement_key{};
    Int throttle = 20, threshold = 0;
    Id reason = 0;
    bool hidden_agenda = false;
};

struct DiplomacyBrokenPromise final : DiplomacySimpleEffect {
    DiplomacyBrokenPromise();
    bool DiplomacySimpleEffect_Initialize(const DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Int other, Int id) override;
    bool Remove(Int other, Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Int amount = 0;
};

struct DiplomacyKeptPromise final : DiplomacySimpleEffect {
    DiplomacyKeptPromise();
    bool DiplomacySimpleEffect_Initialize(const DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Int other, Int id) override;
    bool Remove(Int other, Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Int amount = 0;
};

struct DiplomacyNoPromise final : DiplomacySimpleEffect {
    DiplomacyNoPromise();
    bool DiplomacySimpleEffect_Initialize(const DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Int other, Int id) override;
    bool Remove(Int other, Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Int amount = 0;
};

struct DiplomacyBrokenPledge final : DiplomacySimpleEffect {
    DiplomacyBrokenPledge();
    bool DiplomacySimpleEffect_Initialize(const DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Int other, Int id) override;
    bool Remove(Int other, Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Int amount = 0;
};

struct DiplomacyKeptPledge final : DiplomacySimpleEffect {
    DiplomacyKeptPledge();
    bool DiplomacySimpleEffect_Initialize(const DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Int other, Int id) override;
    bool Remove(Int other, Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Int amount = 0;
};

struct DiplomacyNoPledge final : DiplomacySimpleEffect {
    DiplomacyNoPledge();
    bool DiplomacySimpleEffect_Initialize(const DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Int other, Int id) override;
    bool Remove(Int other, Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Int amount = 0;
};

} // namespace c6::diplomacy
