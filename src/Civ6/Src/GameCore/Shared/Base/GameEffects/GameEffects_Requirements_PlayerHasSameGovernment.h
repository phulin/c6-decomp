#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerHasSameGovernment final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnGovernmentChangedEventHandle;
public:
    // XP2 declaration 0x23851f0
    // XP2 declaration 0x2385250
    virtual ~PlayerHasSameGovernment();
    // XP2 declaration 0x2385120
    static const char * GetTypeName();
    // XP2 declaration 0x2385130
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2385140
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2385270
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23852f0
    void OnGovernmentChanged(const GameCore::Player::Instance * player, GameCore::GovernmentTypes government);
};

} // namespace GameEffects::Requirements
