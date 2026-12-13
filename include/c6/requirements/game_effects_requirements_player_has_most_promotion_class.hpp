#pragma once

#include "c6/requirements.hpp"

namespace c6::requirements {

class PlayerHasMostPromotionClass : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2526dc0
    PlayerHasMostPromotionClass() = default;
    // Linux XP2 RVA 0x23837d0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_MOST_PROMOTION_CLASS"; }
private:
    std::string m_promotionClass{};
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};
    Unsubscribe m_OnUnitCreatedEventHandle{};
    Unsubscribe m_OnUnitDestroyedEventHandle{};
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasMostPromotionClass
namespace GameEffects::Requirements {
class PlayerHasMostPromotionClass : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2383df0
    // XP2 declaration 0x2383ec0
    virtual ~PlayerHasMostPromotionClass();  // virtual slot 0
    // XP2 declaration 0x23837e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23837f0
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;  // virtual slot 21
private:
    // XP2 declaration 0x2383b20
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x2383ee0
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x2384090
    void OnGameTurnStarted();
    // XP2 declaration 0x23840a0
    void OnUnitCreatedOrDestroyed(GameCore::Unit::Instance * unit);
    // XP2 declaration 0x23839b0
    bool CheckUnitCount(int & subjectCount, GameEffects::Requirements::PlayerInstancePtrVec & tiedPlayers) const;
    GameEffects::ArgumentString m_promotionClass;  // offset 0x88
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;  // offset 0xa0
    GameCore::Message::Handle m_OnUnitCreatedEventHandle;  // offset 0xb0
    GameCore::Message::Handle m_OnUnitDestroyedEventHandle;  // offset 0xc0
};
}
#endif // XP2 scaffold
