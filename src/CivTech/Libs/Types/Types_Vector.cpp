#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/src/Types/VectorInt.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/ContinentMarking.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/CityReligionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/CityTradeConnection.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitEfficiencyInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.parts/MovementNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/ContinentMarking.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/ResultNode.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"

namespace Types {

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
