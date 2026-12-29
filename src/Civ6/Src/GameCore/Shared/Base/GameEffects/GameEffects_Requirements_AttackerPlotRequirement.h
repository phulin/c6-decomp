#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class AttackerPlotRequirement : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_UnitMovedEventHandle;
protected:
    // XP2 declaration 0x23744f0
    // XP2 declaration 0x2374920
    virtual ~AttackerPlotRequirement();
    // XP2 declaration 0x2374930
    bool IsFixedPlot();
    // XP2 declaration 0x2374960
    const GameCore::Map::Plot::Instance * GetPlot() const;
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance *) = 0;
    // XP2 declaration 0x2374b10
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2374b00
    virtual bool AttackerPlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
private:
    // XP2 declaration 0x23749a0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2374a70
    void OnUnitMoved(GameCore::Unit::Instance * unit, const GameCore::PlotCoord & from, const GameCore::PlotCoord & to);
};

} // namespace GameEffects::Requirements

namespace GameEffects::Requirements {
inline AttackerPlotRequirement::~AttackerPlotRequirement() {
    m_UnitMovedEventHandle.Unsubscribe();
}
}
