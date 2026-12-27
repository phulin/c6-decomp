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

class PlayerHasMostPromotionClass final : public GameEffects::Requirements::SimpleRequirement {
    GameEffects::ArgumentString m_promotionClass;
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;
    GameCore::Message::Handle m_OnUnitCreatedEventHandle;
    GameCore::Message::Handle m_OnUnitDestroyedEventHandle;
public:
    // XP2 declaration 0x2383df0
    // XP2 declaration 0x2383ec0
    virtual ~PlayerHasMostPromotionClass();
    // XP2 declaration 0x23837d0
    static const char * GetTypeName();
    // XP2 declaration 0x23837e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23837f0
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    // XP2 declaration 0x2383b20
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2383ee0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2384090
    void OnGameTurnStarted();
    // XP2 declaration 0x23840a0
    void OnUnitCreatedOrDestroyed(GameCore::Unit::Instance * unit);
    // XP2 declaration 0x23839b0
    bool CheckUnitCount(int & subjectCount, GameEffects::Requirements::PlayerInstancePtrVec & tiedPlayers) const;
};

} // namespace GameEffects::Requirements
