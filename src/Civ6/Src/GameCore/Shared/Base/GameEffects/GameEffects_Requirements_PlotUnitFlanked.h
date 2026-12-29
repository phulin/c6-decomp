#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlotRequirement.h"

namespace GameEffects::Requirements {

class PlotUnitFlanked final : public GameEffects::Requirements::PlotRequirement {
    GameCore::Message::Handle m_OnUnitMovedEventHandle;
public:
    // XP2 declaration 0x2390140
    // XP2 declaration 0x23901a0
    virtual ~PlotUnitFlanked();
    // XP2 declaration 0x2390070
    static const char * GetTypeName();
    // XP2 declaration 0x2390080
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2390090
    virtual bool PlotRequirement_OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23901c0
    virtual GameEffects::RequirementState TestPlot(const GameCore::Map::Plot::Instance * plot);
    // XP2 declaration 0x23903e0
    void OnUnitMoved(GameCore::Unit::Instance * pUnit, const GameCore::PlotCoord & from, const GameCore::PlotCoord & to);
};

} // namespace GameEffects::Requirements
