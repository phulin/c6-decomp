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

class PlayerIsSuzerainXType final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnPlayerGaveInfluenceTokenEventHandle;
    GameCore::Message::Handle m_OnPlayerTurnStartHandle;
    GameCore::LeaderTypes m_eLeaderType;
    int m_iAmount;
public:
    // XP2 declaration 0x23c0c90
    // XP2 declaration 0x23c0d00
    virtual ~PlayerIsSuzerainXType();
    // XP2 declaration 0x23c0b00
    static const char * GetTypeName();
    // XP2 declaration 0x23c0b10
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c0b20
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c0d20
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23c0e50
    void OnPlayerGaveInfluenceToken(const GameEffects::PlayerReference & givingPlayer, const GameEffects::PlayerReference & recipientPlayer);
};

} // namespace GameEffects::Requirements
