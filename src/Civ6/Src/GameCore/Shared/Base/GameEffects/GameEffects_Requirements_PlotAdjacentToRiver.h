#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotRequirement.h"

namespace GameEffects::Requirements {

class PlotAdjacentToRiver final : public GameEffects::Requirements::PlotRequirement {
public:
    // XP2 declaration 0x238c2f0
    static const char * GetTypeName();
    // XP2 declaration 0x238c300
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238c310
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
};

} // namespace GameEffects::Requirements
