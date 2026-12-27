#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/ArgumentString.hpp"
#include "GameEffects/LocalizedString.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameEffects/Requirements/Victory/TeamListPtrVec.hpp"

namespace GameEffects::Requirements {

class TeamHasMostReligionFollowers final : public GameEffects::Requirements::SimpleRequirement {
    GameEffects::ArgumentString m_promotionClass;
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;
public:
    // XP2 declaration 0x2394880
    // XP2 declaration 0x23948f0
    virtual ~TeamHasMostReligionFollowers();
    // XP2 declaration 0x2394660
    static const char * GetTypeName();
    // XP2 declaration 0x2394670
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2394680
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    // XP2 declaration 0x23947d0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2394910
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2394b90
    void OnGameTurnStarted();
    void OnUnitCreatedOrDestroyed(GameCore::Unit::Instance *);
    // XP2 declaration 0x2394750
    bool CheckFollowerCount(int & subjectCount, GameEffects::Requirements::Victory::TeamListPtrVec & tiedTeams) const;
};

} // namespace GameEffects::Requirements
