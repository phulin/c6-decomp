#pragma once

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class TeamHasAncientRivalsVictory : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2550f80
    TeamHasAncientRivalsVictory() = default;
    // Linux XP2 RVA 0x23922a0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_TEAM_HAS_ANCIENT_RIVALS_VICTORY"; }
private:
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};
};

} // namespace c6::requirements
