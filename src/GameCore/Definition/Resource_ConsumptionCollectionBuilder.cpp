#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Resource_ConsumptionCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Resource_Consumption.hpp"
#include "GameCore/Player/Resources.hpp"
#include "au/GameCore/Definition/Resource_ConsumptionCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2215b20
GameCore::Definition::Resource_Consumption * Resource_ConsumptionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226c610
    auto* row = new Resource_Consumption();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAccumulate(query->GetBool(1));
    row->SetBaseExtractionRate(query->GetInt(2));
    row->SetCO2perkWh(query->GetInt(3));
    row->SetImprovedExtractionRate(query->GetInt(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetObsoleteTech(nullptr);
    } else {
        row->SetObsoleteTech(query->GetText(5));
    }
    row->SetPowerProvided(query->GetInt(6));
    row->SetResourceType(query->GetText(7));
    row->SetStockpileCap(query->GetInt(8));
    return row;
}





} // namespace GameCore::Definition
