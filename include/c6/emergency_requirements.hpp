#pragma once

#include "c6/emergency.hpp"

namespace c6::influence { struct EnvoyOrders; }

namespace c6::requirements {

struct EmergencyQueries {
    using Int = std::int32_t;
    emergency::Manager& manager;
    emergency::Events& events;
    std::function<std::optional<congress::EmergencyStore::Key>(const Object&)> key;
    std::function<std::optional<Int>(const Object&)> player;
    std::function<const combat::ProposedCombat*(const Object&)> proposal{};
    const influence::EnvoyOrders* envoys = nullptr;
};

class EmergencyCondition : public ConstRequirement {
public:
    explicit EmergencyCondition(EmergencyQueries queries) : queries_(std::move(queries)) {}
protected:
    bool CombatMember(const Parameters&, bool attacker, bool score);
    bool Ranking(const Parameters&, bool (congress::Emergency::*)(std::int32_t) const);
    EmergencyQueries queries_;
};

struct CombatAttackerIsEmergencyMember final : EmergencyCondition {
    using EmergencyCondition::EmergencyCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatAttackerIsEmergencyMember
public:
    // XP2 declaration 0x2436fb0
    virtual ~CombatAttackerIsEmergencyMember();  // virtual slot 0
    // XP2 declaration 0x25aee10
    CombatAttackerIsEmergencyMember();
    // XP2 declaration 0x23b4580
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct CombatDefenderIsEmergencyMember final : EmergencyCondition {
    using EmergencyCondition::EmergencyCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatDefenderIsEmergencyMember
public:
    // XP2 declaration 0x2436ff0
    virtual ~CombatDefenderIsEmergencyMember();  // virtual slot 0
    // XP2 declaration 0x25afdd0
    CombatDefenderIsEmergencyMember();
    // XP2 declaration 0x23b4740
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct CombatAttackerIsEmergencyMemberWithScore final : EmergencyCondition {
    using EmergencyCondition::EmergencyCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatAttackerIsEmergencyMemberWithScore
public:
    // XP2 declaration 0x2438d20
    virtual ~CombatAttackerIsEmergencyMemberWithScore();  // virtual slot 0
    // XP2 declaration 0x262d4d0
    CombatAttackerIsEmergencyMemberWithScore();
    // XP2 declaration 0x23f2330
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct CombatDefenderIsEmergencyMemberWithScore final : EmergencyCondition {
    using EmergencyCondition::EmergencyCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::CombatDefenderIsEmergencyMemberWithScore
public:
    // XP2 declaration 0x2438d40
    virtual ~CombatDefenderIsEmergencyMemberWithScore();  // virtual slot 0
    // XP2 declaration 0x262dcb0
    CombatDefenderIsEmergencyMemberWithScore();
    // XP2 declaration 0x23f2430
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlayerGotFirstPlaceInEmergency final : EmergencyCondition {
    using EmergencyCondition::EmergencyCondition;
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerGotFirstPlaceInEmergency
public:
    // XP2 declaration 0x2438d60
    virtual ~PlayerGotFirstPlaceInEmergency();  // virtual slot 0
    // XP2 declaration 0x262fcc0
    PlayerGotFirstPlaceInEmergency();
    // XP2 declaration 0x23f2e50
    static const char * GetTypeName();
    // XP2 declaration 0x23f2e60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlayerGotHighTierScoreInEmergency final : EmergencyCondition {
    using EmergencyCondition::EmergencyCondition;
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerGotHighTierScoreInEmergency
public:
    // XP2 declaration 0x2438d80
    virtual ~PlayerGotHighTierScoreInEmergency();  // virtual slot 0
    // XP2 declaration 0x26304a0
    PlayerGotHighTierScoreInEmergency();
    // XP2 declaration 0x23f2f10
    static const char * GetTypeName();
    // XP2 declaration 0x23f2f20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlayerGotLowTierScoreInEmergency final : EmergencyCondition {
    using EmergencyCondition::EmergencyCondition;
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerGotLowTierScoreInEmergency
public:
    // XP2 declaration 0x2438da0
    virtual ~PlayerGotLowTierScoreInEmergency();  // virtual slot 0
    // XP2 declaration 0x2630c80
    PlayerGotLowTierScoreInEmergency();
    // XP2 declaration 0x23f2fd0
    static const char * GetTypeName();
    // XP2 declaration 0x23f2fe0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlayerIsEmergencyMemberWithScore final : EmergencyCondition {
    using EmergencyCondition::EmergencyCondition;
    bool OnInitialize(const Parameters&) override;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerIsEmergencyMemberWithScore
public:
    // XP2 declaration 0x2438dc0
    virtual ~PlayerIsEmergencyMemberWithScore();  // virtual slot 0
    // XP2 declaration 0x2632cc0
    PlayerIsEmergencyMemberWithScore();
    // XP2 declaration 0x23f3b40
    static const char * GetTypeName();
    // XP2 declaration 0x23f3b50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

class EmergencyRequirement : public SimpleRequirement {
public:
    explicit EmergencyRequirement(EmergencyQueries queries) : queries_(std::move(queries)) {}
    ~EmergencyRequirement() override;
protected:
    using Int = std::int32_t;
    EmergencyQueries queries_;
    Unsubscribe first_{}, second_{};
};

class PlayerInJointEmergency final : public EmergencyRequirement {
public:
    // Linux XP2 RVA 0x26324a0
    PlayerInJointEmergency(EmergencyQueries queries, bool hostile_only = false)
        : EmergencyRequirement(std::move(queries)), hostile_only_(hostile_only) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnEmergencyStartOrEnd(Int target, Int type, Int start);
    void OnEmergencySignal(Int target, Int type, Int start);
private:
    bool hostile_only_;
    const congress::Emergency* current_ = nullptr;

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerInJointEmergency
public:
    // XP2 declaration 0x23f38a0
    // XP2 declaration 0x23f3920
    virtual ~PlayerInJointEmergency();  // virtual slot 0
    // XP2 declaration 0x23f3710
    static const char * GetTypeName();
    // XP2 declaration 0x23f3720
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlayerAtWarWithEmergencyPlayer final : EmergencyRequirement {
    // Linux XP2 RVA 0x25ba350
    explicit PlayerAtWarWithEmergencyPlayer(EmergencyQueries queries)
        : EmergencyRequirement(std::move(queries)) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(Int player);
    void OnTurnSignal(Int player);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerAtWarWithEmergencyPlayer
public:
    // XP2 declaration 0x23b78c0
    // XP2 declaration 0x23b7920
    virtual ~PlayerAtWarWithEmergencyPlayer();  // virtual slot 0
    // XP2 declaration 0x23b7940
    static const char * GetTypeName();
    // XP2 declaration 0x23b7950
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct PlayerHasEnvoyWithEmergencyPlayer final : EmergencyRequirement {
    // Linux XP2 RVA 0x25c41d0
    explicit PlayerHasEnvoyWithEmergencyPlayer(EmergencyQueries queries)
        : EmergencyRequirement(std::move(queries)) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(Int player);
    void OnTurnSignal(Int player);

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasEnvoyWithEmergencyPlayer
public:
    // XP2 declaration 0x23bcfc0
    // XP2 declaration 0x23bd020
    virtual ~PlayerHasEnvoyWithEmergencyPlayer();  // virtual slot 0
    // XP2 declaration 0x23bd040
    static const char * GetTypeName();
    // XP2 declaration 0x23bd050
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

} // namespace c6::requirements
