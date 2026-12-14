#include "c6/reporting_event_units.hpp"

namespace c6::reporting {

// Linux XP2 RVA 0x2d4b2d0
UnitMoved::UnitMoved(NotificationTarget unit, PlotCoord location, bool from_visible, bool to_visible,
                     std::uint32_t state_change, NotificationTarget parent) {
    parameters.emplace(0xf0548bb7, unit);
    parameters.emplace(0x8c468e3c, location);
    parameters.emplace(0x476bda03, from_visible);
    parameters.emplace(0xc6a27b74, to_visible);
    parameters.emplace(0x15808e44, state_change);
    if (parent.IsValid()) parameters.emplace(0xc02eac8a, parent);
}

// Linux XP2 RVA 0x2c439d0
const UnitMoved::ParameterMap& UnitMoved::Get() const {
    return parameters;
}

} // namespace c6::reporting

#if 0 // XP2 scaffold
// GameCore::Reporting::Event::UnitMoved
// XP2 pending 0x2c439e0
GameCore::Reporting::Event::UnitMoved::~UnitMoved() {
    /* XP2 assembly
    0x2c439e0: jmp    1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    */
    throw "TODO: reconstruct 0x2c439e0";
}
#endif // XP2 scaffold
