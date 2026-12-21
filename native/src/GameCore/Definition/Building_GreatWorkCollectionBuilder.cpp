#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/Building_GreatWorkCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Building_GreatWork.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21edef0
GameCore::Definition::Building_GreatWork * Building_GreatWorkCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2227330
    auto* row = new Building_GreatWork();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetGreatWorkSlotType(query->GetText(2));
    row->SetNonUniquePersonTourism(query->GetInt(3));
    row->SetNonUniquePersonYield(query->GetInt(4));
    row->SetNumSlots(query->GetInt(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetThemingBonusDescription(nullptr);
    } else {
        row->SetThemingBonusDescription(query->GetText(6));
    }
    row->SetIsThemingSameEras(query->GetBool(7));
    row->SetIsThemingSameObjectType(query->GetBool(8));
    row->SetThemingTourismMultiplier(query->GetInt(9));
    row->SetIsThemingUniqueCivs(query->GetBool(10));
    row->SetIsThemingUniquePerson(query->GetBool(11));
    row->SetThemingYieldMultiplier(query->GetInt(12));
    return row;
}

// Linux XP2 RVA 0x21ee0d0
const char * Building_GreatWorkCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Building_GreatWorks";
}

// Linux XP2 RVA 0x21ee0e0
const char * Building_GreatWorkCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, GreatWorkSlotType, NonUniquePersonTourism, NonUniquePersonYield, "
           "NumSlots, ThemingBonusDescription, ThemingSameEras, ThemingSameObjectType, ThemingTourismMultiplier,"
           " ThemingUniqueCivs, ThemingUniquePerson, ThemingYieldMultiplier FROM Building_GreatWorks ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
