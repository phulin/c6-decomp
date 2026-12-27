#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameEffects/UnitReference.hpp"

namespace GameEffects::Requirements {

class PlayerGotGreatPerson final : public GameEffects::Requirements::SimpleRequirement {
    float m_GreatPersonRatio;
    int m_MinimumDelta;
    GameCore::Message::Handle m_OnGreatPersonGainedHandle;
public:
    // XP2 declaration 0x23bb240
    // XP2 declaration 0x23bb2a0
    virtual ~PlayerGotGreatPerson();
    // XP2 declaration 0x23bb0a0
    static const char * GetTypeName();
    // XP2 declaration 0x23bb0b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23bb0c0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23bb2c0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23bb390
    void OnGreatPersonGained(const GameEffects::UnitReference unit);
};

} // namespace GameEffects::Requirements
