#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class GameTurnAtLeast final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;
    int m_MinGameTurn;
    bool m_AdjustForGameSpeed;
public:
    // XP2 declaration 0x237a680
    // XP2 declaration 0x237a6e0
    virtual ~GameTurnAtLeast();
    // XP2 declaration 0x237a3c0
    static const char * GetTypeName();
    // XP2 declaration 0x237a3d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237a3e0
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    // XP2 declaration 0x237a500
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237a700
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x237a710
    void OnGameTurnIncremented();
    // XP2 declaration 0x237a4a0
    bool IsTurnAtLeast() const;
};

} // namespace GameEffects::Requirements
