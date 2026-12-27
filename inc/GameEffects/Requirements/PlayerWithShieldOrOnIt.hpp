#pragma once

#include "Libraries.hpp"

namespace GameCore::Diplomacy::Deal { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/PlayerReference.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerWithShieldOrOnIt final : public GameEffects::Requirements::SimpleRequirement {
    int m_agreementValue;
    GameCore::Message::Handle m_OnDealEnactedHandle;
    GameCore::Message::Handle m_OnPlayerTurnStartHandle;
public:
    // XP2 declaration 0x23897a0
    // XP2 declaration 0x2389820
    virtual ~PlayerWithShieldOrOnIt();
    // XP2 declaration 0x23895c0
    static const char * GetTypeName();
    // XP2 declaration 0x23895d0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23895e0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2389840
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23898c0
    void OnDealEnacted(GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Instance & deal);
    // XP2 declaration 0x2389850
    void OnPlayerTurnStart(const GameEffects::PlayerReference & player);
};

} // namespace GameEffects::Requirements
