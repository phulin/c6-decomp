#pragma once

#include "Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerHasGivenInfluenceTokens final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnPlayerGaveInfluenceTokenEventHandle;
    int m_MinimumTokens;
public:
    // XP2 declaration 0x23bd3c0
    // XP2 declaration 0x23bd420
    virtual ~PlayerHasGivenInfluenceTokens();
    // XP2 declaration 0x23bd270
    static const char * GetTypeName();
    // XP2 declaration 0x23bd280
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23bd290
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23bd440
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23bd4e0
    void OnPlayerGaveInfluenceToken(const GameEffects::PlayerReference & givingPlayer, const GameEffects::PlayerReference & recipientPlayer);
};

} // namespace GameEffects::Requirements
