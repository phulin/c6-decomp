#pragma once

#include "XP2/Types.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI {

class GreatWorkBuildingInfo {
public:
    // XP2 declaration 0x2054180
    GreatWorkBuildingInfo(GameCore::BuildingTypes building, GameCore::IDType cityId, unsigned int index, const GameCore::Definition::Building_GreatWork * slotDef, const GameCore::Player::Instance * player);
    // XP2 declaration 0x205a230
    ~GreatWorkBuildingInfo();
    // XP2 declaration 0x205a450
    GreatWorkBuildingInfo(GameCore::AI::GreatWorkBuildingInfo &&);
private:
    friend class CultureAi_GreatWorks;
    GameCore::BuildingTypes BuildingType;  // 0x0
    GameCore::IDType CityId;  // 0x4
    GameCore::GreatWorkSlotTypes SlotType;  // 0x8
    unsigned int Capacity;  // 0xc
    unsigned int Index;  // 0x10
    bool ThemedByCreator;  // 0x14
    bool ThemedByEra;  // 0x15
    GameCore::FixedPoint NonUniqueYieldScore;  // 0x18
    GameCore::FixedPoint NonUniqueTourismScore;  // 0x1c
    int ThemedYieldBonus;  // 0x20
    int ThemedTourismBonus;  // 0x24
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> EmptySlots;  // 0x28
};

} // namespace GameCore::AI
