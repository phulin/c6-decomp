#pragma once

#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IndexList.hpp"

#include "FixedPointT.hpp"
#include "Types/Vector.hpp"

namespace GameCore {

template<>
struct IndexListStorage<FixedPointT<8>, Definition::YieldCollection> {
    using type = ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>;
};

template<class T>
using YieldIndexList = IndexList<T, Definition::YieldCollection, &Definitions::GetYieldDefinitions>;

} // namespace GameCore
