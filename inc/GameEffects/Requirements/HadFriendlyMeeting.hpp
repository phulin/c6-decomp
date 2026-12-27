#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class HadFriendlyMeeting final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnPlayersMetHandle;
public:
    // XP2 declaration 0x237ab90
    // XP2 declaration 0x237abf0
    virtual ~HadFriendlyMeeting();
    // XP2 declaration 0x237aac0
    static const char * GetTypeName();
    // XP2 declaration 0x237aad0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237aae0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237ac10
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x237aca0
    void OnPlayersMet(const GameEffects::PlayerReference & playerA, const GameEffects::PlayerReference & playerB);
};

} // namespace GameEffects::Requirements
