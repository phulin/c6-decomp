#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/WarTypes.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerAttackedContinent final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnWarDeclaredHandle;
public:
    // XP2 declaration 0x23b7fe0
    // XP2 declaration 0x23b8040
    virtual ~PlayerAttackedContinent();
    // XP2 declaration 0x23b7f10
    static const char * GetTypeName();
    // XP2 declaration 0x23b7f20
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b7f30
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b8060
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b81d0
    void OnWarDeclared(const GameEffects::PlayerReference & a, const GameEffects::PlayerReference & b, GameCore::WarTypes warType);
    void OnPeaceDeclared(const GameEffects::PlayerReference &, const GameEffects::PlayerReference &);
};

} // namespace GameEffects::Requirements
