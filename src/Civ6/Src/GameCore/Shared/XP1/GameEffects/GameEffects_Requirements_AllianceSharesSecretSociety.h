#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class AllianceSharesSecretSociety final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnSecretSocietyJoinedHandle;
    GameCore::Message::Handle m_OnSecretSocietyLeftHandle;
public:
    // XP2 declaration 0x23aff70
    // XP2 declaration 0x23afff0
    virtual ~AllianceSharesSecretSociety();
    // XP2 declaration 0x23afda0
    static const char * GetTypeName();
    // XP2 declaration 0x23afdb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23afdc0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23afed0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23aff20
    void OnSecretSocietyChanged(GameCore::PlayerTypes player, GameCore::SecretSocietyTypes eSecretSociety);
};

} // namespace GameEffects::Requirements
