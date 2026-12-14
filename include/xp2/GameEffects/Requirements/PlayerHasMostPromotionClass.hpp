#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasMostPromotionClass : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23837e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23837f0
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    // XP2 declaration 0x23839b0
    bool CheckUnitCount(int & subjectCount, GameEffects::Requirements::PlayerInstancePtrVec & tiedPlayers) const;
    // XP2 declaration 0x2383b20
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2383df0
    // XP2 declaration 0x2383ec0
    virtual ~PlayerHasMostPromotionClass();
private:
    // XP2 declaration 0x2383ee0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2384090
    void OnGameTurnStarted();
    // XP2 declaration 0x23840a0
    void OnUnitCreatedOrDestroyed(GameCore::Unit::Instance * unit);
    GameEffects::ArgumentString m_promotionClass;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnGameTurnIncrementedEventHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitCreatedEventHandle;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_OnUnitDestroyedEventHandle;  // 0xc0
};

} // namespace xp2::GameEffects::Requirements
