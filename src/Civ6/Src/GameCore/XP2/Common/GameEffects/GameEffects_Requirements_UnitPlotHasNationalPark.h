#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class UnitPlotHasNationalPark final : public GameEffects::Requirements::SimpleRequirement {
    bool m_bSameOwner;
    int m_MinDistance;
    int m_MaxDistance;
    GameCore::Message::Handle m_NationalParkConstructedEventHandle;
    GameCore::Message::Handle m_NationalParkDestroyedEventHandle;
    GameCore::Message::Handle m_OnUnitMovedEventHandle;
public:
    // XP2 declaration 0x23f47f0
    // XP2 declaration 0x23f48a0
    virtual ~UnitPlotHasNationalPark();
    // XP2 declaration 0x23f4520
    static const char * GetTypeName();
    // XP2 declaration 0x23f4530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23f4540
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23f48c0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23f4a60
    void OnNationalParkBuiltOrDestroyed(GameCore::PlayerTypes ePlayer, GameCore::PlotCoord ePlot);
    // XP2 declaration 0x23f4a70
    void OnUnitMoved(GameCore::Unit::Instance * pUnit, const GameCore::PlotCoord & from, const GameCore::PlotCoord & to);
};

} // namespace GameEffects::Requirements
