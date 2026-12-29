#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::AI { struct SettleScoreInformation; }

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AiGrandStrategic::Reflection {

struct Variants1 {
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > BestSettlingSpots;
    ::Types::Vector<GameCore::AI::SettleScoreInformation, ::Types::LinearAlloc::Default<1, 0> > BestSettlingScores;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > BestTechsToResearch;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > BestTechScores;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > BestCivicsToResearch;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > BestCivicsScores;
};

} // namespace GameCore::AiGrandStrategic::Reflection
