#pragma once

#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IndexList.hpp"

namespace GameCore {

template<class T>
using YieldIndexList = IndexList<T, Definition::YieldCollection, &Definitions::GetYieldDefinitions>;

} // namespace GameCore
