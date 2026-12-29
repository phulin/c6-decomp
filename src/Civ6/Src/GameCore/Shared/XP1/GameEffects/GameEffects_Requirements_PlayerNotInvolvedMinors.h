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

class PlayerNotInvolvedMinors final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnWarDeclaredHandle;
    GameCore::Message::Handle m_OnPeaceDeclaredHandle;
    GameCore::Message::Handle m_OnPlayerGaveInfluenceToken;
public:
    // XP2 declaration 0x23c1bb0
    // XP2 declaration 0x23c1c60
    virtual ~PlayerNotInvolvedMinors();
    // XP2 declaration 0x23c19c0
    static const char * GetTypeName();
    // XP2 declaration 0x23c19d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c19e0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c1c80
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23c1d90
    void OnWarDeclared(const GameEffects::PlayerReference & a, const GameEffects::PlayerReference & b, GameCore::WarTypes warType);
    // XP2 declaration 0x23c1de0
    void OnPeaceDeclared(const GameEffects::PlayerReference & a, const GameEffects::PlayerReference & b);
    // XP2 declaration 0x23c1e30
    void OnPlayerGaveInfluenceToken(const GameEffects::PlayerReference & a, const GameEffects::PlayerReference & b, int iTokensReceived);
};

} // namespace GameEffects::Requirements
