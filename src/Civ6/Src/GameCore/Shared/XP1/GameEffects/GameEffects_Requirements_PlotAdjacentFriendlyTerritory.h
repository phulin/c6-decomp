#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_AdjacentPlotRequirement.h"

namespace GameEffects::Requirements {

class PlotAdjacentFriendlyTerritory final : public GameEffects::Requirements::AdjacentPlotRequirement {
    GameCore::Message::Handle m_PlotAnnexedEventHandle;
public:
    // XP2 declaration 0x23c4a60
    // XP2 declaration 0x23c4ac0
    virtual ~PlotAdjacentFriendlyTerritory();
    // XP2 declaration 0x23c4ae0
    static const char * GetTypeName();
    // XP2 declaration 0x23c4af0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x23c4bb0
    void OnPlotAnnexed(GameCore::Map::Plot::Instance * pkPlot);
private:
    // XP2 declaration 0x23c4b00
    virtual bool AdjacentPlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c4bc0
    virtual GameEffects::RequirementState TestAdjacentPlot(const GameCore::Map::Plot::Instance * basePlot, const GameCore::Map::Plot::Instance * adjacentPlot);
};

} // namespace GameEffects::Requirements
