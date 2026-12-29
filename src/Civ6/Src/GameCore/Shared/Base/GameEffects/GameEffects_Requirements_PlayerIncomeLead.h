#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerIncomeLead final : public GameEffects::Requirements::SimpleRequirement {
    int m_MinimumDelta;
    float m_YieldRatio;
    GameCore::Message::Handle m_OnTurnStartHandle;
public:
    // XP2 declaration 0x2385b20
    // XP2 declaration 0x2385b80
    virtual ~PlayerIncomeLead();
    // XP2 declaration 0x2385970
    static const char * GetTypeName();
    // XP2 declaration 0x2385980
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2385990
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2385ba0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2385da0
    void OnTurnStarted(const GameCore::Player::Instance * player);
};

} // namespace GameEffects::Requirements
