#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerHasHighestRankInAnyVictory final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;
public:
    // XP2 declaration 0x23bde00
    // XP2 declaration 0x23bde60
    virtual ~PlayerHasHighestRankInAnyVictory();
    // XP2 declaration 0x23bdd30
    static const char * GetTypeName();
    // XP2 declaration 0x23bdd40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23bdd50
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23bde80
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23be0f0
    void OnGameTurnIncremented();
};

} // namespace GameEffects::Requirements
