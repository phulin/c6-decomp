#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Emergency/Manager.hpp"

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

// Linux XP2 RVA 0x2436fb0
struct CombatAttackerIsEmergencyMember final : EmergencyCondition {
    using EmergencyCondition::EmergencyCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25aee10
    static void Construct();
};

// Linux XP2 RVA 0x2436ff0
struct CombatDefenderIsEmergencyMember final : EmergencyCondition {
    using EmergencyCondition::EmergencyCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25afdd0
    static void Construct();
};

// Linux XP2 RVA 0x2438d20
struct CombatAttackerIsEmergencyMemberWithScore final : EmergencyCondition {
    using EmergencyCondition::EmergencyCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x262d4d0
    static void Construct();
};

// Linux XP2 RVA 0x2438d40
struct CombatDefenderIsEmergencyMemberWithScore final : EmergencyCondition {
    using EmergencyCondition::EmergencyCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x262dcb0
    static void Construct();
};

// Linux XP2 RVA 0x2438d60
struct PlayerGotFirstPlaceInEmergency final : EmergencyCondition {
    using EmergencyCondition::EmergencyCondition;
    bool OnInitialize(const Parameters&) override;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x262fcc0
    static void Construct();
};

// Linux XP2 RVA 0x2438d80
struct PlayerGotHighTierScoreInEmergency final : EmergencyCondition {
    using EmergencyCondition::EmergencyCondition;
    bool OnInitialize(const Parameters&) override;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26304a0
    static void Construct();
};

// Linux XP2 RVA 0x2438da0
struct PlayerGotLowTierScoreInEmergency final : EmergencyCondition {
    using EmergencyCondition::EmergencyCondition;
    bool OnInitialize(const Parameters&) override;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2630c80
    static void Construct();
};

// Linux XP2 RVA 0x2438dc0
struct PlayerIsEmergencyMemberWithScore final : EmergencyCondition {
    using EmergencyCondition::EmergencyCondition;
    bool OnInitialize(const Parameters&) override;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2632cc0
    static void Construct();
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

// Linux XP2 RVA 0x23f38a0
// Linux XP2 RVA 0x23f3920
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

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b78c0
// Linux XP2 RVA 0x23b7920
struct PlayerAtWarWithEmergencyPlayer final : EmergencyRequirement {
    // Linux XP2 RVA 0x25ba350
    explicit PlayerAtWarWithEmergencyPlayer(EmergencyQueries queries)
        : EmergencyRequirement(std::move(queries)) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(Int player);
    void OnTurnSignal(Int player);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23bcfc0
// Linux XP2 RVA 0x23bd020
struct PlayerHasEnvoyWithEmergencyPlayer final : EmergencyRequirement {
    // Linux XP2 RVA 0x25c41d0
    explicit PlayerHasEnvoyWithEmergencyPlayer(EmergencyQueries queries)
        : EmergencyRequirement(std::move(queries)) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(Int player);
    void OnTurnSignal(Int player);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace c6::requirements
