#pragma once

#include "c6/requirements.hpp"

namespace c6::requirements {

class TeamHasMostPromotionClass : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2552710
    TeamHasMostPromotionClass() = default;
    // Linux XP2 RVA 0x2393b70
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_TEAM_HAS_MOST_PROMOTION_CLASS"; }
private:
    std::string m_promotionClass{};
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};
    Unsubscribe m_OnUnitCreatedEventHandle{};
    Unsubscribe m_OnUnitDestroyedEventHandle{};
    std::int32_t m_team{};
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::TeamHasMostPromotionClass
namespace GameEffects::Requirements {
class TeamHasMostPromotionClass : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23941c0
    // XP2 declaration 0x2394290
    virtual ~TeamHasMostPromotionClass();  // virtual slot 0
    // XP2 declaration 0x2393b80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2393b90
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;  // virtual slot 21
protected:
    // XP2 declaration 0x2393ec0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x23942b0
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x2394600
    void OnGameTurnStarted();
    // XP2 declaration 0x2394610
    void OnUnitCreatedOrDestroyed(GameCore::Unit::Instance * unit);
    // XP2 declaration 0x2393d50
    bool CheckUnitCount(int & subjectCount, GameEffects::Requirements::Victory::TeamListPtrVec & tiedTeams) const;
    // XP2 declaration 0x2394580
    uint CountPromotionClass(const GameCore::Player::List * teamMembers) const;
    // XP2 declaration 0x2394480
    uint CountTeamScore(const GameCore::Player::List * teamMembers) const;
    // XP2 declaration 0x2394500
    GameCore::PlayerTypes FindLowestPlayerID(const GameCore::Player::List * teamMembers) const;
    GameEffects::ArgumentString m_promotionClass;  // offset 0x88
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;  // offset 0xa0
    GameCore::Message::Handle m_OnUnitCreatedEventHandle;  // offset 0xb0
    GameCore::Message::Handle m_OnUnitDestroyedEventHandle;  // offset 0xc0
    GameCore::TeamTypes m_team;  // offset 0xd0
};
}
#endif // XP2 scaffold
