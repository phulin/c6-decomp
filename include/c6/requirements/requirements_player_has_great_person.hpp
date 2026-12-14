#pragma once

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class PlayerHasGreatPerson : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x25c5a20
    PlayerHasGreatPerson() = default;
    // Linux XP2 RVA 0x23bd7a0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_GREAT_PERSON"; }
private:
    Unsubscribe m_OnGreatPersonCreated{};
    Unsubscribe m_OnGreatPersonActivated{};
    Unsubscribe m_OnUnitRetreated{};
    Unsubscribe m_OnUnitDestroyed{};
    std::int32_t m_eGreatPerson{};
};

} // namespace c6::requirements
