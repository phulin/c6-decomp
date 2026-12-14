#pragma once

#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace c6::requirements {

struct Scenario;

class SpecificLeaderEliminated : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x254fef0
    SpecificLeaderEliminated() = default;
    // Linux XP2 RVA 0x23917b0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_SPECIFIC_LEADER_ELIMINATED"; }
    explicit SpecificLeaderEliminated(Scenario& data) : data_(&data) {}
    static void GetTypeInfo(GameEffects::TypeInfo&);
    ~SpecificLeaderEliminated() override;
    bool OnInitialize(const c6::requirements::Parameters&) override;
    c6::requirements::State Test() override;
private:
    c6::requirements::Scenario* data_ = nullptr;
    Unsubscribe m_OnPlayerTurnStartHandle{};
    std::int32_t m_eSpecificLeader{};
    void OnPlayerTurnStart(int);
};

} // namespace c6::requirements
