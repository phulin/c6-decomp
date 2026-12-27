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

class PlayerIsSuzerain final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnPlayerGaveInfluenceTokenEventHandle;
    GameCore::Message::Handle m_OnAllianceStartedHandle;
    GameCore::Message::Handle m_OnAllianceEndedHandle;
    GameCore::Message::Handle m_OnAllianceLeveledHandle;
    int m_MinimumTokens;
public:
    // XP2 declaration 0x23c0870
    // XP2 declaration 0x23c0940
    virtual ~PlayerIsSuzerain();
    // XP2 declaration 0x23c0610
    static const char * GetTypeName();
    // XP2 declaration 0x23c0620
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c0630
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c0960
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23c0a50
    void OnPlayerGaveInfluenceToken(const GameEffects::PlayerReference & givingPlayer, const GameEffects::PlayerReference & recipientPlayer);
    // XP2 declaration 0x23c0aa0
    void OnAllianceChanged(const GameCore::PlayerTypes a, const GameCore::PlayerTypes b);
};

} // namespace GameEffects::Requirements
