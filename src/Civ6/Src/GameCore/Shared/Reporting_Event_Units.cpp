#include "Civ6/Src/GameCore/Shared/Reporting_Event_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "au/GameCore/Reporting/Event/UnitMoved.cpp.h"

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

} // namespace GameCore::Reporting::Event
