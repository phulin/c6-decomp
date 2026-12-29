#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AiCityBuild::Reflection {

struct Variants1 {
    uint CityID;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > BuildUnitHashes;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > BuilderStartingIndices;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > BestImprovementSpots;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > BestImprovementHashes;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > BestImprovementScores;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > BuildRecommendationHashes;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > BuildRecommendationScores;
};

} // namespace GameCore::AiCityBuild::Reflection
