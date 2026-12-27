#pragma once

#include "Libraries.hpp"

namespace GameCore::Emergency { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/EmergencyTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerInJointEmergency final : public GameEffects::Requirements::SimpleRequirement {
    const GameCore::Emergency::Instance * m_localEmergencyInstance;
    bool m_bHostileOnly;
    GameCore::Message::Handle m_OnEmergencyStartHandle;
    GameCore::Message::Handle m_OnEmergencyEndHandle;
public:
    // XP2 declaration 0x23f38a0
    // XP2 declaration 0x23f3920
    virtual ~PlayerInJointEmergency();
    // XP2 declaration 0x23f3710
    static const char * GetTypeName();
    // XP2 declaration 0x23f3720
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23f3730
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23f3940
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23f3a90
    void OnEmergencyStartOrEnd(GameCore::PlayerTypes target, GameCore::EmergencyTypes emergency, int extra);
};

} // namespace GameEffects::Requirements
