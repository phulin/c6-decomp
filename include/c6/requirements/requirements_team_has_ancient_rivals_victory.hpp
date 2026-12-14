#pragma once

#include "xp2/types.hpp"

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

class TeamHasAncientRivalsVictory : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2550f80
    TeamHasAncientRivalsVictory() = default;
    // Linux XP2 RVA 0x23922a0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_TEAM_HAS_ANCIENT_RIVALS_VICTORY"; }
private:
    Unsubscribe m_OnGameTurnIncrementedEventHandle{};

public:
    // XP2 declaration 0x23922b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23922c0
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    // XP2 declaration 0x23928b0
    static int GetNumRevealedHexes(GameCore::Player::Instance * p);
    // XP2 declaration 0x23928c0
    static int GetNumTilesPillaged(const GameCore::Player::Instance * p);
    // XP2 declaration 0x23928d0
    static int GetNumCivicsCompleted(const GameCore::Player::Instance * p);
    // XP2 declaration 0x23928f0
    static int GetNumWonders(const GameCore::Player::Instance * p);
    // XP2 declaration 0x2392c90
    bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2392d40
    // XP2 declaration 0x2392da0
    void Destruct();
    // XP2 declaration 0x2392dc0
    GameEffects::RequirementState Test();
    // XP2 declaration 0x2393200
    static int GetScore(const GameCore::Player::Instance * p);
    // XP2 declaration 0x2393290
    static int GetPlayerID(const GameCore::Player::Instance * p);
    // XP2 declaration 0x23932a0
    void OnGameTurnStarted();
};

} // namespace c6::requirements
