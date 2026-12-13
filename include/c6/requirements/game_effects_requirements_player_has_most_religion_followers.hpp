#pragma once

#include "c6/requirements.hpp"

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
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasMostReligionFollowers
namespace GameEffects::Requirements {
class PlayerHasMostReligionFollowers : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23843d0
    // XP2 declaration 0x2384440
    virtual ~PlayerHasMostReligionFollowers();  // virtual slot 0
    // XP2 declaration 0x2384100
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2384110
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;  // virtual slot 21
private:
    // XP2 declaration 0x2384320
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x2384460
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x23844d0
    void OnGameTurnStarted();
    // No separate body
    void OnUnitCreatedOrDestroyed(GameCore::Unit::Instance *);
    // XP2 declaration 0x23841e0
    bool CheckFollowerCount(int & subjectCount, GameEffects::Requirements::PlayerInstancePtrVec & tiedPlayers) const;
    GameEffects::ArgumentString m_promotionClass;  // offset 0x88
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;  // offset 0xa0
};
}
#endif // XP2 scaffold
