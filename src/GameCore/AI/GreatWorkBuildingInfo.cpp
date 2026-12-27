#include "FixedPointT.inl"
#include "Types/VectorLifetime.inl"
#include "GameCore/AI/GreatWorkBuildingInfo.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/Building_GreatWork.inl"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/PseudoYieldTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "au/GameCore/AI/GreatWorkBuildingInfo.cpp.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_TOURISM;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2054180
GreatWorkBuildingInfo::GreatWorkBuildingInfo(GameCore::BuildingTypes building, GameCore::IDType cityId,
                                             uint index,
                                             const GameCore::Definition::Building_GreatWork * slotDef,
                                             const GameCore::Player::Instance * player) {
    if (!slotDef) return;

    Index = index;
    BuildingType = building;
    CityId = cityId;
    Capacity = slotDef->GetNumSlots();
    SlotType = GameCore::Definition::Utility::NameToGreatWorkSlotType(slotDef->GetGreatWorkSlotTypeHash());
    ThemedByCreator = slotDef->IsThemingUniquePerson();
    ThemedByEra = slotDef->IsThemingSameEras();
    NonUniqueYieldScore = ValueManager::NormalizeYields(
        GameCore::FixedPoint{slotDef->GetNonUniquePersonYield()}, static_cast<GameCore::YieldTypes>(4), player);
    NonUniqueTourismScore = ValueManager::NormalizePseudoYields(
        GameCore::FixedPoint{slotDef->GetNonUniquePersonTourism()}, GameCore::PSEUDOYIELD_TOURISM, player,
        static_cast<GameCore::PlayerTypes>(-1));
    ThemedYieldBonus = slotDef->GetThemingYieldMultiplier();
    ThemedTourismBonus = slotDef->GetThemingTourismMultiplier();
}

} // namespace GameCore::AI
