#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerHasResourceVisibility final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::ResourceTypes m_ResourceType;
    GameCore::Message::Handle m_OnPlayerResourceVisibilityChanged;
public:
    // XP2 declaration 0x2385000
    // XP2 declaration 0x2385060
    virtual ~PlayerHasResourceVisibility();
    // XP2 declaration 0x2384ed0
    static const char * GetTypeName();
    // XP2 declaration 0x2384ee0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2384ef0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2385080
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23850d0
    void OnPlayerResourceVisibilityChanged(const GameEffects::PlayerReference & a, GameCore::ResourceTypes b);
};

} // namespace GameEffects::Requirements
