#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_AdjacentPlotRequirement.h"

namespace GameEffects::Requirements {

class PlotAdjacentTerrainTypeMatches final : public GameEffects::Requirements::AdjacentPlotRequirement {
    GameCore::TerrainTypes m_eTerrainType;
    GameCore::Message::Handle m_PlotAnnexedHandle;
public:
    // XP2 declaration 0x23c4e90
    // XP2 declaration 0x23c4ef0
    virtual ~PlotAdjacentTerrainTypeMatches();
    // XP2 declaration 0x23c4c30
    static const char * GetTypeName();
    // XP2 declaration 0x23c4c40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c4c50
    virtual bool AdjacentPlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c4f10
    virtual GameEffects::RequirementState TestAdjacentPlot(const GameCore::Map::Plot::Instance * basePlot, const GameCore::Map::Plot::Instance * adjacentPlot);
    // XP2 declaration 0x23c4f30
    void OnPlotChanged(GameCore::Map::Plot::Instance * plot);
};

} // namespace GameEffects::Requirements
