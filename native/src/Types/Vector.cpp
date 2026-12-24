#include "FixedPointT.inl"
#include "String/BasicT.inl"
#include "Types/Vector.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/PlotCoord.inl"
#include "GameCore/IndexList.inl"
#include "GameCore/AI/CityReligionAnalysis.hpp"
#include "GameCore/AI/CitySettleSiteEvaluation.hpp"
#include "GameCore/AI/EspionageCityAnalysis.hpp"
#include "GameCore/AI/EfficiencyInfoList.hpp"
#include "GameCore/AI/UnitEfficiencyInfo.hpp"
#include "GameCore/AI/PlotEvaluation.hpp"
#include "GameCore/AI/RegionEvaluator.hpp"
#include "GameCore/AI/RockBandAnalysis.hpp"
#include "GameCore/AI/SettleScoreInformation.hpp"
#include "GameCore/AI/Trade/CityTradeConnection.hpp"
#include "GameCore/Cache/AI/CityBuild.hpp"
#include "GameCore/Cache/Unit/MovementNode.hpp"
#include "GameCore/Game/GrievanceLogItem.hpp"
#include "GameCore/Map/Region/ContinentMarking.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Unit/MovementNode.hpp"
#include "GameCore/UnitTypes.hpp"

namespace Types {

template LinearAlloc::Default<1, 0>::Default();

using UIntVector = Vector<unsigned, LinearAlloc::Default<1, 0>>;
using FixedVector = Vector<FixedPointT<8>, LinearAlloc::Default<1, 0>>;
using ResourceVector = Vector<GameCore::ResourceTypes, LinearAlloc::Default<1, 0>>;

// Linux XP2 RVA 0x21c1260
template GameCore::AI::UnitEfficiencyInfo* GameCore::AI::EfficiencyInfoList::begin();

template bool& Vector<bool, LinearAlloc::Default<1, 0>>::operator[](size_t);
template UIntVector::Vector();
template UIntVector::Vector(const UIntVector&);
template UIntVector::~Vector();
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

// Linux XP2 RVA 0x203dab0
template void Vector<GameCore::AI::RockBandAnalysis, LinearAlloc::Default<1, 0>>::push_back(
    const GameCore::AI::RockBandAnalysis*, unsigned);

// Linux XP2 RVA 0x203df10
template void Vector<GameCore::Player::Operations::Request, LinearAlloc::Default<1, 0>>::push_back(
    const GameCore::Player::Operations::Request*, unsigned);

// Linux XP2 RVA 0x20b6470
template Vector<GameCore::AI::EspionageCityAnalysis, LinearAlloc::Default<1, 0>>&
Vector<GameCore::AI::EspionageCityAnalysis, LinearAlloc::Default<1, 0>>::operator=(Vector&&);

// Linux XP2 RVA 0x2706840
template void Vector<GameCore::AI::SettleScoreInformation, LinearAlloc::Default<1, 0>>::push_back(
    const GameCore::AI::SettleScoreInformation*, unsigned);

// Linux XP2 RVA 0x2134310
template void Vector<GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation,
                                                   GameCore::AI::PlotEvaluation>,
                     LinearAlloc::Default<1, 0>>::push_back(
    const GameCore::AI::RegionEvaluator<GameCore::AI::CitySettleSiteEvaluation, GameCore::AI::PlotEvaluation>*,
    unsigned);

// Linux XP2 RVA 0x21344a0
template void Vector<GameCore::AI::CitySettleSiteEvaluation, LinearAlloc::Default<1, 0>>::push_back(
    const GameCore::AI::CitySettleSiteEvaluation*, unsigned);

// Linux XP2 RVA 0x217ad00
template void Vector<GameCore::AI::CityReligionAnalysis, LinearAlloc::Default<1, 0>>::push_back(
    const GameCore::AI::CityReligionAnalysis*, unsigned);

// Linux XP2 RVA 0x2180e10
template unsigned Vector<GameCore::AI::CityReligionAnalysis, LinearAlloc::Default<1, 0>>::push_back();

// Linux XP2 RVA 0x26b0e00
template void Vector<GameCore::Unit::MovementNode, LinearAlloc::Default<1, 0>>::resize(size_t);

// Linux XP2 RVA 0x2807a50
template void Vector<GameCore::Cache::Unit::MovementNode, LinearAlloc::Default<1, 0>>::resize(size_t);

// Linux XP2 RVA 0x2d08e30
template unsigned Vector<GameCore::Map::Region::ContinentMarking, LinearAlloc::Default<1, 0>>::push_back();

// Linux XP2 RVA 0x27c8370
template void Vector<GameCore::Cache::AI::CityBuild::Values, LinearAlloc::Default<1, 0>>::push_back(
    const GameCore::Cache::AI::CityBuild::Values*, unsigned);

// Linux XP2 RVA 0x29888e0
template unsigned Vector<GameCore::Game::GrievanceLogItem, LinearAlloc::Default<1, 0>>::push_back(
    const GameCore::Game::GrievanceLogItem&);

} // namespace Types
