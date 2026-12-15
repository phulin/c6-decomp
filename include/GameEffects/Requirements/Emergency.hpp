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
    const Influence::EnvoyOrders* envoys = nullptr;
};

}

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2436fb0
struct CombatAttackerIsEmergencyMember final : public ConstRequirement {
    CombatAttackerIsEmergencyMember();
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo& info);
    bool OnInitialize(const RequirementParameters&) override;
};

// Linux XP2 RVA 0x2436ff0
struct CombatDefenderIsEmergencyMember final : public ConstRequirement {
    CombatDefenderIsEmergencyMember();
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo& info);
    bool OnInitialize(const RequirementParameters&) override;
};

// Linux XP2 RVA 0x2438d20
struct CombatAttackerIsEmergencyMemberWithScore final : public ConstRequirement {
    CombatAttackerIsEmergencyMemberWithScore();
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo& info);
    bool OnInitialize(const RequirementParameters&) override;
};

// Linux XP2 RVA 0x2438d40
struct CombatDefenderIsEmergencyMemberWithScore final : public ConstRequirement {
    CombatDefenderIsEmergencyMemberWithScore();
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo& info);
    bool OnInitialize(const RequirementParameters&) override;
};

// Linux XP2 RVA 0x2438d60
struct PlayerGotFirstPlaceInEmergency final : public ConstRequirement {
    PlayerGotFirstPlaceInEmergency();
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo& info);
    bool OnInitialize(const RequirementParameters&) override;
};

// Linux XP2 RVA 0x2438d80
struct PlayerGotHighTierScoreInEmergency final : public ConstRequirement {
    PlayerGotHighTierScoreInEmergency();
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo& info);
    bool OnInitialize(const RequirementParameters&) override;
};

// Linux XP2 RVA 0x2438da0
struct PlayerGotLowTierScoreInEmergency final : public ConstRequirement {
    PlayerGotLowTierScoreInEmergency();
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo& info);
    bool OnInitialize(const RequirementParameters&) override;
};

// Linux XP2 RVA 0x2438dc0
struct PlayerIsEmergencyMemberWithScore final : public ConstRequirement {
    PlayerIsEmergencyMemberWithScore();
    static const char* GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo& info);
    bool OnInitialize(const RequirementParameters&) override;
};

} // namespace GameEffects::Requirements

namespace Simulation::Requirements {

class EmergencyRequirement : public GameEffects::Requirements::SimpleRequirement {
public:
    explicit EmergencyRequirement(EmergencyQueries queries);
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
    PlayerInJointEmergency(Simulation::Requirements::EmergencyQueries queries, bool hostile_only = false);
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
    explicit PlayerAtWarWithEmergencyPlayer(Simulation::Requirements::EmergencyQueries queries);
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
    explicit PlayerHasEnvoyWithEmergencyPlayer(Simulation::Requirements::EmergencyQueries queries);
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
    void OnPlayerTurnStart(Int player);
    void OnTurnSignal(Int player);

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
};

} // namespace GameEffects::Requirements
