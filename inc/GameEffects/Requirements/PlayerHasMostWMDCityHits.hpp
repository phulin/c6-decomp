#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Message/Handle.hpp"
#include "GameEffects/ArgumentNumeric.hpp"
#include "GameEffects/LocalizedString.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/PlayerInstancePtrVec.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerHasMostWMDCityHits final : public GameEffects::Requirements::SimpleRequirement {
    GameEffects::ArgumentNumeric m_minHitsRequired;
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;
    GameCore::Message::Handle m_OnWMDDirectCityHitsChangedEventHandle;
public:
    // XP2 declaration 0x23849e0
    // XP2 declaration 0x2384a60
    virtual ~PlayerHasMostWMDCityHits();
    // XP2 declaration 0x23844e0
    static const char * GetTypeName();
    // XP2 declaration 0x23844f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2384500
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    // XP2 declaration 0x2384820
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2384a80
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2384c60
    void OnGameTurnStarted();
    // XP2 declaration 0x2384c70
    void OnWMDDirectCityHitsChanged(const GameCore::Player::Instance * player);
    // XP2 declaration 0x23846e0
    bool CheckWMDHitCount(int & subjectHits, GameEffects::Requirements::PlayerInstancePtrVec & tiedPlayers) const;
};

} // namespace GameEffects::Requirements
