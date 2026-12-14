#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class TeamHasMostReligionFollowers : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2553410
    TeamHasMostReligionFollowers() = default;
    // Linux XP2 RVA 0x2394660
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_TEAM_HAS_MOST_RELIGION_FOLLOWERS"; }
private:
    std::string m_promotionClass{};
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};

public:
    // XP2 declaration 0x2394670
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2394680
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    // XP2 declaration 0x2394750
    // DWARF: bool CheckFollowerCount(int & subjectCount, GameEffects::Requirements::Victory::TeamListPtrVec & tiedTeams) const;
    bool CheckFollowerCount(int & subjectCount, ::xp2::Type<"GameEffects::Requirements::Victory::TeamListPtrVec"> & tiedTeams) const;
    // XP2 declaration 0x23947d0
    bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2394880
    // XP2 declaration 0x23948f0
    void Destruct();
    // XP2 declaration 0x2394910
    GameEffects::RequirementState Test();
    // XP2 declaration 0x2394b90
    void OnGameTurnStarted();
};

} // namespace c6::requirements
