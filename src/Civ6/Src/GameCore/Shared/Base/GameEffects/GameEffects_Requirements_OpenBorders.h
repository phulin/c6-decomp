#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class OpenBorders final : public GameEffects::Requirements::SimpleRequirement {
    int m_gracePeriod;
    GameCore::Message::Handle m_OnEstablishedEventHandle;
    GameCore::Message::Handle m_OnEndedEventHandle;
    GameCore::Message::Handle m_OnOwnerTurnStarted;
public:
    // XP2 declaration 0x237b100
    // XP2 declaration 0x237b1b0
    virtual ~OpenBorders();
    // XP2 declaration 0x237ae60
    static const char * GetTypeName();
    // XP2 declaration 0x237ae70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237ae80
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237b1d0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x237b2c0
    void OnOpenBordersEstablished(const GameEffects::PlayerReference & receiver, const GameEffects::PlayerReference & granter);
    // XP2 declaration 0x237b360
    void OnPlayerTurnStarted(const GameEffects::PlayerReference & receiver);
};

} // namespace GameEffects::Requirements
