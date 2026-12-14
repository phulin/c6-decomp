#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Emergency/Manager.hpp"

namespace Simulation::Influence { struct EnvoyOrders; }

namespace Simulation::Requirements {

struct EmergencyQueries {
    using Int = std::int32_t;
    GameCore::Emergency::Manager& manager;
    Emergency::Events& events;
    std::function<std::optional<Congress::EmergencyStore::Key>(const Object&)> key;
    std::function<std::optional<Int>(const Object&)> player;
    std::function<const Combat::ProposedCombat*(const Object&)> proposal{};
    const Influence::EnvoyOrders* envoys = nullptr;
};

class EmergencyCondition : public GameEffects::Requirements::ConstRequirement {
public:
    explicit EmergencyCondition(EmergencyQueries queries) : queries_(std::move(queries)) {}
protected:
    bool CombatMember(const Parameters&, bool attacker, bool score);
    bool Ranking(const Parameters&, bool (GameCore::Emergency::Instance::*)(std::int32_t) const);
    EmergencyQueries queries_;
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2436fb0
struct CombatAttackerIsEmergencyMember final : Simulation::Requirements::EmergencyCondition {
    using Simulation::Requirements::EmergencyCondition::EmergencyCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25aee10
    static void Construct();
};

// Linux XP2 RVA 0x2436ff0
struct CombatDefenderIsEmergencyMember final : Simulation::Requirements::EmergencyCondition {
    using Simulation::Requirements::EmergencyCondition::EmergencyCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25afdd0
    static void Construct();
};

// Linux XP2 RVA 0x2438d20
struct CombatAttackerIsEmergencyMemberWithScore final : Simulation::Requirements::EmergencyCondition {
    using Simulation::Requirements::EmergencyCondition::EmergencyCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x262d4d0
    static void Construct();
};

// Linux XP2 RVA 0x2438d40
struct CombatDefenderIsEmergencyMemberWithScore final : Simulation::Requirements::EmergencyCondition {
    using Simulation::Requirements::EmergencyCondition::EmergencyCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x262dcb0
    static void Construct();
};

// Linux XP2 RVA 0x2438d60
struct PlayerGotFirstPlaceInEmergency final : Simulation::Requirements::EmergencyCondition {
    using Simulation::Requirements::EmergencyCondition::EmergencyCondition;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x262fcc0
    static void Construct();
};

// Linux XP2 RVA 0x2438d80
struct PlayerGotHighTierScoreInEmergency final : Simulation::Requirements::EmergencyCondition {
    using Simulation::Requirements::EmergencyCondition::EmergencyCondition;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x26304a0
    static void Construct();
};

// Linux XP2 RVA 0x2438da0
struct PlayerGotLowTierScoreInEmergency final : Simulation::Requirements::EmergencyCondition {
    using Simulation::Requirements::EmergencyCondition::EmergencyCondition;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2630c80
    static void Construct();
};

// Linux XP2 RVA 0x2438dc0
struct PlayerIsEmergencyMemberWithScore final : Simulation::Requirements::EmergencyCondition {
    using Simulation::Requirements::EmergencyCondition::EmergencyCondition;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2632cc0
    static void Construct();
};

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

class EmergencyRequirement : public GameEffects::Requirements::SimpleRequirement {
public:
    explicit EmergencyRequirement(EmergencyQueries queries) : queries_(std::move(queries)) {}
    ~EmergencyRequirement() override;
protected:
    using Int = std::int32_t;
    EmergencyQueries queries_;
    Unsubscribe first_{}, second_{};
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23f38a0
// Linux XP2 RVA 0x23f3920
class PlayerInJointEmergency final : public Simulation::Requirements::EmergencyRequirement {
public:
    // Linux XP2 RVA 0x26324a0
    PlayerInJointEmergency(Simulation::Requirements::EmergencyQueries queries, bool hostile_only = false)
        : Simulation::Requirements::EmergencyRequirement(std::move(queries)), hostile_only_(hostile_only) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnEmergencyStartOrEnd(Int target, Int type, Int start);
    void OnEmergencySignal(Int target, Int type, Int start);
private:
    bool hostile_only_;
    const GameCore::Emergency::Instance* current_ = nullptr;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23b78c0
// Linux XP2 RVA 0x23b7920
struct PlayerAtWarWithEmergencyPlayer final : Simulation::Requirements::EmergencyRequirement {
    // Linux XP2 RVA 0x25ba350
    explicit PlayerAtWarWithEmergencyPlayer(Simulation::Requirements::EmergencyQueries queries)
        : Simulation::Requirements::EmergencyRequirement(std::move(queries)) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerTurnStart(Int player);
    void OnTurnSignal(Int player);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

// Linux XP2 RVA 0x23bcfc0
// Linux XP2 RVA 0x23bd020
struct PlayerHasEnvoyWithEmergencyPlayer final : Simulation::Requirements::EmergencyRequirement {
    // Linux XP2 RVA 0x25c41d0
    explicit PlayerHasEnvoyWithEmergencyPlayer(Simulation::Requirements::EmergencyQueries queries)
        : Simulation::Requirements::EmergencyRequirement(std::move(queries)) {}
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerTurnStart(Int player);
    void OnTurnSignal(Int player);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
