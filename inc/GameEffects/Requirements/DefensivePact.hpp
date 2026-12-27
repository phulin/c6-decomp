#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class DefensivePact final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnEstablishedEventHandle;
    GameCore::Message::Handle m_OnEndedEventHandle;
public:
    // XP2 declaration 0x2378860
    // XP2 declaration 0x23788e0
    virtual ~DefensivePact();
    // XP2 declaration 0x2378730
    static const char * GetTypeName();
    // XP2 declaration 0x2378740
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2378750
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2378900
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2378990
    void OnDefensivePactEstablished(const GameEffects::PlayerReference & sender, const GameEffects::PlayerReference & sendee);
};

} // namespace GameEffects::Requirements
