#pragma once

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class PlayerHasHighestScore : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x25250c0
    PlayerHasHighestScore() = default;
    // Linux XP2 RVA 0x2382b40
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_HIGHEST_SCORE"; }
private:
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};
};

} // namespace c6::requirements
