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

class CityHasCounterspy final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnUnitDestroyedHandle;
    GameCore::Message::Handle m_OnUnitMovedHandle;
public:
    // XP2 declaration 0x2375970
    // XP2 declaration 0x23759f0
    virtual ~CityHasCounterspy();
    // XP2 declaration 0x2375810
    static const char * GetTypeName();
    // XP2 declaration 0x2375820
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2375830
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2375a10
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2375ba0
    void OnUnitDestroyed(const GameCore::Unit::Instance * pkUnit);
    // XP2 declaration 0x2375c30
    void OnUnitMoved(const GameCore::Unit::Instance * pkUnit, const GameCore::PlotCoord & kFrom, const GameCore::PlotCoord & kTo);
};

} // namespace GameEffects::Requirements
