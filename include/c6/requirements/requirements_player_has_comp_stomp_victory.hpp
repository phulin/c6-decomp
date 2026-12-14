#pragma once

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class PlayerHasCompStompVictory : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2521b80
    PlayerHasCompStompVictory() = default;
    // Linux XP2 RVA 0x2380450
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_COMP_STOMP_VICTORY"; }
private:
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};
    Unsubscribe m_OnCityConqueredEventHandle{};
};

} // namespace c6::requirements
