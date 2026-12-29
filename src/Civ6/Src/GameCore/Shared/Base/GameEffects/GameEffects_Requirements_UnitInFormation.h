#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class UnitInFormation final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnUnitFormationChangedEventHandle;
public:
    // XP2 declaration 0x2397460
    // XP2 declaration 0x23974c0
    virtual ~UnitInFormation();
    // XP2 declaration 0x2397380
    static const char * GetTypeName();
    // XP2 declaration 0x2397390
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23973a0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23974e0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2397530
    void OnUnitFormationChanged(const GameCore::Unit::Instance * pUnit);
};

} // namespace GameEffects::Requirements
