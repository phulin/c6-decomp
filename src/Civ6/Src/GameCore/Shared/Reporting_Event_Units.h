#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class UnitID; }
namespace GameCore { struct PlotCoord; }

#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Reporting::Event {

class UnitMoved {
    GameCore::Reporting::Event::ParameterMap m_kParameters;
public:
    // XP2 declaration 0x2d4b2d0
    UnitMoved(const GameCore::Player::UnitID & kID, const GameCore::PlotCoord & kLocation, bool bFromPlotVisible, bool bToPlotVisible, uint uiStateChange, const GameCore::Player::ComponentID kParent);
    // XP2 declaration 0x2c439d0
    const GameCore::Reporting::Event::ParameterMap & Get();
};

} // namespace GameCore::Reporting::Event

namespace GameCore::Reporting::Event {

// Linux XP2 RVA 0x2c439d0
inline const ParameterMap& UnitMoved::Get() {
    return m_kParameters;
}

} // namespace GameCore::Reporting::Event
