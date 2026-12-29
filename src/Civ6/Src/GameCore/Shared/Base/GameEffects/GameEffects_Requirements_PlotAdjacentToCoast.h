#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_AdjacentPlotRequirement.h"

namespace GameEffects::Requirements {

class PlotAdjacentToCoast final : public GameEffects::Requirements::AdjacentPlotRequirement {
public:
    // XP2 declaration 0x238bc50
    static const char * GetTypeName();
    // XP2 declaration 0x238bc60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238bc70
    virtual GameEffects::RequirementState TestAdjacentPlot(const GameCore::Map::Plot::Instance * basePlot, const GameCore::Map::Plot::Instance * adjacentPlot);
};

} // namespace GameEffects::Requirements
