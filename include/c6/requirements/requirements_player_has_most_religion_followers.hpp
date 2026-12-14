#pragma once

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class PlayerHasMostReligionFollowers : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2527a30
    PlayerHasMostReligionFollowers() = default;
    // Linux XP2 RVA 0x23840f0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_MOST_RELIGION_FOLLOWERS"; }
private:
    std::string m_promotionClass{};
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};
};

} // namespace c6::requirements
