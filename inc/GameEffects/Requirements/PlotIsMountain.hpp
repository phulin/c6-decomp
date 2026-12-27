#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { class TypeInfo; }

#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/PlotRequirement.hpp"

namespace GameEffects::Requirements {

class PlotIsMountain final : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x23c7ba0
    static const char * GetTypeName();
    // XP2 declaration 0x23c7bb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c7bc0
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
};

} // namespace GameEffects::Requirements
