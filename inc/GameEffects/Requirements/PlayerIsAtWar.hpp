#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerIsAtWar final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnWarDeclaredHandle;
    GameCore::Message::Handle m_OnPeaceDeclaredHandle;
    GameCore::PlayerTypes m_Player;
public:
    // XP2 declaration 0x23bf1a0
    // XP2 declaration 0x23bf220
    virtual ~PlayerIsAtWar();
    // XP2 declaration 0x23bf000
    static const char * GetTypeName();
    // XP2 declaration 0x23bf010
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23bf020
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23bf240
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23bf270
    void OnWar(const GameEffects::PlayerReference & a, const GameEffects::PlayerReference & b);
};

} // namespace GameEffects::Requirements
