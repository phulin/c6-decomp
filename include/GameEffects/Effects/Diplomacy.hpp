#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Diplomacy/Manager.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"

namespace GameCore::Player { struct Culture; }
namespace Simulation::Policies { struct PlayerPolicies; struct Rules; }

namespace Simulation::Diplomacy {

struct DiplomacyGovernment {
    const Policies::PlayerPolicies& policies;
    const GameCore::Player::Culture& culture;
};

// The host resolves the player interface of each modifier object.
struct DiplomacyEffectContext {
    GameCore::Game::DiplomaticRelations& relations;
    std::function<GameCore::Player::Diplomacy*(const Modifiers::Object&)> player;
    Int turn = 0;
    bool unserializing = false, generating = false;
    GameEffects::ModifierSystem* effects = nullptr;
    Int start_turn = 0;
    // External diplomatic thresholds (Q8) and whole regional military strength.
    std::function<Int(Int owner)> first_threshold_q8{}, second_threshold_q8{};
    std::function<Int(Int owner, Int other)> regional_strength{};
    const Policies::Rules* government_rules = nullptr;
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
    Int conversion_penalty = 2 * 256;
    Int city_gain_upper_bound = 3 * 256, city_gain_lower_bound = 0, score_per_city = 3 * 256;
    Int trade_bonus = 2 * 256, no_trade_penalty = 0;
    bool bonus_per_route = false, only_inbound_trade = false;
    std::optional<Int> lower_limit{};
    Int percent_of_grievances = 10 * 256, percent_of_grievances_delta = 30 * 256;
};

}

namespace GameEffects::Effects {

struct DiplomacyBaseEffect {
    DiplomacyBaseEffect();
    // Linux XP2 RVA 0x2434050 0x2434060
    virtual ~DiplomacyBaseEffect() = default;
    bool Initialize(Simulation::Diplomacy::DiplomacyEffectContext&, const Simulation::Modifiers::Object& source,
                    const GameEffects::SimpleModifierDefinition&, const Simulation::Diplomacy::DiplomacyArguments&);
    virtual bool DiplomacyBaseEffect_Initialize(const GameEffects::SimpleModifierDefinition&,
                                               const Simulation::Diplomacy::DiplomacyArguments&);
    virtual void AttachModifier(Simulation::Diplomacy::Int id) = 0;
    virtual void DetachModifier(Simulation::Diplomacy::Int id) = 0;
    [[nodiscard]] virtual bool SupportsRemove() const = 0;
    [[nodiscard]] virtual const std::string& Description() const = 0;
    void BeforeUpdate(Simulation::Diplomacy::Int id);
    void AfterUpdate(Simulation::Diplomacy::Int id);
    bool Apply(const Simulation::Modifiers::Object& subject, Simulation::Diplomacy::Int id);
    bool Remove(const Simulation::Modifiers::Object& subject, Simulation::Diplomacy::Int id);
    virtual bool Apply(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id);
    virtual bool Remove(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id);
    [[nodiscard]] GameCore::Player::Diplomacy& GetOwner() const;
    [[nodiscard]] GameEffects::ModifierSystem* GetGameEffects() const;
    void SetInitialValue(Simulation::Diplomacy::Int);
    void SetMaxValue(Simulation::Diplomacy::Int);
    [[nodiscard]] Simulation::Diplomacy::Int GetMaxValue() const;
    void SetIncrementValue(Simulation::Diplomacy::Int);
    void SetIncrementTurns(Simulation::Diplomacy::Int);
    void SetModifierValue(Simulation::Diplomacy::Int);
    void AccumulateExtraValue(Simulation::Diplomacy::Int amount, Simulation::Diplomacy::Int other);
    [[nodiscard]] Simulation::Diplomacy::Int GetCurrentValue(Simulation::Diplomacy::Int other) const;
    bool GetMetaDataValue(std::string_view key, const Simulation::Modifiers::Object& subject, Simulation::Diplomacy::Int id, Simulation::Diplomacy::Int& out_q8) const;
    bool GetMetaDataValue(std::string_view key, const Simulation::Modifiers::Object& subject, Simulation::Diplomacy::Int id, std::string& out) const;

    Simulation::Diplomacy::DiplomacyEffectContext* context = nullptr;
    GameCore::Player::Diplomacy* owner = nullptr;
    Simulation::Diplomacy::Int score_visibility = 0, reason_visibility = 1, reduction_value = 0, reduction_turns = 0;
    Simulation::Diplomacy::Int modifier = 0, initial_value = 0, max_value = 0, increment_value = 0, increment_turns = 0;
    bool accumulates = false, update_while_dead = true;
    std::optional<Simulation::Diplomacy::Int> override_value{};

public:
    // XP2 declaration 0x2366580
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
};

// Linux XP2 RVA 0x2433e90 0x2434220
struct DiplomacySimpleEffect : DiplomacyBaseEffect {
    static constexpr Simulation::Diplomacy::Id message_sent_turn = 0x069a7776;
    DiplomacySimpleEffect();
    bool DiplomacyBaseEffect_Initialize(const GameEffects::SimpleModifierDefinition&,
                                        const Simulation::Diplomacy::DiplomacyArguments&) override;
    virtual bool DiplomacySimpleEffect_Initialize(const Simulation::Diplomacy::DiplomacyArguments&);
    void AttachModifier(Simulation::Diplomacy::Int id) override;
    void DetachModifier(Simulation::Diplomacy::Int id) override;
    virtual bool CanSendStatement(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) const;
    [[nodiscard]] Simulation::Diplomacy::Int GetMessageThrottleTurns() const;
    using DiplomacyBaseEffect::Apply;
    using DiplomacyBaseEffect::Remove;
    bool Apply(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    bool Remove(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    [[nodiscard]] const std::string& Description() const override { return description; }
    [[nodiscard]] Simulation::Modifiers::Effect Bind();

    std::string diplomacy_key{}, statement_key{}, description{};
    Simulation::Diplomacy::Int throttle = 20, threshold = 0;
    Simulation::Diplomacy::Id reason = 0;
    bool hidden_agenda = false;

public:
    // XP2 declaration 0x235f870
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2434150
    const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
};

// Linux XP2 RVA 0x2434070
struct DiplomacyBrokenPromise final : DiplomacySimpleEffect {
    DiplomacyBrokenPromise();
    bool DiplomacySimpleEffect_Initialize(const Simulation::Diplomacy::DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    bool Remove(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Simulation::Diplomacy::Int amount = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2366990
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2434090
    const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
};

// Linux XP2 RVA 0x2434160
struct DiplomacyKeptPromise final : DiplomacySimpleEffect {
    DiplomacyKeptPromise();
    bool DiplomacySimpleEffect_Initialize(const Simulation::Diplomacy::DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    bool Remove(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Simulation::Diplomacy::Int amount = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23674e0
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2434180
    const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
};

// Linux XP2 RVA 0x2434190
struct DiplomacyNoPromise final : DiplomacySimpleEffect {
    DiplomacyNoPromise();
    bool DiplomacySimpleEffect_Initialize(const Simulation::Diplomacy::DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    bool Remove(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Simulation::Diplomacy::Int amount = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23676c0
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x24341b0
    const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
};

// Linux XP2 RVA 0x2436af0
struct DiplomacyBrokenPledge final : DiplomacySimpleEffect {
    DiplomacyBrokenPledge();
    bool DiplomacySimpleEffect_Initialize(const Simulation::Diplomacy::DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    bool Remove(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Simulation::Diplomacy::Int amount = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ac900
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2436b10
    const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
};

// Linux XP2 RVA 0x2436b20
struct DiplomacyKeptPledge final : DiplomacySimpleEffect {
    DiplomacyKeptPledge();
    bool DiplomacySimpleEffect_Initialize(const Simulation::Diplomacy::DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    bool Remove(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Simulation::Diplomacy::Int amount = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23acae0
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2436b40
    const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
};

// Linux XP2 RVA 0x2436b50
struct DiplomacyNoPledge final : DiplomacySimpleEffect {
    DiplomacyNoPledge();
    bool DiplomacySimpleEffect_Initialize(const Simulation::Diplomacy::DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    bool Remove(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Simulation::Diplomacy::Int amount = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23accc0
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2436b70
    const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
};

// Linux XP2 RVA 0x2434020
struct DiplomacyArchaeology final : DiplomacySimpleEffect {
    DiplomacyArchaeology();
    bool DiplomacySimpleEffect_Initialize(const Simulation::Diplomacy::DiplomacyArguments&) override;
    [[nodiscard]] bool HasNewIncursions(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id since) const;
    bool CanSendStatement(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) const override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    bool Remove(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Simulation::Diplomacy::Int amount = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2365e40
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2434040
    const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
};

// Linux XP2 RVA 0x24340d0
struct DiplomacyEspionage final : DiplomacySimpleEffect {
    DiplomacyEspionage();
    bool DiplomacySimpleEffect_Initialize(const Simulation::Diplomacy::DiplomacyArguments&) override;
    [[nodiscard]] bool HasNewIncursions(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id since) const;
    bool CanSendStatement(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) const override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    bool Remove(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Simulation::Diplomacy::Int amount = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2366e60
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x24340f0
    const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
};

// Linux XP2 RVA 0x2434100
struct DiplomacyForceIncursion final : DiplomacySimpleEffect {
    DiplomacyForceIncursion();
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    bool Remove(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2367050
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2434120
    const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
};

// Linux XP2 RVA 0x2434130
struct DiplomacyGovernments final : DiplomacySimpleEffect {
    DiplomacyGovernments();
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    bool Remove(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2367300
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
};

// Linux XP2 RVA 0x24341c0
struct DiplomacyOneSidedTrades final : DiplomacySimpleEffect {
    DiplomacyOneSidedTrades();
    bool DiplomacySimpleEffect_Initialize(const Simulation::Diplomacy::DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    bool Remove(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Simulation::Diplomacy::Id trade_per_point = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23678d0
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x24341e0
    const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
};

// Linux XP2 RVA 0x24341f0
struct DiplomacySettledCities final : DiplomacySimpleEffect {
    DiplomacySettledCities();
    bool DiplomacySimpleEffect_Initialize(const Simulation::Diplomacy::DiplomacyArguments&) override;
    [[nodiscard]] bool HasNewIncursions(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id since) const;
    bool CanSendStatement(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) const override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    bool Remove(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    bool include_capital = false;
    Simulation::Diplomacy::Int penalty = 0, range = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2367c20
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2434210
    const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
};

// Linux XP2 RVA 0x2434240
struct DiplomacyThirdPartyEffects final : DiplomacySimpleEffect {
    DiplomacyThirdPartyEffects();
    bool DiplomacySimpleEffect_Initialize(const Simulation::Diplomacy::DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    bool Remove(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    enum class Type {
        none, war_friend, denounce_friend, friendship_friend, alliance_friend,
        war_enemy, denounce_enemy, friendship_enemy, alliance_enemy
    };
    [[nodiscard]] Type ConvertTPETNameToEnum(const char* name) const;
    [[nodiscard]] Simulation::Diplomacy::Int CalculateDeclaredSurpriseWarOnFriend(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second) const;
    [[nodiscard]] Simulation::Diplomacy::Int CalculateDenoucedFriend(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second) const;
    [[nodiscard]] Simulation::Diplomacy::Int CalculateDeclaredFriendshipWithFriend(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second) const;
    [[nodiscard]] Simulation::Diplomacy::Int CalculateAlliedWithFriend(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second) const;
    [[nodiscard]] Simulation::Diplomacy::Int CalculateDeclaredSurpriseWarOnEnemy(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second) const;
    [[nodiscard]] Simulation::Diplomacy::Int CalculateDenouncedEnemy(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second) const;
    [[nodiscard]] Simulation::Diplomacy::Int CalculateDeclaredFriendshipWithEnemy(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second) const;
    [[nodiscard]] Simulation::Diplomacy::Int CalculateAlliedWithEnemy(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second) const;
    Type type = Type::none;
    Simulation::Diplomacy::Int max_magnitude = 0, amount = 0, turns = 0;

public:
    // XP2 declaration 0x2368240
    const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2369410
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
};

// Linux XP2 RVA 0x2436b80
struct DiplomacyRandomEffect final : DiplomacySimpleEffect {
    DiplomacyRandomEffect();
    bool DiplomacySimpleEffect_Initialize(const Simulation::Diplomacy::DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    bool Remove(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    static constexpr Simulation::Diplomacy::Id relationship_set = 0xe59a8aec;
    Simulation::Diplomacy::Int range = 0, difficulty_offset = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23acf50
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2436ba0
    const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
};

// Linux XP2 RVA 0x2436bb0
struct DiplomacyTradeRelations final : DiplomacySimpleEffect {
    DiplomacyTradeRelations();
    bool DiplomacySimpleEffect_Initialize(const Simulation::Diplomacy::DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    bool Remove(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    [[nodiscard]] bool HasTraderWaitingToRenew(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second) const;
    Simulation::Diplomacy::Int bonus = 0, penalty = 0;
    bool per_route = false, only_inbound = false;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2436bd0
    const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
};

// Linux XP2 RVA 0x2438a50
struct DiplomacyNewWarmonger final : DiplomacySimpleEffect {
    DiplomacyNewWarmonger();
    bool DiplomacySimpleEffect_Initialize(const Simulation::Diplomacy::DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    bool Remove(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Simulation::Diplomacy::Int lower_limit = 0, percent = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dc300
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2438a70
    const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
};

// Linux XP2 RVA 0x2438ab0
struct DiplomacyThirdPartyWarmonger final : DiplomacySimpleEffect {
    DiplomacyThirdPartyWarmonger();
    bool DiplomacySimpleEffect_Initialize(const Simulation::Diplomacy::DiplomacyArguments&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    bool Remove(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    [[nodiscard]] Simulation::Diplomacy::Int GetTotalGrievancesAgainst(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second) const;
    Simulation::Diplomacy::Int lower_limit = 0, percent = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dc6c0
    void PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const;
    // XP2 declaration 0x2438ad0
    const char * GetEffectNameTextKey(GameCore::PlayerTypes other) const;
};

} // namespace GameEffects::Effects
