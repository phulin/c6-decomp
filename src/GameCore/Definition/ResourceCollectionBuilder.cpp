#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/ResourceCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Resource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22152e0
GameCore::Definition::Resource * ResourceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226b500
    auto* row = new Resource();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAdjacentToLand(query->GetBool(1));
    row->SetIsClumped(query->GetBool(2));
    row->SetFrequency(query->GetInt(3));
    row->SetHappiness(query->GetInt(4));
    row->SetIsLakeEligible(query->GetBool(5));
    row->SetName(query->GetText(6));
    row->SetIsNoRiver(query->GetBool(7));
    row->SetPeakEra(query->GetText(8));
    if (query->ColumnType(9) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(9));
    }
    if (query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqTech(nullptr);
    } else {
        row->SetPrereqTech(query->GetText(10));
    }
    row->SetIsRequiresRiver(query->GetBool(11));
    row->SetResourceClassType(query->GetText(12));
    row->SetResourceType(query->GetText(13));
    row->SetRevealedEra(query->GetInt(14));
    row->SetSeaFrequency(query->GetInt(15));
    return row;
}

// Linux XP2 RVA 0x2215520
const char * ResourceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Resources";
}

// Linux XP2 RVA 0x2215530
const char * ResourceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdjacentToLand, Clumped, Frequency, Happiness, LakeEligible, Name, NoRiver, PeakEra, "
           "PrereqCivic, PrereqTech, RequiresRiver, ResourceClassType, ResourceType, RevealedEra, SeaFrequency "
           "FROM Resources ORDER BY rowid";
}

} // namespace GameCore::Definition
