#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class GameClimateLevelAtLeast final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnGameTurnStarted;
    int m_iClimateLevel;
public:
    // XP2 declaration 0x23f2680
    // XP2 declaration 0x23f26e0
    virtual ~GameClimateLevelAtLeast();
    // XP2 declaration 0x23f2520
    static const char * GetTypeName();
    // XP2 declaration 0x23f2530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23f2540
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23f2700
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23f2730
    void OnTurnStarted();
};

} // namespace GameEffects::Requirements
