#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

namespace GameEffects::Requirements {

class PlayerHasAtLeastNumMilitaryUnits final : public GameEffects::Requirements::SimpleRequirement {
    int m_Amount;
    GameCore::Message::Handle m_OnUnitCreated;
    GameCore::Message::Handle m_OnUnitDestroyed;
public:
    // XP2 declaration 0x237fb40
    // XP2 declaration 0x237fbc0
    virtual ~PlayerHasAtLeastNumMilitaryUnits();
    // XP2 declaration 0x237f960
    static const char * GetTypeName();
    // XP2 declaration 0x237f970
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237f980
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237fbe0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x237fc30
    void OnUnitCreatedOrDestroyed(const GameEffects::UnitReference a);
};

} // namespace GameEffects::Requirements
