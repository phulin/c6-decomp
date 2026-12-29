#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Player {

class Scoring {
    static const int GAME_PLAYER_SCORE = 1919403105;
    const GameCore::Player::Instance * m_pPlayer;
    int m_iLastTurnCalculated;
    int m_iCachedScore;
public:
    // XP2 declaration 0x2b7bdd0
    Scoring(const GameCore::Player::Instance * player);
    // XP2 declaration 0x2b7bf00
    ~Scoring();
    // XP2 declaration 0x2b7bf10
    int CalculateScore(bool bForceUpdates);
    // XP2 declaration 0x2b7c1d0
    int GetScore() const;
    // XP2 declaration 0x2b7c0f0
    int GetCategoryScore(const GameCore::Definition::ScoringCategoryReference & kCategory) const;
    // XP2 declaration 0x2b7c260
    int GetRawScore(const GameCore::Definition::ScoringLineItemReference & kLineItem) const;
};

} // namespace GameCore::Player
