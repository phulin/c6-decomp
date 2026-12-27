#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerIsCloseToVictory final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnOwnerTurnStart;
public:
    // XP2 declaration 0x252d500
    PlayerIsCloseToVictory() = default;
    // XP2 declaration 0x2385f10
    // XP2 declaration 0x2385f70
    virtual ~PlayerIsCloseToVictory();
    // XP2 declaration 0x2386040
    static const char * GetTypeName();
    // XP2 declaration 0x2386050
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2385f90
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2386060
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23860d0
    void OnTurnStart(const GameEffects::PlayerReference a);
};

} // namespace GameEffects::Requirements
