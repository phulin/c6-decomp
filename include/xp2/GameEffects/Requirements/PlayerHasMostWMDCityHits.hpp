#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasMostWMDCityHits : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23844e0
    static const char * GetTypeName();
    // XP2 declaration 0x23844f0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2384500
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    // XP2 declaration 0x23846e0
    bool CheckWMDHitCount(int & subjectHits, GameEffects::Requirements::PlayerInstancePtrVec & tiedPlayers) const;
    // XP2 declaration 0x2384820
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x23849e0
    // XP2 declaration 0x2384a60
    virtual ~PlayerHasMostWMDCityHits();
private:
    // XP2 declaration 0x2384a80
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2384c60
    void OnGameTurnStarted();
    // XP2 declaration 0x2384c70
    void OnWMDDirectCityHitsChanged(const GameCore::Player::Instance * player);
public:
    // XP2 declaration 0x2528260
    PlayerHasMostWMDCityHits();
private:
    GameEffects::ArgumentNumeric m_minHitsRequired;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnGameTurnIncrementedEventHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnWMDDirectCityHitsChangedEventHandle;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
