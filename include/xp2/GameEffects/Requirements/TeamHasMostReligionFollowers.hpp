#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class TeamHasMostReligionFollowers : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2394670
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2394680
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    // XP2 declaration 0x2394750
    // DWARF: bool CheckFollowerCount(int & subjectCount, GameEffects::Requirements::Victory::TeamListPtrVec & tiedTeams) const;
    bool CheckFollowerCount(int & subjectCount, xp2::Type<"GameEffects::Requirements::Victory::TeamListPtrVec"> & tiedTeams) const;
    // XP2 declaration 0x23947d0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2394880
    // XP2 declaration 0x23948f0
    virtual ~TeamHasMostReligionFollowers();
private:
    // XP2 declaration 0x2394910
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2394b90
    void OnGameTurnStarted();
    GameEffects::ArgumentString m_promotionClass;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnGameTurnIncrementedEventHandle;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
