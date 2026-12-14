#pragma once

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class PlayerDominationVictory : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x25bed80
    PlayerDominationVictory() = default;
    // Linux XP2 RVA 0x23ba680
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_DOMINATION_VICTORY"; }
private:
    std::int32_t m_PlayerId{};
    Unsubscribe m_OnCityBuiltEventHandle{};
    Unsubscribe m_OnCityDestroyedEventHandle{};
    Unsubscribe m_OnCityRazedEventHandle{};
    Unsubscribe m_OnPlayerRemovedEventHandle{};
};

} // namespace c6::requirements
