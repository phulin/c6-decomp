#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class EspionageIntrusionDetected final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnEspionageDetectedHandle;
public:
    // XP2 declaration 0x2379aa0
    // XP2 declaration 0x2379b00
    virtual ~EspionageIntrusionDetected();
    // XP2 declaration 0x23799d0
    static const char * GetTypeName();
    // XP2 declaration 0x23799e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23799f0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2379b20
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2379b30
    void OnEspionageDetected(const GameCore::Player::Instance * pkDetectingPlayer, const GameCore::Player::Instance * pkSpyingPlayer);
};

} // namespace GameEffects::Requirements
