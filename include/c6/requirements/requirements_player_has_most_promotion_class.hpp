#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/requirements.hpp"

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

public:
    // XP2 declaration 0x23837e0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23837f0
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    // XP2 declaration 0x23839b0
    bool CheckUnitCount(int & subjectCount, GameEffects::Requirements::PlayerInstancePtrVec & tiedPlayers) const;
    // XP2 declaration 0x2383b20
    bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2383df0
    // XP2 declaration 0x2383ec0
    void Destruct();
    // XP2 declaration 0x2383ee0
    GameEffects::RequirementState Test();
    // XP2 declaration 0x2384090
    void OnGameTurnStarted();
    // XP2 declaration 0x23840a0
    void OnUnitCreatedOrDestroyed(GameCore::Unit::Instance * unit);
};

} // namespace c6::requirements
