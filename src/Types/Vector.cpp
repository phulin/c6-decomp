#include "FixedPointT.inl"
#include "Types/Vector.inl"
#include "Types/VectorInt.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/AI/CityReligionAnalysis.hpp"
#include "GameCore/AI/EspionageCityAnalysis.hpp"
#include "GameCore/AI/EfficiencyInfoList.hpp"
#include "GameCore/AI/UnitEfficiencyInfo.hpp"
#include "GameCore/AI/Trade/CityTradeConnection.hpp"
#include "GameCore/Cache/Unit/MovementNode.hpp"
#include "GameCore/Map/Region/ContinentMarking.hpp"
#include "GameCore/UnitTypes.hpp"
#include "au/Types/Vector.cpp.h"

namespace Types {

template LinearAlloc::Default<1, 0>::Default();

using FixedVector = Vector<FixedPointT<8>, LinearAlloc::Default<1, 0>>;
using ResourceVector = Vector<GameCore::ResourceTypes, LinearAlloc::Default<1, 0>>;

// Linux XP2 RVA 0x21c1260
template GameCore::AI::UnitEfficiencyInfo* GameCore::AI::EfficiencyInfoList::begin();

template FixedVector::Vector(const FixedVector&);
template FixedVector::~Vector();
template const FixedPointT<8>& FixedVector::operator[](size_t) const;
template GameCore::PlotCoord* Vector<GameCore::PlotCoord, LinearAlloc::Default<1, 0>>::begin();
template ResourceVector::Vector();
template ResourceVector::~Vector();
template Vector<GameCore::Player::ComponentID, LinearAlloc::Default<1, 0>>::~Vector();

template const GameCore::UnitTypes& Vector<GameCore::UnitTypes, LinearAlloc::Default<1, 0>>::operator[](size_t) const;
template const bool& Vector<bool, LinearAlloc::Default<1, 0>>::operator[](size_t) const;

// Linux XP2 RVA 0x1ff1ef0
template void Vector<GameCore::AI::Trade::CityTradeConnection, LinearAlloc::Default<1, 0>>::push_back(
    const GameCore::AI::Trade::CityTradeConnection*, unsigned);

// Linux XP2 RVA 0x20b6470
template Vector<GameCore::AI::EspionageCityAnalysis, LinearAlloc::Default<1, 0>>&
Vector<GameCore::AI::EspionageCityAnalysis, LinearAlloc::Default<1, 0>>::operator=(Vector&&);

// Linux XP2 RVA 0x2180e10
template unsigned Vector<GameCore::AI::CityReligionAnalysis, LinearAlloc::Default<1, 0>>::push_back();

// Linux XP2 RVA 0x2807a50
template void Vector<GameCore::Cache::Unit::MovementNode, LinearAlloc::Default<1, 0>>::resize(size_t);

// Linux XP2 RVA 0x2d08e30
template unsigned Vector<GameCore::Map::Region::ContinentMarking, LinearAlloc::Default<1, 0>>::push_back();

} // namespace Types
