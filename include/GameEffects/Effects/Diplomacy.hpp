#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Diplomacy/Manager.hpp"
#include "GameEffects/Modifiers/DynamicModifier.hpp"
#include "GameEffects/Effects/PlayerEffect.hpp"
#include "GameEffects/EffectParameters.hpp"

#include <string_view>

namespace GameCore::Player { struct Culture; struct Diplomacy; }
namespace Simulation::Policies { struct PlayerPolicies; struct Rules; }
namespace Simulation::Diplomacy { struct WarPlayer; }

namespace Simulation::Diplomacy {

struct DiplomacyGovernment {
    const Policies::PlayerPolicies& policies;
    const GameCore::Player::Culture& culture;
};

// Borrowed game state for the globals read by the XP2 effects.
struct DiplomacyEffectContext {
    GameCore::Game::DiplomaticRelations& relations;
    Int turn = 0;
    bool unserializing = false, generating = false;
    Int start_turn = 0;
    // External diplomatic thresholds (Q8) and whole regional military strength.
    std::function<Int(Int owner)> first_threshold_q8{}, second_threshold_q8{};
    std::function<Int(Int owner, Int other)> regional_strength{};
    const Policies::Rules* government_rules = nullptr;
    std::map<Int, DiplomacyGovernment> governments{};
};

}

namespace GameEffects::Effects {

struct DiplomacyBaseEffect : IModifierEffect {
    DiplomacyBaseEffect();
    // Linux XP2 RVA 0x2434050 0x2434060
    virtual ~DiplomacyBaseEffect() = default;
    bool Initialize(const EffectParameters&) override;
    void BeforeUpdate(int id) override;
    void AfterUpdate(int id) override;
    bool Apply(const ModifierObjectReference&, int id) override;
    virtual bool Apply(const PlayerReference&, int id);
    bool Remove(const ModifierObjectReference&, int id) override;
    virtual bool Remove(const PlayerReference&, int id);
    // XP2 declaration 0x2366580
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    bool GetMetaDataValue(const std::string&, ModifierObjectReference, int, GameCore::FixedPoint&) const override;
    bool GetMetaDataValue(const std::string&, ModifierObjectReference, int, std::string&) const override;

    [[nodiscard]] Instance& GetGameEffects();
    [[nodiscard]] const PlayerReference GetOwner() const;
    [[nodiscard]] int GetCurrentValue(GameCore::PlayerTypes other) const;
    void SetInitialValue(int);
    void SetMaxValue(int);
    [[nodiscard]] int GetMaxValue() const;
    void SetIncrementValue(int);
    void SetIncrementTurns(int);
    void SetModifierValue(int);
    void AccumulateExtraValue(int amount, GameCore::PlayerTypes other);
    virtual bool DiplomacyBaseEffect_Initialize(const EffectParameters&);
    virtual const char* GetEffectNameTextKey(GameCore::PlayerTypes) const = 0;

    Simulation::Diplomacy::DiplomacyEffectContext& Context() const;
    int score_visibility = 0, reason_visibility = 1, reduction_value = 0, reduction_turns = 0;
    Instance* game_effects = nullptr;
    unsigned modifier = 0;
    PlayerReference owner = nullptr;
    int initial_value = 0, max_value = 0, increment_value = 0, increment_turns = 0;
    bool override_set = false;
    int override_value = 0;
    bool accumulates = false, update_while_dead = true;
};

// Linux XP2 RVA 0x2433e90 0x2434220
struct DiplomacySimpleEffect : DiplomacyBaseEffect {
    static constexpr Simulation::Diplomacy::Id message_sent_turn = 0x069a7776;
    DiplomacySimpleEffect();
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);
    void AttachModifier(int id) override;
    void DetachModifier(int id) override;
    using DiplomacyBaseEffect::Apply;
    using DiplomacyBaseEffect::Remove;
    bool Apply(const PlayerReference&, int id) override;
    bool Remove(const PlayerReference&, int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    // XP2 declaration 0x235f870
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    virtual bool DiplomacySimpleEffect_Initialize(const EffectParameters&);
    const char* GetEffectNameTextKey(GameCore::PlayerTypes other) const override;
    virtual bool CanSendStatement(GameCore::PlayerTypes other, int id);
    [[nodiscard]] int GetMessageThrottleTurns() const;
    bool DiplomacyBaseEffect_Initialize(const EffectParameters&) override;

    bool has_message = false;
    std::string diplomacy_key{};
    int throttle = 20, threshold = 0;
    unsigned reason = 0;
    bool has_statement = false, hidden_agenda = false;
    std::string statement_key{}, description{};
};

// Linux XP2 RVA 0x2434070
struct DiplomacyBrokenPromise final : DiplomacySimpleEffect {
    DiplomacyBrokenPromise();
    bool DiplomacySimpleEffect_Initialize(const EffectParameters&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(const PlayerReference&, int id) override;
    bool Remove(const PlayerReference&, int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Simulation::Diplomacy::Int amount = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2366990
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    const char* GetEffectNameTextKey(GameCore::PlayerTypes other) const override;
};

// Linux XP2 RVA 0x2434160
struct DiplomacyKeptPromise final : DiplomacySimpleEffect {
    DiplomacyKeptPromise();
    bool DiplomacySimpleEffect_Initialize(const EffectParameters&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(const PlayerReference&, int id) override;
    bool Remove(const PlayerReference&, int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Simulation::Diplomacy::Int amount = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23674e0
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    const char* GetEffectNameTextKey(GameCore::PlayerTypes other) const override;
};

// Linux XP2 RVA 0x2434190
struct DiplomacyNoPromise final : DiplomacySimpleEffect {
    DiplomacyNoPromise();
    bool DiplomacySimpleEffect_Initialize(const EffectParameters&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(const PlayerReference&, int id) override;
    bool Remove(const PlayerReference&, int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Simulation::Diplomacy::Int amount = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23676c0
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    const char* GetEffectNameTextKey(GameCore::PlayerTypes other) const override;
};

// Linux XP2 RVA 0x2436af0
struct DiplomacyBrokenPledge final : DiplomacySimpleEffect {
    DiplomacyBrokenPledge();
    bool DiplomacySimpleEffect_Initialize(const EffectParameters&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(const PlayerReference&, int id) override;
    bool Remove(const PlayerReference&, int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Simulation::Diplomacy::Int amount = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ac900
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    const char* GetEffectNameTextKey(GameCore::PlayerTypes other) const override;
};

// Linux XP2 RVA 0x2436b20
struct DiplomacyKeptPledge final : DiplomacySimpleEffect {
    DiplomacyKeptPledge();
    bool DiplomacySimpleEffect_Initialize(const EffectParameters&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(const PlayerReference&, int id) override;
    bool Remove(const PlayerReference&, int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Simulation::Diplomacy::Int amount = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23acae0
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    const char* GetEffectNameTextKey(GameCore::PlayerTypes other) const override;
};

// Linux XP2 RVA 0x2436b50
struct DiplomacyNoPledge final : DiplomacySimpleEffect {
    DiplomacyNoPledge();
    bool DiplomacySimpleEffect_Initialize(const EffectParameters&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(const PlayerReference&, int id) override;
    bool Remove(const PlayerReference&, int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Simulation::Diplomacy::Int amount = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23accc0
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    const char* GetEffectNameTextKey(GameCore::PlayerTypes other) const override;
};

// Linux XP2 RVA 0x2434020
struct DiplomacyArchaeology final : DiplomacySimpleEffect {
    DiplomacyArchaeology();
    bool DiplomacySimpleEffect_Initialize(const EffectParameters&) override;
    [[nodiscard]] bool HasNewIncursions(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id since) const;
    bool CanSendStatement(GameCore::PlayerTypes other, int id) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(const PlayerReference&, int id) override;
    bool Remove(const PlayerReference&, int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Simulation::Diplomacy::Int amount = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2365e40
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    const char* GetEffectNameTextKey(GameCore::PlayerTypes other) const override;
};

// Linux XP2 RVA 0x24340d0
struct DiplomacyEspionage final : DiplomacySimpleEffect {
    DiplomacyEspionage();
    bool DiplomacySimpleEffect_Initialize(const EffectParameters&) override;
    [[nodiscard]] bool HasNewIncursions(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id since) const;
    bool CanSendStatement(GameCore::PlayerTypes other, int id) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(const PlayerReference&, int id) override;
    bool Remove(const PlayerReference&, int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Simulation::Diplomacy::Int amount = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2366e60
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    const char* GetEffectNameTextKey(GameCore::PlayerTypes other) const override;
};

// Linux XP2 RVA 0x2434100
struct DiplomacyForceIncursion final : DiplomacySimpleEffect {
    DiplomacyForceIncursion();
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(const PlayerReference&, int id) override;
    bool Remove(const PlayerReference&, int id) override;
    [[nodiscard]] bool SupportsRemove() const override;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2367050
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    const char* GetEffectNameTextKey(GameCore::PlayerTypes other) const override;
};

// Linux XP2 RVA 0x2434130
struct DiplomacyGovernments final : DiplomacySimpleEffect {
    DiplomacyGovernments();
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(const PlayerReference&, int id) override;
    bool Remove(const PlayerReference&, int id) override;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2367300
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
};

// Linux XP2 RVA 0x24341c0
struct DiplomacyOneSidedTrades final : DiplomacySimpleEffect {
    DiplomacyOneSidedTrades();
    bool DiplomacySimpleEffect_Initialize(const EffectParameters&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(const PlayerReference&, int id) override;
    bool Remove(const PlayerReference&, int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Simulation::Diplomacy::Id trade_per_point = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23678d0
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    const char* GetEffectNameTextKey(GameCore::PlayerTypes other) const override;
};

// Linux XP2 RVA 0x24341f0
struct DiplomacySettledCities final : DiplomacySimpleEffect {
    DiplomacySettledCities();
    bool DiplomacySimpleEffect_Initialize(const EffectParameters&) override;
    [[nodiscard]] bool HasNewIncursions(Simulation::Diplomacy::Int other, Simulation::Diplomacy::Id since) const;
    bool CanSendStatement(GameCore::PlayerTypes other, int id) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(const PlayerReference&, int id) override;
    bool Remove(const PlayerReference&, int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    bool include_capital = false;
    Simulation::Diplomacy::Int penalty = 0, range = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2367c20
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    const char* GetEffectNameTextKey(GameCore::PlayerTypes other) const override;
};

// Linux XP2 RVA 0x2434240
struct DiplomacyThirdPartyEffects final : DiplomacySimpleEffect {
    DiplomacyThirdPartyEffects();
    bool DiplomacySimpleEffect_Initialize(const EffectParameters&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(const PlayerReference&, int id) override;
    bool Remove(const PlayerReference&, int id) override;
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
    const char* GetEffectNameTextKey(GameCore::PlayerTypes other) const override;
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2369410
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
};

// Linux XP2 RVA 0x2436b80
struct DiplomacyRandomEffect final : DiplomacySimpleEffect {
    DiplomacyRandomEffect();
    bool DiplomacySimpleEffect_Initialize(const EffectParameters&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(const PlayerReference&, int id) override;
    bool Remove(const PlayerReference&, int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    static constexpr Simulation::Diplomacy::Id relationship_set = 0xe59a8aec;
    Simulation::Diplomacy::Int range = 0, difficulty_offset = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23acf50
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    const char* GetEffectNameTextKey(GameCore::PlayerTypes other) const override;
};

// Linux XP2 RVA 0x2436bb0
struct DiplomacyTradeRelations final : DiplomacySimpleEffect {
    DiplomacyTradeRelations();
    bool DiplomacySimpleEffect_Initialize(const EffectParameters&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(const PlayerReference&, int id) override;
    bool Remove(const PlayerReference&, int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    [[nodiscard]] bool HasTraderWaitingToRenew(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second) const;
    Simulation::Diplomacy::Int bonus = 0, penalty = 0;
    bool per_route = false, only_inbound = false;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    const char* GetEffectNameTextKey(GameCore::PlayerTypes other) const override;
};

// Linux XP2 RVA 0x2438a50
struct DiplomacyNewWarmonger final : DiplomacySimpleEffect {
    DiplomacyNewWarmonger();
    bool DiplomacySimpleEffect_Initialize(const EffectParameters&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(const PlayerReference&, int id) override;
    bool Remove(const PlayerReference&, int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    Simulation::Diplomacy::Int lower_limit = 0, percent = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dc300
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    const char* GetEffectNameTextKey(GameCore::PlayerTypes other) const override;
};

// Linux XP2 RVA 0x2438ab0
struct DiplomacyThirdPartyWarmonger final : DiplomacySimpleEffect {
    DiplomacyThirdPartyWarmonger();
    bool DiplomacySimpleEffect_Initialize(const EffectParameters&) override;
    using DiplomacySimpleEffect::Apply;
    using DiplomacySimpleEffect::Remove;
    bool Apply(const PlayerReference&, int id) override;
    bool Remove(const PlayerReference&, int id) override;
    [[nodiscard]] bool SupportsRemove() const override;
    [[nodiscard]] Simulation::Diplomacy::Int GetTotalGrievancesAgainst(Simulation::Diplomacy::Int first, Simulation::Diplomacy::Int second) const;
    Simulation::Diplomacy::Int lower_limit = 0, percent = 0;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23dc6c0
    void PushTextArguments(LocalizedString&, int, ModifierObjectReference) const override;
    const char* GetEffectNameTextKey(GameCore::PlayerTypes other) const override;
};

// Linux XP2 RVA 0x2430e70 0x2469550
struct AddDiploVisibility : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    int m_iAmount;
    GameCore::DiplomaticVisibilitySources m_eSource;
    GameCore::DiplomaticSourceTypes m_eSourceType;
};

// Linux XP2 RVA 0x2435770 0x2572160
struct AddDiploCombatModifier : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::DiplomaticYieldSources m_eSource;
    int m_iTurnsActive;
    int m_iCombatBonus;
    bool m_bReligiousOnly;
};

// Linux XP2 RVA 0x2435790 0x25726c0
struct AddDiploMovementModifier : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::DiplomaticYieldSources m_eSource;
    int m_iTurnsActive;
    int m_iExtraMoves;
};

// Linux XP2 RVA 0x24357b0 0x2572c10
struct AddDiploYieldModifier : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::DiplomaticYieldSources m_eSource;
    GameCore::YieldTypes m_eYield;
    int m_iTurnsActive;
    int m_iYieldModifier;
    bool m_bStackWithOtherDiploYieldModifiers;
};

// Linux XP2 RVA 0x2435750 0x2571c00
struct AddDiploActionOverride : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;
    bool SupportsRemove() const override;

private:
    GameCore::AI::DiplomaticActions m_eAction;
    GameCore::CivicTypes m_eCivic;
    GameCore::TechTypes m_eTech;
};

// Linux XP2 RVA 0x24374b0 0x25e69b0
struct AdjustBannedDiplomaticActions : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::AI::DiplomaticActions m_DiploAction;
    bool m_Banned;
};

// Linux XP2 RVA 0x24374d0 0x25e6f10
struct AdjustBannedDiplomaticActionsSpecificCivilization : PlayerEffect {
    static const char* GetTypeName();
    static void GetTypeInfo(TypeInfo&);

    using PlayerEffect::Apply;
    using PlayerEffect::Remove;
    bool Initialize(const EffectParameters&) override;
    bool Apply(PlayerReference) override;
    bool Remove(PlayerReference) override;

private:
    GameCore::AI::DiplomaticActions m_DiploAction;
    GameCore::CivilizationTypes m_CivilizationType;
};

} // namespace GameEffects::Effects
