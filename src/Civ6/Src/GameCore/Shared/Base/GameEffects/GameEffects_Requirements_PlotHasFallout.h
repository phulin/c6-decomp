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

class PlotHasFallout final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnFalloutChangedHandle;
    GameCore::Message::Handle m_OnUnitMovedEventHandle;
public:
    // XP2 declaration 0x238d7b0
    // XP2 declaration 0x238d830
    virtual ~PlotHasFallout();
    // XP2 declaration 0x238d650
    static const char * GetTypeName();
    // XP2 declaration 0x238d660
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238d670
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x238d850
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x238d8d0
    void OnFalloutChanged(const GameCore::PlotCoord location, const int duration, const int iPreventsWork);
    // XP2 declaration 0x238d930
    void OnUnitMoved(GameCore::Unit::Instance * pUnit, const GameCore::PlotCoord & from, const GameCore::PlotCoord & to);
};

} // namespace GameEffects::Requirements
