#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerStandingArmyLead final : public GameEffects::Requirements::SimpleRequirement {
    int m_MinimumDelta;
    float m_StrengthRatio;
    GameCore::Message::Handle m_OnUnitCreatedHandle;
    GameCore::Message::Handle m_OnUnitPromotionEarnedHandle;
    GameCore::Message::Handle m_OnUnitDestroyedHandle;
public:
    // XP2 declaration 0x23890e0
    // XP2 declaration 0x2389190
    virtual ~PlayerStandingArmyLead();
    // XP2 declaration 0x2388e00
    static const char * GetTypeName();
    // XP2 declaration 0x2388e10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2388e20
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23891b0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2389290
    void OnUnitChanged();
};

} // namespace GameEffects::Requirements
