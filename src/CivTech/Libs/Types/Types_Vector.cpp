#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "CivTech/Libs/Types/Types_Vector.h"

// (conversion instantiation removed)
template unsigned Types::Vector<int, Types::LinearAlloc::Default<1, 0>>::size() const;
template int& Types::Vector<int, Types::LinearAlloc::Default<1, 0>>::operator[](size_t);

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"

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

} // namespace Types
