#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerHasActiveAllianceOfAtLeastLevel final : public GameEffects::Requirements::SimpleRequirement {
    int m_Level;
    GameCore::Message::Handle m_OnAllianceEndedHandle;
    GameCore::Message::Handle m_OnAllianceDeclaredHandle;
    GameCore::Message::Handle m_OnAllianceLeveledHandle;
public:
    // XP2 declaration 0x23bbbb0
    // XP2 declaration 0x23bbc60
    virtual ~PlayerHasActiveAllianceOfAtLeastLevel();
    // XP2 declaration 0x23bbc80
    static const char * GetTypeName();
    // XP2 declaration 0x23bbc90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23bbca0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23bbef0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23bbfb0
    void OnAllianceUpdated(GameCore::PlayerTypes ePlayer1, GameCore::PlayerTypes ePlayer2);
};

} // namespace GameEffects::Requirements
