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

class PlayerIsSameSecretSociety final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnPlayerJoinedSecretSocietyHandle;
    GameCore::Message::Handle m_OnPlayerLeftSecretSocietyHandle;
public:
    // XP2 declaration 0x23bfb60
    // XP2 declaration 0x23bfbe0
    virtual ~PlayerIsSameSecretSociety();
    // XP2 declaration 0x23bfa30
    static const char * GetTypeName();
    // XP2 declaration 0x23bfa40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23bfa50
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23bfc00
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23bfc80
    void OnSecretSocietyChanged(GameCore::PlayerTypes ePlayer, GameCore::SecretSocietyTypes eSecretSociety);
};

} // namespace GameEffects::Requirements
