#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerCompetingMinors final : public GameEffects::Requirements::SimpleRequirement {
    int m_PercentCompeting;
    GameCore::Message::Handle m_OnPlayerGaveInfluenceToken;
public:
    // XP2 declaration 0x23b8d70
    // XP2 declaration 0x23b8dd0
    virtual ~PlayerCompetingMinors();
    // XP2 declaration 0x23b8c20
    static const char * GetTypeName();
    // XP2 declaration 0x23b8c30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b8c40
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b8df0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b8f20
    void OnPlayerGaveInfluenceToken(const GameEffects::PlayerReference & a, const GameEffects::PlayerReference & b, int iTokensReceived);
};

} // namespace GameEffects::Requirements
