#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class Delegation final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnEstablishedEventHandle;
    GameCore::Message::Handle m_OnEndedEventHandle;
public:
    // XP2 declaration 0x2378b80
    // XP2 declaration 0x2378c00
    virtual ~Delegation();
    // XP2 declaration 0x2378a30
    static const char * GetTypeName();
    // XP2 declaration 0x2378a40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2378a50
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2378c20
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2378cb0
    void OnDelegationEstablished(const GameEffects::PlayerReference & sender, const GameEffects::PlayerReference & sendee);
};

} // namespace GameEffects::Requirements
