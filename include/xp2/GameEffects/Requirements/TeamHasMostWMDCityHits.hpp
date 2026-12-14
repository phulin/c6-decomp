#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class TeamHasMostWMDCityHits : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2395250
    static const char * GetTypeName();
    // XP2 declaration 0x2395260
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2395270
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
protected:
    // XP2 declaration 0x2395430
    bool CheckWMDHitCount(int & subjectHits, GameEffects::Requirements::TeamListPtrVec & tiedPlayers) const;
    // XP2 declaration 0x23955c0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2395780
    // XP2 declaration 0x2395800
    virtual ~TeamHasMostWMDCityHits();
protected:
    // XP2 declaration 0x2395820
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23959f0
    unsigned int CountTeamScore(const GameCore::Player::List * teamMembers) const;
    // XP2 declaration 0x2395a70
    GameCore::PlayerTypes FindLowestPlayerID(const GameCore::Player::List * teamMembers) const;
    // XP2 declaration 0x2395af0
    unsigned int CountTeamWMDHits(const GameCore::Player::List * teamMembers) const;
    // XP2 declaration 0x2395b70
    void OnGameTurnStarted();
    // XP2 declaration 0x2395b80
    void OnWMDDirectCityHitsChanged(const GameCore::Player::Instance * player);
public:
    // XP2 declaration 0x2554450
    TeamHasMostWMDCityHits();
private:
    GameEffects::ArgumentNumeric m_minHitsRequired;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnGameTurnIncrementedEventHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnWMDDirectCityHitsChangedEventHandle;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
