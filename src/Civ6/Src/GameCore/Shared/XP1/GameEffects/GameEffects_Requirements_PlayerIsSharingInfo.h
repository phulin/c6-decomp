#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerIsSharingInfo final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnOpenBordersEstablished;
    GameCore::Message::Handle m_OnOpenBordersEnded;
    GameCore::Message::Handle m_OnDelegationEstablished;
    GameCore::Message::Handle m_OnDelegationEnded;
    GameCore::Message::Handle m_OnEmbassyEstablished;
    GameCore::Message::Handle m_OnEmbassyEnded;
    GameCore::Message::Handle m_OnFriendshipEstablished;
    GameCore::Message::Handle m_OnFriendshipEnded;
    bool m_bSharingInfoWell;
public:
    // XP2 declaration 0x23c0240
    // XP2 declaration 0x23c03b0
    virtual ~PlayerIsSharingInfo();
    // XP2 declaration 0x23bfe10
    static const char * GetTypeName();
    // XP2 declaration 0x23bfe20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23bfe30
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c03d0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23c0550
    void OnUpdate(const GameEffects::PlayerReference & receiver, const GameEffects::PlayerReference & granter);
};

} // namespace GameEffects::Requirements
