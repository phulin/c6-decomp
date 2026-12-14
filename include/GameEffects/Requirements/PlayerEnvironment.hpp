#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/ScenarioVictory.hpp"

namespace c6::requirements {

class PlayerEnvironment : public ScenarioRequirement {
public:
    // Linux XP2 RVA 0x251a5c0
    explicit PlayerEnvironment(ScenarioBindings& data) : ScenarioRequirement(data) {}
    // Linux XP2 RVA 0x237db20
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_ENVIRONMENT"; }
    ~PlayerEnvironment() override;
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnTurnStarted(int player);
private:
    std::array<Unsubscribe, 1> handles_{};
    std::int32_t m_iPlotFeatureRemovedValue{};
    std::int32_t m_iNationalParkConstructedValue{};
    std::int32_t m_iForestPlacedValue{};
    std::int32_t m_iOveralExploitationScoreThreshold{};
    bool m_bBelowThreshold{};
};

} // namespace c6::requirements
