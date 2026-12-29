#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class UnitInOwnerTerritory final : public GameEffects::Requirements::SimpleRequirement {
protected:
    GameCore::Message::Handle m_OnUnitMovedEventHandle;
    GameCore::Message::Handle m_PlotAnnexedEventHandle;
public:
    // XP2 declaration 0x2397720
    // XP2 declaration 0x23977a0
    virtual ~UnitInOwnerTerritory();
    // XP2 declaration 0x23975a0
    static const char * GetTypeName();
    // XP2 declaration 0x23975b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x23975c0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23977c0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2397840
    void OnUnitMoved(GameCore::Unit::Instance * pUnit, const GameCore::PlotCoord & from, const GameCore::PlotCoord & to);
    // XP2 declaration 0x23978f0
    void OnPlotAnnexed(GameCore::Map::Plot::Instance * pkPlot);
};

} // namespace GameEffects::Requirements
