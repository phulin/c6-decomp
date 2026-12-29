#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_Victory_Helpers.h"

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
