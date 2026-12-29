#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_Array.h"

namespace GameCore::AiDiplomatic::Reflection {

struct Variants1 {
    ::Types::StaticArray<int, 64> m_iDiplomaticStateIndex;
    ::Types::StaticArray<int, 64> m_iDiplomaticScore;
    ::Types::StaticArray<GameCore::AI::DiplomaticThreat, 64> m_iKnownThreat;
    ::Types::StaticArray<GameCore::AI::DiplomaticTrust, 64> m_iKnownTrust;
};

} // namespace GameCore::AiDiplomatic::Reflection
