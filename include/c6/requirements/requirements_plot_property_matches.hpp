#pragma once

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class PlotPropertyMatches : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2549300
    PlotPropertyMatches() = default;
    // Linux XP2 RVA 0x238eca0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLOT_PROPERTY_MATCHES"; }
private:
    bool m_bFixedPlot{};
    Unsubscribe m_UnitMovedEventHandle{};
    Unsubscribe m_PlotPropertyChangedEventHandle{};
    std::uint32_t m_propertyKey{};
    std::int32_t m_propertyMinimum{};
};

} // namespace c6::requirements
