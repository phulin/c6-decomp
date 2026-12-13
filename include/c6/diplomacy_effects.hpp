#pragma once

#include "c6/diplomacy.hpp"
#include "c6/modifiers.hpp"

namespace c6::civics { struct PlayerCulture; }
namespace c6::policies { struct PlayerPolicies; struct Rules; }

namespace c6::diplomacy {

struct DiplomacyGovernment {
    const policies::PlayerPolicies& policies;
    const civics::PlayerCulture& culture;
};

// The host resolves the player interface of each modifier object.
struct DiplomacyEffectContext {
    DiplomaticRelations& relations;
    std::function<PlayerDiplomacy*(const modifiers::Object&)> player;
    Int turn = 0;
    bool unserializing = false, generating = false;
    modifiers::ModifierSystem* effects = nullptr;
    Int start_turn = 0;
    // External diplomatic thresholds (Q8) and whole regional military strength.
    std::function<Int(Int owner)> first_threshold_q8{}, second_threshold_q8{};
    std::function<Int(Int owner, Int other)> regional_strength{};
    const policies::Rules* government_rules = nullptr;
    std::map<Int, DiplomacyGovernment> governments{};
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
    Int penalty = 3 * 256, range = 8 * 256;
    bool include_capital = false;
    Int trade_value_per_modifier_point = 10 * 256;
    std::string effect_type = "NONE";
    Int max_effect_magnitude = 10 * 256, amount_per_incident = 5 * 256, turns_to_fade = 30 * 256;
    Int random_range = 3 * 256, difficulty_offset = 0;
    Int trade_bonus = 2 * 256, no_trade_penalty = 0;
    bool bonus_per_route = false, only_inbound_trade = false;
    std::optional<Int> lower_limit{};
    Int percent_of_grievances = 10 * 256, percent_of_grievances_delta = 30 * 256;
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

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyBaseEffect
public:
    // No separate body
    DiplomacyBaseEffect(const GameEffects::Effects::DiplomacyBaseEffect &);
    // No separate body
    DiplomacyBaseEffect(GameEffects::Effects::DiplomacyBaseEffect &&);
    // No separate body
    GameEffects::Effects::DiplomacyBaseEffect & operator=(const GameEffects::Effects::DiplomacyBaseEffect &);
    // No separate body
    GameEffects::Effects::DiplomacyBaseEffect & operator=(GameEffects::Effects::DiplomacyBaseEffect &&);
    // XP2 declaration 0x2434050
    // XP2 declaration 0x2434060
    virtual ~DiplomacyBaseEffect();  // virtual slot 0
    // XP2 declaration 0x2366580
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // No separate body
    uint GetModifierId() const;
    // No separate body
    void SetAccumulates(bool);
    // No separate body
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes) const = 0;  // virtual slot 16
#endif // XP2 scaffold
};

struct DiplomacySimpleEffect : DiplomacyBaseEffect {
    static constexpr Id message_sent_turn = 0x069a7776;
    DiplomacySimpleEffect();
    bool DiplomacyBaseEffect_Initialize(const modifiers::SimpleModifierDefinition&,
                                        const DiplomacyArguments&) override;
    virtual bool DiplomacySimpleEffect_Initialize(const DiplomacyArguments&);
    void AttachModifier(Int id);
    void DetachModifier(Int id);
    virtual bool CanSendStatement(Int other, Int id) const;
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

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacySimpleEffect
public:
    // XP2 declaration 0x2433e90
    // XP2 declaration 0x2434220
    virtual ~DiplomacySimpleEffect();  // virtual slot 0
    // XP2 declaration 0x2367d70
    static const char * GetTypeName();
    // XP2 declaration 0x2367d80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x235f870
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2434150
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyBrokenPromise
public:
    // XP2 declaration 0x2434070
    virtual ~DiplomacyBrokenPromise();  // virtual slot 0
    // XP2 declaration 0x2366800
    static const char * GetTypeName();
    // XP2 declaration 0x2366810
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2366990
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2434090
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyKeptPromise
public:
    // XP2 declaration 0x2434160
    virtual ~DiplomacyKeptPromise();  // virtual slot 0
    // XP2 declaration 0x2367350
    static const char * GetTypeName();
    // XP2 declaration 0x2367360
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23674e0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2434180
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyNoPromise
public:
    // XP2 declaration 0x2434190
    virtual ~DiplomacyNoPromise();  // virtual slot 0
    // XP2 declaration 0x2367530
    static const char * GetTypeName();
    // XP2 declaration 0x2367540
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23676c0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x24341b0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyBrokenPledge
public:
    // XP2 declaration 0x2436af0
    virtual ~DiplomacyBrokenPledge();  // virtual slot 0
    // XP2 declaration 0x23ac770
    static const char * GetTypeName();
    // XP2 declaration 0x23ac780
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ac900
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2436b10
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyKeptPledge
public:
    // XP2 declaration 0x2436b20
    virtual ~DiplomacyKeptPledge();  // virtual slot 0
    // XP2 declaration 0x23ac950
    static const char * GetTypeName();
    // XP2 declaration 0x23ac960
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23acae0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2436b40
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyNoPledge
public:
    // XP2 declaration 0x2436b50
    virtual ~DiplomacyNoPledge();  // virtual slot 0
    // XP2 declaration 0x23acb30
    static const char * GetTypeName();
    // XP2 declaration 0x23acb40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23accc0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2436b70
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
#endif // XP2 scaffold
};

struct DiplomacyArchaeology final : DiplomacySimpleEffect {
    DiplomacyArchaeology();
    bool DiplomacySimpleEffect_Initialize(const DiplomacyArguments&) override;
    [[nodiscard]] bool HasNewIncursions(Int other, Id since) const;
    bool CanSendStatement(Int other, Int id) const override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Int other, Int id) override;
    bool Remove(Int other, Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Int amount = 0;

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyArchaeology
public:
    // XP2 declaration 0x2434020
    virtual ~DiplomacyArchaeology();  // virtual slot 0
    // XP2 declaration 0x2365be0
    static const char * GetTypeName();
    // XP2 declaration 0x2365bf0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2365e40
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2434040
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
#endif // XP2 scaffold
};

struct DiplomacyEspionage final : DiplomacySimpleEffect {
    DiplomacyEspionage();
    bool DiplomacySimpleEffect_Initialize(const DiplomacyArguments&) override;
    [[nodiscard]] bool HasNewIncursions(Int other, Id since) const;
    bool CanSendStatement(Int other, Int id) const override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Int other, Int id) override;
    bool Remove(Int other, Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Int amount = 0;

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyEspionage
public:
    // XP2 declaration 0x24340d0
    virtual ~DiplomacyEspionage();  // virtual slot 0
    // XP2 declaration 0x2366bf0
    static const char * GetTypeName();
    // XP2 declaration 0x2366c00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2366e60
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x24340f0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
#endif // XP2 scaffold
};

struct DiplomacyForceIncursion final : DiplomacySimpleEffect {
    DiplomacyForceIncursion();
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Int other, Int id) override;
    bool Remove(Int other, Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyForceIncursion
public:
    // XP2 declaration 0x2434100
    virtual ~DiplomacyForceIncursion();  // virtual slot 0
    // XP2 declaration 0x2366eb0
    static const char * GetTypeName();
    // XP2 declaration 0x2366ec0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2367050
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2434120
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
#endif // XP2 scaffold
};

struct DiplomacyGovernments final : DiplomacySimpleEffect {
    DiplomacyGovernments();
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Int other, Int id) override;
    bool Remove(Int other, Int id) override;

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyGovernments
public:
    // XP2 declaration 0x2434130
    virtual ~DiplomacyGovernments();  // virtual slot 0
    // XP2 declaration 0x23670a0
    static const char * GetTypeName();
    // XP2 declaration 0x23670b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2367300
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
#endif // XP2 scaffold
};

struct DiplomacyOneSidedTrades final : DiplomacySimpleEffect {
    DiplomacyOneSidedTrades();
    bool DiplomacySimpleEffect_Initialize(const DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Int other, Int id) override;
    bool Remove(Int other, Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Id trade_per_point = 0;

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyOneSidedTrades
public:
    // XP2 declaration 0x24341c0
    virtual ~DiplomacyOneSidedTrades();  // virtual slot 0
    // XP2 declaration 0x2367710
    static const char * GetTypeName();
    // XP2 declaration 0x2367720
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23678d0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x24341e0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
#endif // XP2 scaffold
};

struct DiplomacySettledCities final : DiplomacySimpleEffect {
    DiplomacySettledCities();
    bool DiplomacySimpleEffect_Initialize(const DiplomacyArguments&) override;
    [[nodiscard]] bool HasNewIncursions(Int other, Id since) const;
    bool CanSendStatement(Int other, Int id) const override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Int other, Int id) override;
    bool Remove(Int other, Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    bool include_capital = false;
    Int penalty = 0, range = 0;

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacySettledCities
public:
    // XP2 declaration 0x24341f0
    virtual ~DiplomacySettledCities();  // virtual slot 0
    // XP2 declaration 0x2367920
    static const char * GetTypeName();
    // XP2 declaration 0x2367930
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2367c20
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2434210
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
#endif // XP2 scaffold
};

struct DiplomacyThirdPartyEffects final : DiplomacySimpleEffect {
    DiplomacyThirdPartyEffects();
    bool DiplomacySimpleEffect_Initialize(const DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Int other, Int id) override;
    bool Remove(Int other, Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    enum class Type {
        none, war_friend, denounce_friend, friendship_friend, alliance_friend,
        war_enemy, denounce_enemy, friendship_enemy, alliance_enemy
    };
    [[nodiscard]] Type ConvertTPETNameToEnum(const char* name) const;
    [[nodiscard]] Int CalculateDeclaredSurpriseWarOnFriend(Int first, Int second) const;
    [[nodiscard]] Int CalculateDenoucedFriend(Int first, Int second) const;
    [[nodiscard]] Int CalculateDeclaredFriendshipWithFriend(Int first, Int second) const;
    [[nodiscard]] Int CalculateAlliedWithFriend(Int first, Int second) const;
    [[nodiscard]] Int CalculateDeclaredSurpriseWarOnEnemy(Int first, Int second) const;
    [[nodiscard]] Int CalculateDenouncedEnemy(Int first, Int second) const;
    [[nodiscard]] Int CalculateDeclaredFriendshipWithEnemy(Int first, Int second) const;
    [[nodiscard]] Int CalculateAlliedWithEnemy(Int first, Int second) const;
    Type type = Type::none;
    Int max_magnitude = 0, amount = 0, turns = 0;

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyThirdPartyEffects
public:
    // XP2 declaration 0x2434240
    virtual ~DiplomacyThirdPartyEffects();  // virtual slot 0
    // XP2 declaration 0x2368260
    static const char * GetTypeName();
    // XP2 declaration 0x2368270
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2369410
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2368240
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
#endif // XP2 scaffold
};

struct DiplomacyRandomEffect final : DiplomacySimpleEffect {
    DiplomacyRandomEffect();
    bool DiplomacySimpleEffect_Initialize(const DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Int other, Int id) override;
    bool Remove(Int other, Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    static constexpr Id relationship_set = 0xe59a8aec;
    Int range = 0, difficulty_offset = 0;

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyRandomEffect
public:
    // XP2 declaration 0x2436b80
    virtual ~DiplomacyRandomEffect();  // virtual slot 0
    // XP2 declaration 0x23acd10
    static const char * GetTypeName();
    // XP2 declaration 0x23acd20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23acf50
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2436ba0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
#endif // XP2 scaffold
};

struct DiplomacyTradeRelations final : DiplomacySimpleEffect {
    DiplomacyTradeRelations();
    bool DiplomacySimpleEffect_Initialize(const DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Int other, Int id) override;
    bool Remove(Int other, Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    [[nodiscard]] bool HasTraderWaitingToRenew(Int first, Int second) const;
    Int bonus = 0, penalty = 0;
    bool per_route = false, only_inbound = false;

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyTradeRelations
public:
    // XP2 declaration 0x2436bb0
    virtual ~DiplomacyTradeRelations();  // virtual slot 0
    // XP2 declaration 0x23acfa0
    static const char * GetTypeName();
    // XP2 declaration 0x23acfb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x2436bd0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
#endif // XP2 scaffold
};

struct DiplomacyNewWarmonger final : DiplomacySimpleEffect {
    DiplomacyNewWarmonger();
    bool DiplomacySimpleEffect_Initialize(const DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Int other, Int id) override;
    bool Remove(Int other, Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Int lower_limit = 0, percent = 0;

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyNewWarmonger
public:
    // XP2 declaration 0x2438a50
    virtual ~DiplomacyNewWarmonger();  // virtual slot 0
    // XP2 declaration 0x23dc170
    static const char * GetTypeName();
    // XP2 declaration 0x23dc180
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dc300
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2438a70
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
#endif // XP2 scaffold
};

struct DiplomacyThirdPartyWarmonger final : DiplomacySimpleEffect {
    DiplomacyThirdPartyWarmonger();
    bool DiplomacySimpleEffect_Initialize(const DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Int other, Int id) override;
    bool Remove(Int other, Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    [[nodiscard]] Int GetTotalGrievancesAgainst(Int first, Int second) const;
    Int lower_limit = 0, percent = 0;

#if 0 // XP2 scaffold
// GameEffects::Effects::DiplomacyThirdPartyWarmonger
public:
    // XP2 declaration 0x2438ab0
    virtual ~DiplomacyThirdPartyWarmonger();  // virtual slot 0
    // XP2 declaration 0x23dc460
    static const char * GetTypeName();
    // XP2 declaration 0x23dc470
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dc6c0
    virtual void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;  // virtual slot 8
protected:
    // XP2 declaration 0x2438ad0
    virtual const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;  // virtual slot 16
#endif // XP2 scaffold
};

} // namespace c6::diplomacy
