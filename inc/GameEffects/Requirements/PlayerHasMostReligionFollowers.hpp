#pragma once

#include "Libraries.hpp"

namespace GameCore::Unit { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/ArgumentString.hpp"
#include "GameEffects/LocalizedString.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/PlayerInstancePtrVec.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerHasMostReligionFollowers final : public GameEffects::Requirements::SimpleRequirement {
    GameEffects::ArgumentString m_promotionClass;
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;
public:
    // XP2 declaration 0x23843d0
    // XP2 declaration 0x2384440
    virtual ~PlayerHasMostReligionFollowers();
    // XP2 declaration 0x23840f0
    static const char * GetTypeName();
    // XP2 declaration 0x2384100
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2384110
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    // XP2 declaration 0x2384320
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2384460
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23844d0
    void OnGameTurnStarted();
    void OnUnitCreatedOrDestroyed(GameCore::Unit::Instance *);
    // XP2 declaration 0x23841e0
    bool CheckFollowerCount(int & subjectCount, GameEffects::Requirements::PlayerInstancePtrVec & tiedPlayers) const;
};

} // namespace GameEffects::Requirements
