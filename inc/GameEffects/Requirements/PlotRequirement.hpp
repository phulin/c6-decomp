#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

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
