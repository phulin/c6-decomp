#pragma once

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class CityIsProducingProject : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2504180
    CityIsProducingProject() = default;
    // Linux XP2 RVA 0x23774d0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_CITY_IS_PRODUCING_PROJECT"; }
private:
    Unsubscribe m_OnTurnBeginsHandle{};
};

} // namespace c6::requirements
