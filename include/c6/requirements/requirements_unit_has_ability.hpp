#pragma once

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class UnitHasAbility : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2559c00
    UnitHasAbility() = default;
    // Linux XP2 RVA 0x2396ca0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_UNIT_HAS_ABILITY"; }
private:
    Unsubscribe m_OnUnitAbilityEarnedHandle{};
    Unsubscribe m_OnUnitAbilityRevokedHandle{};
    std::int32_t m_AbilityType{};
};

} // namespace c6::requirements
