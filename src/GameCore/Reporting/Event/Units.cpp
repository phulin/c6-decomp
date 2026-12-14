#include "GameCore/Reporting/Event/Units.hpp"

namespace GameCore::Reporting::Event {

// Linux XP2 RVA 0x2d4b2d0
UnitMoved::UnitMoved(GameCore::Player::ComponentID unit, Simulation::PlotCoord location, bool from_visible, bool to_visible,
                     std::uint32_t state_change, GameCore::Player::ComponentID parent) {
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

// XP2 pending 0x2c439e0
void UnitMoved::Destruct() {
    /* XP2 assembly
    0x2c439e0: jmp    1fb8bf0 <Data::TypedVariantMap::~TypedVariantMap()@plt>
    */
    ::xp2::unimplemented(0x2c439e0);
}

} // namespace GameCore::Reporting::Event
