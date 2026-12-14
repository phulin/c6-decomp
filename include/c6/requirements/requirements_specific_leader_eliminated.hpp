#pragma once

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class SpecificLeaderEliminated : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x254fef0
    SpecificLeaderEliminated() = default;
    // Linux XP2 RVA 0x23917b0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_SPECIFIC_LEADER_ELIMINATED"; }
private:
    Unsubscribe m_OnPlayerTurnStartHandle{};
    std::int32_t m_eSpecificLeader{};
};

} // namespace c6::requirements
