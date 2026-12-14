#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class TeamHasAncientRivalsVictory : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23922b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23922c0
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    // XP2 declaration 0x23928b0
    static int GetNumRevealedHexes(GameCore::Player::Instance * p);
    // XP2 declaration 0x23928c0
    static int GetNumTilesPillaged(const GameCore::Player::Instance * p);
    // XP2 declaration 0x23928d0
    static int GetNumCivicsCompleted(const GameCore::Player::Instance * p);
    // XP2 declaration 0x23928f0
    static int GetNumWonders(const GameCore::Player::Instance * p);
    // XP2 declaration 0x2392c90
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2392d40
    // XP2 declaration 0x2392da0
    virtual ~TeamHasAncientRivalsVictory();
private:
    // XP2 declaration 0x2392dc0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2393200
    static int GetScore(const GameCore::Player::Instance * p);
    // XP2 declaration 0x2393290
    static int GetPlayerID(const GameCore::Player::Instance * p);
    // XP2 declaration 0x23932a0
    void OnGameTurnStarted();
    xp2::Type<"GameCore::Message::Handle"> m_OnGameTurnIncrementedEventHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
