#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class Denounced final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnPlayerDenouncedHandle;
    GameCore::Message::Handle m_OnPlayerDenounceEndedHandle;
public:
    // XP2 declaration 0x2379160
    // XP2 declaration 0x23791e0
    virtual ~Denounced();
    // XP2 declaration 0x2379010
    static const char * GetTypeName();
    // XP2 declaration 0x2379020
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2379030
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2379200
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2379290
    void OnPlayerDenounced(const GameEffects::PlayerReference & denouncer, const GameEffects::PlayerReference & denouncee);
    // XP2 declaration 0x23792e0
    void OnPlayerDenounceEnded(const GameEffects::PlayerReference & denouncer, const GameEffects::PlayerReference & denouncee);
};

} // namespace GameEffects::Requirements
