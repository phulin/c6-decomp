#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::PlayerGreatPeoplePoints::Reflection {

struct Variants1 {
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_axPointsTotal;
    ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > m_axPointsPerTurn;
    bool operator==(const GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 &) const;
};

} // namespace GameCore::PlayerGreatPeoplePoints::Reflection
