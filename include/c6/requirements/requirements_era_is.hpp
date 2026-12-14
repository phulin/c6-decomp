#pragma once

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class EraIs : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x250cb80
    EraIs() = default;
    // Linux XP2 RVA 0x23796f0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_ERA_IS"; }
private:
    Unsubscribe m_OnGameEraChangedEventHandle{};
    Unsubscribe m_OnPlayerChangedEraHandle{};
    std::int32_t m_EraType{};
    std::int32_t m_EraChronologyIndex{};
};

} // namespace c6::requirements
