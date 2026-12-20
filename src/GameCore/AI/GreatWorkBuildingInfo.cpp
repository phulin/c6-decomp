#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/AI/GreatWorkBuildingInfo.hpp"
#include "GameCore/Definition/Building_GreatWork.hpp"
#include "GameCore/Definition/GreatWorkSlotType.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GreatWorkScores.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x2054180
GreatWorkBuildingInfo::GreatWorkBuildingInfo(BuildingTypes building, IDType cityId, unsigned index,
        const Definition::Building_GreatWork* slotDef, const Player::Instance* player) {
    if (!slotDef) return;
    Index = index;
    BuildingType = building;
    CityId = cityId;
    Capacity = slotDef->GetNumSlots();
    const auto& rows = Definitions::GetGreatWorkSlotTypeDefinitions();
    SlotType = GreatWorkSlotTypes(Definition::Utility::NameToGreatWorkSlotType(slotDef->GetGreatWorkSlotTypeHash(), {
        rows.FindIndex("GREATWORKSLOT_ARTIFACT"), rows.FindIndex("GREATWORKSLOT_CATHEDRAL"),
        rows.FindIndex("GREATWORKSLOT_ART"), rows.FindIndex("GREATWORKSLOT_RELIC"),
        rows.FindIndex("GREATWORKSLOT_PALACE"), rows.FindIndex("GREATWORKSLOT_MUSIC"),
        rows.FindIndex("GREATWORKSLOT_PRODUCT"), rows.FindIndex("GREATWORKSLOT_HERO"),
        rows.FindIndex("GREATWORKSLOT_WRITING")}));
    ThemedByCreator = slotDef->IsThemingUniquePerson();
    ThemedByEra = slotDef->IsThemingSameEras();
    NonUniqueYieldScore = ValueManager::NormalizeYields(FixedPoint{slotDef->GetNonUniquePersonYield()}, YieldTypes{4}, player);
    NonUniqueTourismScore = GreatWorkScores::tourism(slotDef->GetNonUniquePersonTourism(), player);
    ThemedYieldBonus = slotDef->GetThemingYieldMultiplier();
    ThemedTourismBonus = slotDef->GetThemingTourismMultiplier();
}

// Linux XP2 RVA 0x205a230
GreatWorkBuildingInfo::~GreatWorkBuildingInfo() = default;

// Linux XP2 RVA 0x205a450
GreatWorkBuildingInfo::GreatWorkBuildingInfo(GreatWorkBuildingInfo&&) = default;

} // namespace GameCore::AI
