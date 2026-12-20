#include "GameCore/Reporting/Event/Units.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"

namespace GameCore::Reporting::Event {

// Linux XP2 RVA 0x2d4b2d0
UnitMoved::UnitMoved(const Player::UnitID& unit, const Simulation::PlotCoord& location, bool from_visible, bool to_visible,
                     std::uint32_t state_change, Player::ComponentID parent) {
    AddID(unit, m_kParameters);
    AddLocation(location, m_kParameters);
    m_kParameters.SetVariant(0x476bda03, from_visible);
    m_kParameters.SetVariant(0xc6a27b74, to_visible);
    m_kParameters.SetVariant(0x15808e44, state_change);
    if (parent.IsValid())
        m_kParameters.SetVariant(0xc02eac8a, parent, Data::VariantValueType::dvt_UserType, 0x01000000);
}

// Linux XP2 RVA 0x2c439d0
const UnitMoved::ParameterMap& UnitMoved::Get() const {
    return m_kParameters;
}

// Linux XP2 RVA 0x2c439e0
UnitMoved::~UnitMoved() = default;

} // namespace GameCore::Reporting::Event
