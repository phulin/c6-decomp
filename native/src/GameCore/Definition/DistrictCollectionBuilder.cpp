#include "GameCore/Definition/DistrictCollectionBuilder.hpp"
#include "GameCore/Definition/District.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f51d0
const char * DistrictCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Districts";
}

// Linux XP2 RVA 0x21f51e0
const char * DistrictCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdjacentToLand, AdvisorType, AirSlots, AllowsHolyCity, Appeal, Aqueduct, CanAttack, "
           "CaptureRemovesBuildings, CaptureRemovesCityDefenses, CaptureRemovesDistrict, CitizenSlots, "
           "CityCenter, CityStrengthModifier, Coast, Cost, CostProgressionModel, CostProgressionParam1, "
           "Description, DistrictType, Entertainment, FreeEmbark, HitPoints, Housing, InternalOnly, Maintenance,"
           " MaxPerPlayer, MilitaryDomain, Name, NoAdjacentCity, OnePerCity, PlunderAmount, PlunderType, "
           "PrereqCivic, PrereqTech, RequiresPlacement, RequiresPopulation, TradeEmbark, TraitType, TravelTime, "
           "ZOC FROM Districts ORDER BY rowid";
}

} // namespace GameCore::Definition
