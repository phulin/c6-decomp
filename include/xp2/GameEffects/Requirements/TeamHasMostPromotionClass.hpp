#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class TeamHasMostPromotionClass : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2393b80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2393b90
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
protected:
    // XP2 declaration 0x2393d50
    // DWARF: bool CheckUnitCount(int & subjectCount, GameEffects::Requirements::Victory::TeamListPtrVec & tiedTeams) const;
    bool CheckUnitCount(int & subjectCount, xp2::Type<"GameEffects::Requirements::Victory::TeamListPtrVec"> & tiedTeams) const;
    // XP2 declaration 0x2393ec0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x23941c0
    // XP2 declaration 0x2394290
    virtual ~TeamHasMostPromotionClass();
protected:
    // XP2 declaration 0x23942b0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2394480
    unsigned int CountTeamScore(const GameCore::Player::List * teamMembers) const;
    // XP2 declaration 0x2394500
    GameCore::PlayerTypes FindLowestPlayerID(const GameCore::Player::List * teamMembers) const;
    // XP2 declaration 0x2394580
    unsigned int CountPromotionClass(const GameCore::Player::List * teamMembers) const;
    // XP2 declaration 0x2394600
    void OnGameTurnStarted();
    // XP2 declaration 0x2394610
    void OnUnitCreatedOrDestroyed(GameCore::Unit::Instance * unit);
private:
    GameEffects::ArgumentString m_promotionClass;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnGameTurnIncrementedEventHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitCreatedEventHandle;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitDestroyedEventHandle;  // 0xc0
    GameCore::TeamTypes m_team;  // 0xd0
};

} // namespace xp2::GameEffects::Requirements
