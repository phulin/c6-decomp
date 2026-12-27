#pragma once

#include "Libraries.hpp"

namespace GameCore::Definition { class Building_GreatWork; }
namespace GameCore::Player { class Instance; }

#include "FixedPointT.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/GreatWorkSlotTypes.hpp"
#include "GameCore/IDType.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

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
