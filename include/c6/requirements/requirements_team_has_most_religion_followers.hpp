#pragma once

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class TeamHasMostReligionFollowers : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2553410
    TeamHasMostReligionFollowers() = default;
    // Linux XP2 RVA 0x2394660
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_TEAM_HAS_MOST_RELIGION_FOLLOWERS"; }
private:
    std::string m_promotionClass{};
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};
};

} // namespace c6::requirements
