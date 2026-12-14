#pragma once

#include "GameEffects/Objects/PlotEvents.hpp"

namespace GameEffects::Requirements {

class UnitDeathXTurnsAgo : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2557c50
    UnitDeathXTurnsAgo() = default;
    explicit UnitDeathXTurnsAgo(Simulation::Modifiers::Events::PlotEvents&);
    ~UnitDeathXTurnsAgo() override;
    // Linux XP2 RVA 0x2396520
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_UNITDEATH_X_TURNS_AGO"; }
    static void GetTypeInfo(GameEffects::TypeInfo&);
    bool OnInitialize(const Simulation::Requirements::Parameters&) override;
    GameEffects::RequirementState Test() override;
private:
    Simulation::Modifiers::Events::PlotEvents* data_ = nullptr;
    Simulation::Requirements::Unsubscribe m_OnTurnProgressed{};
    std::int32_t m_TurnDifference{};
    bool m_bScale{};
    std::uint32_t m_eScalingType{};
};

} // namespace GameEffects::Requirements
