#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class DeclaredFriend final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnPlayerTurnStartHandle;
    GameCore::Message::Handle m_OnDeclaredFriendHandle;
public:
    // XP2 declaration 0x2378520
    // XP2 declaration 0x23785a0
    virtual ~DeclaredFriend();
    // XP2 declaration 0x23783c0
    static const char * GetTypeName();
    // XP2 declaration 0x23783d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23783e0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23785c0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2378650
    void OnPlayerTurnStart(const GameEffects::PlayerReference & player);
    // XP2 declaration 0x23786a0
    void OnDeclareFriendship(const GameEffects::PlayerReference & playerA, const GameEffects::PlayerReference & playerB);
};

} // namespace GameEffects::Requirements
