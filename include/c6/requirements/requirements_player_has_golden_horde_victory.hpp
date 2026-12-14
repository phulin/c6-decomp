#pragma once

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class PlayerHasGoldenHordeVictory : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x25248b0
    PlayerHasGoldenHordeVictory() = default;
    // Linux XP2 RVA 0x2381f80
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_GOLDEN_HORDE_VICTORY"; }
private:
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};
};

} // namespace c6::requirements
