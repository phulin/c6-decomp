#pragma once

#include "c6/requirements.hpp"

namespace c6::requirements {

class TeamHasAncientRivalsVictory : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2550f80
    TeamHasAncientRivalsVictory() = default;
    // Linux XP2 RVA 0x23922a0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_TEAM_HAS_ANCIENT_RIVALS_VICTORY"; }
private:
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::TeamHasAncientRivalsVictory
namespace GameEffects::Requirements {
class TeamHasAncientRivalsVictory : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2392d40
    // XP2 declaration 0x2392da0
    virtual ~TeamHasAncientRivalsVictory();  // virtual slot 0
    // XP2 declaration 0x23922b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23922c0
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;  // virtual slot 21
private:
    // XP2 declaration 0x2392c90
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x2392dc0
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x23932a0
    void OnGameTurnStarted();
    // No separate body
    void OnUnitCreatedOrDestroyed(GameCore::Unit::Instance *);
    // XP2 declaration 0x23928b0
    static int GetNumRevealedHexes(GameCore::Player::Instance * p);
    // XP2 declaration 0x23928c0
    static int GetNumTilesPillaged(const GameCore::Player::Instance * p);
    // XP2 declaration 0x23928d0
    static int GetNumCivicsCompleted(const GameCore::Player::Instance * p);
    // XP2 declaration 0x23928f0
    static int GetNumWonders(const GameCore::Player::Instance * p);
    // XP2 declaration 0x2393200
    static int GetScore(const GameCore::Player::Instance * p);
    // XP2 declaration 0x2393290
    static int GetPlayerID(const GameCore::Player::Instance * p);
    GameCore::Message::Handle m_OnGameTurnIncrementedEventHandle;  // offset 0x88
};
}
#endif // XP2 scaffold
