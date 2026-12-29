#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerIsHuman final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnPlayerConnectedHandle;
    GameCore::Message::Handle m_OnPlayerDisconnectedHandle;
public:
    // XP2 declaration 0x2386280
    // XP2 declaration 0x2386300
    virtual ~PlayerIsHuman();
    // XP2 declaration 0x2386120
    static const char * GetTypeName();
    // XP2 declaration 0x2386130
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2386140
    virtual bool IsEphemeral() const;
private:
    // XP2 declaration 0x2386150
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2386320
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2386360
    void OnPlayerConnect(const GameCore::PlayerTypes & a);
    // XP2 declaration 0x23863b0
    void OnPlayerDisconnect(const GameCore::PlayerTypes & a);
};

} // namespace GameEffects::Requirements
