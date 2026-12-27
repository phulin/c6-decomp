#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class ComponentID; }
namespace GameCore::Player { class UnitID; }
namespace GameCore { struct PlotCoord; }

#include "Data/TypedVariantMap.hpp"
#include "GameCore/Reporting/Event/ParameterMap.hpp"
#include "uint.hpp"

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
