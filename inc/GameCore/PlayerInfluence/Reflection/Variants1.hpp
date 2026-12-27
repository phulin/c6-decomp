#pragma once

#include "Libraries.hpp"

#include "FixedPointT.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "Types/StaticArray.hpp"

namespace GameCore::PlayerInfluence::Reflection {

struct Variants1 {
    bool m_bCanGiveInfluence;
    bool m_bCanReceiveInfluence;
    GameCore::FixedPoint m_xPointsEarned;
    GameCore::FixedPoint m_xPointsPerTurn;
    int m_iPointsThreshold;
    int m_iTokensPerThreshold;
    int m_iTokensToGive;
    GameCore::PlayerTypes m_eSuzerainPlayer;
    bool m_bIsSuzerainUniqueBonusDisabled;
    int m_iMostTokensReceived;
    int m_iLevyTurnCounter;
    int m_iLevyTurnLimit;
    ::Types::StaticArray<int, 64> m_aiTokensReceived;
    ::Types::StaticArray<bool, 64> m_abCanGiveInfluenceToPlayer;
    bool operator==(const GameCore::PlayerInfluence::Reflection::Variants1 &) const;
};

} // namespace GameCore::PlayerInfluence::Reflection
