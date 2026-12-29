#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }

#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::City {

struct SimpleScoring {
    const GameCore::Map::Plot::Instance * Plot;
    int NumFood;
    int NumDesiredYields;
    int NumOtherYields;
    // XP2 declaration 0x28710a0
    SimpleScoring();
    // XP2 declaration 0x286fb70
    GameCore::City::SimpleScoring operator+(const GameCore::City::SimpleScoring & rhs) const;
    // XP2 declaration 0x286fbb0
    bool operator>(const GameCore::City::SimpleScoring & rhs) const;
    // XP2 declaration 0x286fbd0
    void Initialize(const GameCore::Map::Plot::Instance * plot, const ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > & favoredYields, const ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > & disfavoredYields);
};

} // namespace GameCore::City
