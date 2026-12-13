#pragma once

#include "c6/requirements.hpp"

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
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::TeamHasMostReligionFollowers
namespace GameEffects::Requirements {
class TeamHasMostReligionFollowers : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2394880
    // XP2 declaration 0x23948f0
    virtual ~TeamHasMostReligionFollowers();  // virtual slot 0
    // XP2 declaration 0x2394670
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2394680
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;  // virtual slot 21
private:
    // XP2 declaration 0x23947d0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x2394910
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x2394b90
    void OnGameTurnStarted();
    // No separate body
    void OnUnitCreatedOrDestroyed(GameCore::Unit::Instance *);
    // XP2 declaration 0x2394750
    bool CheckFollowerCount(int & subjectCount, GameEffects::Requirements::Victory::TeamListPtrVec & tiedTeams) const;
    GameEffects::ArgumentString m_promotionClass;  // offset 0x88
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;  // offset 0xa0
};
}
#endif // XP2 scaffold
