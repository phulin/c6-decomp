#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerHasManyAlliances final : public GameEffects::Requirements::SimpleRequirement {
    int m_minimumOwnerAlliances;
    bool m_checkForFewer;
    GameCore::Message::Handle m_OnTurnStartHandle;
public:
    // XP2 declaration 0x23be290
    // XP2 declaration 0x23be2f0
    virtual ~PlayerHasManyAlliances();
    // XP2 declaration 0x23be100
    static const char * GetTypeName();
    // XP2 declaration 0x23be110
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23be120
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23be310
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23be3b0
    void OnTurnStarted(const GameCore::Player::Instance * player);
};

} // namespace GameEffects::Requirements
