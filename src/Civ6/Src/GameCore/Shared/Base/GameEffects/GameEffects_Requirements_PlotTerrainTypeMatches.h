#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotRequirement.h"

namespace GameEffects::Requirements {

class PlotTerrainTypeMatches final : public GameEffects::Requirements::PlotRequirement {
    GameCore::TerrainTypes m_eTerrainType;
public:
    // XP2 declaration 0x238ffb0
    static const char * GetTypeName();
    // XP2 declaration 0x238ffc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x238ffd0
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
private:
    // XP2 declaration 0x2390040
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
};

} // namespace GameEffects::Requirements
