#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotRequirement.h"

namespace GameEffects::Requirements {

class AdjacentPlotRequirement : public GameEffects::Requirements::PlotRequirement {
    uint8_t m_MinRange;
    uint8_t m_MaxRange;
protected:
    // XP2 declaration 0x2373b90
    virtual bool AdjacentPlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    virtual GameEffects::RequirementState TestAdjacentPlot(const GameCore::Map::Plot::Instance *, const GameCore::Map::Plot::Instance *) = 0;
private:
    // XP2 declaration 0x2373ba0
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2373ca0
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
};

} // namespace GameEffects::Requirements
