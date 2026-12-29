#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_AdjacentPlotRequirement.h"

namespace GameEffects::Requirements {

class PlotAnyAdjacentResource final : public GameEffects::Requirements::AdjacentPlotRequirement {
    GameCore::Message::Handle m_PlotAnnexedHandle;
    GameCore::Message::Handle m_ResourceHarvestedHandle;
    GameCore::Message::Handle m_PlayerResourcesPlotVisibilityChangedHandle;
public:
    // XP2 declaration 0x23c5ab0
    // XP2 declaration 0x23c5b60
    virtual ~PlotAnyAdjacentResource();
    // XP2 declaration 0x23c5670
    static const char * GetTypeName();
    // XP2 declaration 0x23c5680
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c5690
    virtual bool AdjacentPlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c5b80
    virtual GameEffects::RequirementState TestAdjacentPlot(const GameCore::Map::Plot::Instance * basePlot, const GameCore::Map::Plot::Instance * adjacentPlot);
    // XP2 declaration 0x23c5bf0
    void OnResourceChanged(GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x23c5c40
    void OnResourceChangedConst(const GameCore::Map::Plot::Instance * plot);
};

} // namespace GameEffects::Requirements
