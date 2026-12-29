#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlotNearbyFriendlyUnitTagMatches final : public GameEffects::Requirements::SimpleRequirement {
    bool m_bHasTag;
    std::string m_sUnitTag;
    int m_MinDistance;
    int m_MaxDistance;
    GameCore::Message::Handle m_OnUnitMovedEventHandle;
public:
    // XP2 declaration 0x23c7e90
    // XP2 declaration 0x23c7f00
    virtual ~PlotNearbyFriendlyUnitTagMatches();
    // XP2 declaration 0x23c7bf0
    static const char * GetTypeName();
    // XP2 declaration 0x23c7c00
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c7c10
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c7f20
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23c80a0
    void OnUnitMoved(GameCore::Unit::Instance * pUnit, const GameCore::PlotCoord & from, const GameCore::PlotCoord & to);
};

} // namespace GameEffects::Requirements
