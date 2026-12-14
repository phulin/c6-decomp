#pragma once

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class CityHasCounterspy : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x25007f0
    CityHasCounterspy() = default;
    // Linux XP2 RVA 0x2375810
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_CITY_HAS_COUNTERSPY"; }
private:
    Unsubscribe m_OnUnitDestroyedHandle{};
    Unsubscribe m_OnUnitMovedHandle{};
};

} // namespace c6::requirements
