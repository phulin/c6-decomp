#include "GameCore/Reporting/Event/UnitMoved.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"

namespace GameCore::Reporting::Event {

// Linux XP2 RVA 0x2d4b2d0
UnitMoved::UnitMoved(const Player::UnitID& id, const PlotCoord& location, bool fromVisible,
                     bool toVisible, uint stateChange, const Player::ComponentID parent) {
    AddID(id, m_kParameters);
    AddLocation(location, m_kParameters);
    m_kParameters.SetVariant(0x476bda03, fromVisible);
    m_kParameters.SetVariant(0xc6a27b74, toVisible);
    m_kParameters.SetVariant(0x15808e44, stateChange);
    if (parent.IsValid())
        m_kParameters.SetVariant(0xc02eac8a, parent, ::Data::VariantValueType(0x400), 0x1000000);
}

// Linux XP2 RVA 0x2c439d0
const ParameterMap& UnitMoved::Get() {
    return m_kParameters;
}

} // namespace GameCore::Reporting::Event
