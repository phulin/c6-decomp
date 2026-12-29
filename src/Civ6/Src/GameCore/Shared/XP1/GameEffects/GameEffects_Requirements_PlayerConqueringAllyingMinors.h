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

class PlayerConqueringAllyingMinors final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnWarDeclaredHandle;
    GameCore::Message::Handle m_OnPeaceDeclaredHandle;
    GameCore::Message::Handle m_OnPlayerGaveInfluenceToken;
public:
    // XP2 declaration 0x23b9150
    // XP2 declaration 0x23b9200
    virtual ~PlayerConqueringAllyingMinors();
    // XP2 declaration 0x23b8f60
    static const char * GetTypeName();
    // XP2 declaration 0x23b8f70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b8f80
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b9220
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b9340
    void OnWarDeclared(const GameEffects::PlayerReference & a, const GameEffects::PlayerReference & b, GameCore::WarTypes warType);
    // XP2 declaration 0x23b9390
    void OnPeaceDeclared(const GameEffects::PlayerReference & a, const GameEffects::PlayerReference & b);
    // XP2 declaration 0x23b93e0
    void OnPlayerGaveInfluenceToken(const GameEffects::PlayerReference & a, const GameEffects::PlayerReference & b, int iTokensReceived);
};

} // namespace GameEffects::Requirements
