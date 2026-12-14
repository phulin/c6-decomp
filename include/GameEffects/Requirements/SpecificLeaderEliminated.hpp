#pragma once

#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace Simulation::Requirements {

struct Scenario;

}

namespace GameEffects::Requirements {

class SpecificLeaderEliminated : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x254fef0
    SpecificLeaderEliminated() = default;
    // Linux XP2 RVA 0x23917b0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_SPECIFIC_LEADER_ELIMINATED"; }
    explicit SpecificLeaderEliminated(Simulation::Requirements::Scenario& data) : data_(&data) {}
    static void GetTypeInfo(GameEffects::TypeInfo&);
    ~SpecificLeaderEliminated() override;
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
private:
    Simulation::Requirements::Scenario* data_ = nullptr;
    Simulation::Requirements::Unsubscribe m_OnPlayerTurnStartHandle{};
    std::int32_t m_eSpecificLeader{};
    void OnPlayerTurnStart(int);
};

} // namespace GameEffects::Requirements
