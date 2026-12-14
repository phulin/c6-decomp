#pragma once

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class UnitDeathXTurnsAgo : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2557c50
    UnitDeathXTurnsAgo() = default;
    // Linux XP2 RVA 0x2396520
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_UNITDEATH_X_TURNS_AGO"; }
private:
    Unsubscribe m_OnTurnProgressed{};
    std::int32_t m_TurnDifference{};
    bool m_bScale{};
    std::int32_t m_eScalingType{};
};

} // namespace c6::requirements
