#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/AdjacentPlotRequirement.hpp"

namespace GameEffects::Requirements {

class PlotAdjacentToNaturalWonder final : public GameEffects::Requirements::AdjacentPlotRequirement {
public:
    // XP2 declaration 0x238bd70
    static const char * GetTypeName();
    // XP2 declaration 0x238bd80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238bd90
    virtual GameEffects::RequirementState TestAdjacentPlot(const GameCore::Map::Plot::Instance * basePlot, const GameCore::Map::Plot::Instance * adjacentPlot);
};

} // namespace GameEffects::Requirements
