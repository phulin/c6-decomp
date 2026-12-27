#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/LeaderTypes.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerIsSuzerainOfX final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnPlayerGaveInfluenceTokenEventHandle;
    GameCore::Message::Handle m_OnPlayerTurnStartHandle;
    GameCore::LeaderTypes m_eLeaderType;
public:
    // XP2 declaration 0x2386de0
    // XP2 declaration 0x2386e50
    virtual ~PlayerIsSuzerainOfX();
    // XP2 declaration 0x2386cb0
    static const char * GetTypeName();
    // XP2 declaration 0x2386cc0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2386cd0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2386e70
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2386fa0
    void OnPlayerGaveInfluenceToken(const GameEffects::PlayerReference & givingPlayer, const GameEffects::PlayerReference & recipientPlayer);
};

} // namespace GameEffects::Requirements
