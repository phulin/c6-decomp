#include "GameCore/Optional.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/EraCollectionBuilder.hpp"
#include "GameCore/Definition/Era.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f7e80
const char * EraCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Eras";
}

// Linux XP2 RVA 0x21f7e90
const char * EraCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ChronologyIndex, Description, EmbarkedUnitStrength, EraCivicBackgroundTexture, "
           "EraCivicBackgroundTextureOffsetX, EraTechBackgroundTexture, EraTechBackgroundTextureOffsetX, "
           "EraType, GreatPersonBaseCost, Name, TechTreeLayoutMethod, WarmongerLevelDescription, WarmongerPoints"
           " FROM Eras ORDER BY rowid";
}

// Linux XP2 RVA 0x21f7bf0
Era * EraCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Era>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetChronologyIndex(query->GetInt(1));
    row->SetDescription(query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(2));
    row->SetEmbarkedUnitStrength(query->GetInt(3));
    row->SetEraCivicBackgroundTexture(query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(4));
    row->SetEraCivicBackgroundTextureOffsetX(query->GetInt(5));
    row->SetEraTechBackgroundTexture(query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(6));
    row->SetEraTechBackgroundTextureOffsetX(query->GetInt(7));
    row->SetEraType(query->GetText(8));
    row->SetGreatPersonBaseCost(query->GetInt(9));
    row->SetName(query->GetText(10));
    row->SetTechTreeLayoutMethod(query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL ? Optional<int>(nullptr) : Optional<int>(query->GetInt(11)));
    row->SetWarmongerLevelDescription(query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(12));
    row->SetWarmongerPoints(query->GetInt(13));
    return row.release();
}

} // namespace GameCore::Definition
