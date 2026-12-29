#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Array.h"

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
