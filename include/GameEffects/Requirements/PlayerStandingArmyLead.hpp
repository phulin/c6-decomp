#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/ScenarioVictory.hpp"

namespace c6::requirements {

class PlayerStandingArmyLead : public ScenarioRequirement {
public:
    // Linux XP2 RVA 0x2536fb0
    explicit PlayerStandingArmyLead(ScenarioBindings& data) : ScenarioRequirement(data) {}
    // Linux XP2 RVA 0x2388e00
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_STANDING_ARMY_LEAD"; }
    ~PlayerStandingArmyLead() override;
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnUnitChanged();
private:
    std::array<Unsubscribe, 3> handles_{};
    std::int32_t m_MinimumDelta{};
    float m_StrengthRatio{};
};

} // namespace c6::requirements
