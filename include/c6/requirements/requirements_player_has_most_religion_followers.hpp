#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class PlayerHasMostReligionFollowers : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2527a30
    PlayerHasMostReligionFollowers() = default;
    // Linux XP2 RVA 0x23840f0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_MOST_RELIGION_FOLLOWERS"; }
private:
    std::string m_promotionClass{};
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};

public:
    // XP2 declaration 0x2384100
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2384110
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    // XP2 declaration 0x23841e0
    bool CheckFollowerCount(int & subjectCount, GameEffects::Requirements::PlayerInstancePtrVec & tiedPlayers) const;
    // XP2 declaration 0x2384320
    bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23843d0
    // XP2 declaration 0x2384440
    void Destruct();
    // XP2 declaration 0x2384460
    GameEffects::RequirementState Test();
    // XP2 declaration 0x23844d0
    void OnGameTurnStarted();
};

} // namespace c6::requirements
