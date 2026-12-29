#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlotRequirement : public GameEffects::Requirements::SimpleRequirement {
    bool m_bFixedPlot;
    GameCore::Message::Handle m_UnitMovedEventHandle;
protected:
    // XP2 declaration 0x238f0b0
    // XP2 declaration 0x23f8b20
    virtual ~PlotRequirement();
    // XP2 declaration 0x238f1d0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x238f1c0
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance *) = 0;
    // XP2 declaration 0x2373e70
    bool IsFixedPlot();
private:
    // XP2 declaration 0x238f0c0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
};

} // namespace GameEffects::Requirements

namespace GameEffects::Requirements {
inline bool PlotRequirement::IsFixedPlot() {
    return m_bFixedPlot;
}
}
