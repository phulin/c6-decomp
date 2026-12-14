#pragma once

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class PlayerEnvironment : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x251a5c0
    PlayerEnvironment() = default;
    // Linux XP2 RVA 0x237db20
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_ENVIRONMENT"; }
private:
    std::int32_t m_iPlotFeatureRemovedValue{};
    std::int32_t m_iNationalParkConstructedValue{};
    std::int32_t m_iForestPlacedValue{};
    std::int32_t m_iOveralExploitationScoreThreshold{};
    bool m_bBelowThreshold{};
    Unsubscribe m_OnTurnStartedHandle{};
};

} // namespace c6::requirements
