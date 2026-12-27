#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/YieldTypes.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerYieldLead final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::YieldTypes m_YieldType;
    int m_MinimumDelta;
    float m_YieldRatio;
    GameCore::Message::Handle m_OnPlayerTurnStartHandle;
public:
    // XP2 declaration 0x2389c10
    // XP2 declaration 0x2389c70
    virtual ~PlayerYieldLead();
    // XP2 declaration 0x2389a30
    static const char * GetTypeName();
    // XP2 declaration 0x2389a40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2389a50
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2389c90
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2389e10
    void OnTurnStart(const GameCore::Player::Instance * player);
};

} // namespace GameEffects::Requirements
