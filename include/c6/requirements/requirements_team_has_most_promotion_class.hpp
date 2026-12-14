#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/requirements.hpp"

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

public:
    // XP2 declaration 0x2393b80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2393b90
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    // XP2 declaration 0x2393d50
    // DWARF: bool CheckUnitCount(int & subjectCount, GameEffects::Requirements::Victory::TeamListPtrVec & tiedTeams) const;
    bool CheckUnitCount(int & subjectCount, ::xp2::Type<"GameEffects::Requirements::Victory::TeamListPtrVec"> & tiedTeams) const;
    // XP2 declaration 0x2393ec0
    bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23941c0
    // XP2 declaration 0x2394290
    void Destruct();
    // XP2 declaration 0x23942b0
    GameEffects::RequirementState Test();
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
};

} // namespace c6::requirements
