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

class PlayerIsDifferentSecretSociety final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnPlayerDiscoveredSecretSocietyHandle;
    GameCore::Message::Handle m_OnPlayerJoinedSecretSocietyHandle;
    GameCore::Message::Handle m_OnPlayerLeftSecretSocietyHandle;
public:
    // XP2 declaration 0x23bf460
    // XP2 declaration 0x23bf510
    virtual ~PlayerIsDifferentSecretSociety();
    // XP2 declaration 0x23bf2c0
    static const char * GetTypeName();
    // XP2 declaration 0x23bf2d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23bf2e0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23bf530
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23bf5b0
    void OnSecretSocietyChanged(GameCore::PlayerTypes ePlayer, GameCore::SecretSocietyTypes eSecretSociety);
};

} // namespace GameEffects::Requirements
