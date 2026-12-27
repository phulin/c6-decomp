#pragma once

#include "Libraries.hpp"

#include "GameCore/AI/DiplomaticThreat.hpp"
#include "GameCore/AI/DiplomaticTrust.hpp"
#include "Types/StaticArray.hpp"

namespace GameCore::AiDiplomatic::Reflection {

struct Variants1 {
    ::Types::StaticArray<int, 64> m_iDiplomaticStateIndex;
    ::Types::StaticArray<int, 64> m_iDiplomaticScore;
    ::Types::StaticArray<GameCore::AI::DiplomaticThreat, 64> m_iKnownThreat;
    ::Types::StaticArray<GameCore::AI::DiplomaticTrust, 64> m_iKnownTrust;
};

} // namespace GameCore::AiDiplomatic::Reflection
