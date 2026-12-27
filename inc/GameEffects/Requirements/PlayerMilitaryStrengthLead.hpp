#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/DomainTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerMilitaryStrengthLead final : public GameEffects::Requirements::SimpleRequirement {
    int m_MinimumDelta;
    float m_StrengthRatio;
    GameCore::DomainTypes m_MilitaryType;
    GameCore::Message::Handle m_OnTurnStartedHandle;
public:
    // XP2 declaration 0x23880e0
    // XP2 declaration 0x2388140
    virtual ~PlayerMilitaryStrengthLead();
    // XP2 declaration 0x2387ed0
    static const char * GetTypeName();
    // XP2 declaration 0x2387ee0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2387ef0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2388160
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2388240
    void OnTurnStarted(const GameEffects::PlayerReference player);
};

} // namespace GameEffects::Requirements
