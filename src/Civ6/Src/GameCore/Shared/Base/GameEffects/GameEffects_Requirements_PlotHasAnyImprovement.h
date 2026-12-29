#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotRequirement.h"

namespace GameEffects::Requirements {

class PlotHasAnyImprovement final : public GameEffects::Requirements::PlotRequirement {
    GameCore::Message::Handle m_ImprovementConstructedEventHandle;
    GameCore::Message::Handle m_ImprovementDestroyedEventHandle;
    GameCore::Message::Handle m_ImprovementPillagedEventHandle;
    GameCore::Message::Handle m_ImprovementRepairedEventHandle;
public:
    // XP2 declaration 0x238d4e0
    // XP2 declaration 0x238d5b0
    virtual ~PlotHasAnyImprovement();
    // XP2 declaration 0x238d270
    static const char * GetTypeName();
    // XP2 declaration 0x238d280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238d290
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x238d5d0
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x238d600
    void OnImprovementConstructedOrDestroyed(const GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes improvement);
};

} // namespace GameEffects::Requirements
