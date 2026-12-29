#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Definition { class Building_GreatWork; }
namespace GameCore::Player { class Instance; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI {

struct GreatWorkBuildingInfo {
    GameCore::BuildingTypes BuildingType;
    GameCore::IDType CityId;
    GameCore::GreatWorkSlotTypes SlotType;
    uint Capacity;
    uint Index;
    bool ThemedByCreator;
    bool ThemedByEra;
    GameCore::FixedPoint NonUniqueYieldScore;
    GameCore::FixedPoint NonUniqueTourismScore;
    int ThemedYieldBonus;
    int ThemedTourismBonus;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > EmptySlots;
    // XP2 declaration 0x2054180
    GreatWorkBuildingInfo(GameCore::BuildingTypes building, GameCore::IDType cityId, uint index, const GameCore::Definition::Building_GreatWork * slotDef, const GameCore::Player::Instance * player);
};

} // namespace GameCore::AI
