#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerAtWarWithNeighbor final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_onWarDeclaredHandle;
    GameCore::Message::Handle m_onPeaceDeclaredHandle;
public:
    // XP2 declaration 0x23b7ce0
    // XP2 declaration 0x23b7d60
    virtual ~PlayerAtWarWithNeighbor();
    // XP2 declaration 0x23b7b80
    static const char * GetTypeName();
    // XP2 declaration 0x23b7b90
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b7ba0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b7d80
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b7ec0
    void OnWarStateChanged(const GameEffects::PlayerReference playerA, const GameEffects::PlayerReference playerB);
};

} // namespace GameEffects::Requirements
