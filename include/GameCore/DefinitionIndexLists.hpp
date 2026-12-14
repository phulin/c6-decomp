#pragma once

#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IndexList.hpp"

namespace GameCore {

template<class T>
using GovernorIndexList = IndexList<T, Definition::GovernorCollection, &Definitions::GetGovernorDefinitions>;

template<class T>
using GovernorPromotionIndexList = IndexList<T, Definition::GovernorPromotionCollection, &Definitions::GetGovernorPromotionDefinitions>;

template<class T>
using PseudoYieldIndexList = IndexList<T, Definition::PseudoYieldCollection, &Definitions::GetPseudoYieldDefinitions>;

template<class T>
using TerrainIndexList = IndexList<T, Definition::TerrainCollection, &Definitions::GetTerrainDefinitions>;

} // namespace GameCore
