#pragma once

#include "c6/emergency/emergency.hpp"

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

};

struct CombatDefenderIsEmergencyMember final : EmergencyCondition {
    using EmergencyCondition::EmergencyCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct CombatAttackerIsEmergencyMemberWithScore final : EmergencyCondition {
    using EmergencyCondition::EmergencyCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct CombatDefenderIsEmergencyMemberWithScore final : EmergencyCondition {
    using EmergencyCondition::EmergencyCondition;
    static std::string_view GetTypeName();
    bool OnInitialize(const Parameters&) override;

};

struct PlayerGotFirstPlaceInEmergency final : EmergencyCondition {
    using EmergencyCondition::EmergencyCondition;
    bool OnInitialize(const Parameters&) override;

};

struct PlayerGotHighTierScoreInEmergency final : EmergencyCondition {
    using EmergencyCondition::EmergencyCondition;
    bool OnInitialize(const Parameters&) override;

};

struct PlayerGotLowTierScoreInEmergency final : EmergencyCondition {
    using EmergencyCondition::EmergencyCondition;
    bool OnInitialize(const Parameters&) override;

};

struct PlayerIsEmergencyMemberWithScore final : EmergencyCondition {
    using EmergencyCondition::EmergencyCondition;
    bool OnInitialize(const Parameters&) override;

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

};

struct PlayerAtWarWithEmergencyPlayer final : EmergencyRequirement {
    // Linux XP2 RVA 0x25ba350
    explicit PlayerAtWarWithEmergencyPlayer(EmergencyQueries queries)
        : EmergencyRequirement(std::move(queries)) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(Int player);
    void OnTurnSignal(Int player);

};

struct PlayerHasEnvoyWithEmergencyPlayer final : EmergencyRequirement {
    // Linux XP2 RVA 0x25c41d0
    explicit PlayerHasEnvoyWithEmergencyPlayer(EmergencyQueries queries)
        : EmergencyRequirement(std::move(queries)) {}
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnPlayerTurnStart(Int player);
    void OnTurnSignal(Int player);

};

} // namespace c6::requirements
