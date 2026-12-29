#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class UnitDeathXTurnsAgo final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnTurnProgressed;
    int m_TurnDifference;
    bool m_bScale;
    GameCore::GameSpeed_ScalingTypes m_eScalingType;
public:
    // XP2 declaration 0x2396770
    // XP2 declaration 0x23967d0
    virtual ~UnitDeathXTurnsAgo();
    // XP2 declaration 0x2396520
    static const char * GetTypeName();
    // XP2 declaration 0x2396530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2396540
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23967f0
    virtual GameEffects::RequirementState Test();
};

} // namespace GameEffects::Requirements
