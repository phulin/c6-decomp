#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlotAdjacentToOwner final : public GameEffects::Requirements::SimpleRequirement {
    int m_MinDistance;
    int m_MaxDistance;
    GameCore::Message::Handle m_OnContextMovedEventHandle;
    GameCore::Message::Handle m_OnSubjectMovedEventHandle;
public:
    // XP2 declaration 0x238c130
    // XP2 declaration 0x238c1b0
    virtual ~PlotAdjacentToOwner();
    // XP2 declaration 0x238bdd0
    static const char * GetTypeName();
    // XP2 declaration 0x238bde0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x238bdf0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x238c1d0
    virtual GameEffects::RequirementState Test();
};

} // namespace GameEffects::Requirements
