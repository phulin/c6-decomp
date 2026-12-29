#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerMetXTurnsAgo final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnHasMetEventHandle;
    GameCore::Message::Handle m_TurnStartedEventHandle;
    int m_iTurnsAgo;
public:
    // XP2 declaration 0x2387c60
    // XP2 declaration 0x2387ce0
    virtual ~PlayerMetXTurnsAgo();
    // XP2 declaration 0x2387a70
    static const char * GetTypeName();
    // XP2 declaration 0x2387a80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2387a90
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2387d00
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2387dc0
    void OnPlayersMet(GameEffects::PlayerReference a, GameEffects::PlayerReference b);
    // XP2 declaration 0x2387e40
    void OnPlayerTurnStarted(GameEffects::PlayerReference a);
};

} // namespace GameEffects::Requirements
