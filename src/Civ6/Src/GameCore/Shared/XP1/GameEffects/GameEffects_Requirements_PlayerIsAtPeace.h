#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerIsAtPeace final : public GameEffects::Requirements::SimpleRequirement {
    int m_minNumberTurns;
    GameCore::Message::Handle m_OnWarDeclaredHandle;
    GameCore::Message::Handle m_OnPeaceDeclaredHandle;
    GameCore::Message::Handle m_OnPlayerMetHandle;
    GameCore::Message::Handle m_OnPlayerTurnStartedHandle;
public:
    // XP2 declaration 0x23be940
    // XP2 declaration 0x23bea10
    virtual ~PlayerIsAtPeace();
    // XP2 declaration 0x23be650
    static const char * GetTypeName();
    // XP2 declaration 0x23be660
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23be670
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23bea30
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23beb80
    void OnPeaceDeclared(const GameEffects::PlayerReference & a, const GameEffects::PlayerReference & b);
    // XP2 declaration 0x23bec00
    void OnTurnStarted(const GameEffects::PlayerReference & a);
    // XP2 declaration 0x23beb00
    void OnWarDeclared(const GameEffects::PlayerReference & a, const GameEffects::PlayerReference & b, GameCore::WarTypes);
};

} // namespace GameEffects::Requirements
