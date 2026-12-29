#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotRequirement.h"

namespace GameEffects::Requirements {

class PlotIsAppealBetween final : public GameEffects::Requirements::PlotRequirement {
    int m_iMinAppeal;
    int m_iMaxAppeal;
    GameCore::Message::Handle m_plotAppealEventHandle;
public:
    // XP2 declaration 0x238e400
    // XP2 declaration 0x238e460
    virtual ~PlotIsAppealBetween();
    // XP2 declaration 0x238e480
    static const char * GetTypeName();
    // XP2 declaration 0x238e490
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238e4a0
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x238e620
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x238e660
    void OnPlotAppealChanged(const GameCore::Map::Plot::Instance * plot);
};

} // namespace GameEffects::Requirements
