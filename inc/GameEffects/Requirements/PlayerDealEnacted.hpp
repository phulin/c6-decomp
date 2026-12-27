#pragma once

#include "Libraries.hpp"

namespace GameCore::Diplomacy::Deal { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerDealEnacted final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnPlayerTurnStartHandle;
public:
    // XP2 declaration 0x237d1a0
    // XP2 declaration 0x237d200
    virtual ~PlayerDealEnacted();
    // XP2 declaration 0x237d0d0
    static const char * GetTypeName();
    // XP2 declaration 0x237d0e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237d0f0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237d220
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x237d230
    void OnDealEnacted(GameCore::PlayerTypes a, GameCore::PlayerTypes b, const GameCore::Diplomacy::Deal::Instance & deal);
};

} // namespace GameEffects::Requirements
