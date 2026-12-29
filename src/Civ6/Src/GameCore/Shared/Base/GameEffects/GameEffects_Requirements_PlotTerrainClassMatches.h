#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotRequirement.h"

namespace GameEffects::Requirements {

class PlotTerrainClassMatches final : public GameEffects::Requirements::PlotRequirement {
    GameCore::TerrainClassTypes m_eTerrainClass;
public:
    // XP2 declaration 0x238fe10
    static const char * GetTypeName();
    // XP2 declaration 0x238fe20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x238fe90
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
private:
    // XP2 declaration 0x238ff00
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
};

} // namespace GameEffects::Requirements
