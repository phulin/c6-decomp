#pragma once

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class TeamHasMostTerritory : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2553c40
    TeamHasMostTerritory() = default;
    // Linux XP2 RVA 0x2394ba0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_TEAM_HAS_MOST_TERRITORY"; }
private:
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};
};

} // namespace c6::requirements
