#include "GameCore/Definition/FeatureCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Feature.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f8c40
GameCore::Definition::Feature * FeatureCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<Feature>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAddCivic(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetIsAddsFreshWater(query->GetBool(2));
    row->SetIsAdjacent(query->GetBool(3));
    row->SetAntiquityPriority(query->GetInt(4));
    row->SetAppeal(query->GetInt(5));
    row->SetIsCoast(query->GetBool(6));
    row->SetCustomPlacement(query->ColumnType(7) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(7));
    row->SetDangerValue(query->GetInt(8));
    row->SetDefenseModifier(query->GetInt(9));
    row->SetDescription(query->ColumnType(10) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(10));
    row->SetIsDoubleAdjacentTerrainYield(query->GetBool(11));
    row->SetFeatureType(query->GetText(12));
    row->SetIsFollowRulesInWB(query->GetBool(13));
    row->SetIsForest(query->GetBool(14));
    row->SetIsImpassable(query->GetBool(15));
    row->SetIsLake(query->GetBool(16));
    row->SetMaxDistanceLand(query->GetInt(17));
    row->SetMinDistanceLand(query->GetInt(18));
    row->SetMinDistanceNW(query->GetInt(19));
    row->SetMovementChange(query->GetInt(20));
    row->SetName(query->GetText(21));
    row->SetIsNaturalWonder(query->GetBool(22));
    row->SetIsNoAdjacentFeatures(query->GetBool(23));
    row->SetIsNoCoast(query->GetBool(24));
    row->SetIsNoResource(query->GetBool(25));
    row->SetIsNoRiver(query->GetBool(26));
    row->SetIsNotCliff(query->GetBool(27));
    row->SetIsNotNearFeature(query->GetBool(28));
    row->SetQuote(query->ColumnType(29) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(29));
    row->SetQuoteAudio(query->ColumnType(30) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(30));
    row->SetIsRemovable(query->GetBool(31));
    row->SetRemoveTech(query->ColumnType(32) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(32));
    row->SetIsRequiresRiver(query->GetBool(33));
    row->SetIsSettlement(query->GetBool(34));
    row->SetSightThroughModifier(query->GetInt(35));
    row->SetTiles(query->GetInt(36));
    return row.release();
}

// Linux XP2 RVA 0x21f9140
const char * FeatureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Features";
}

// Linux XP2 RVA 0x21f9150
const char * FeatureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AddCivic, AddsFreshWater, Adjacent, AntiquityPriority, Appeal, Coast, CustomPlacement,"
           " DangerValue, DefenseModifier, Description, DoubleAdjacentTerrainYield, FeatureType, "
           "FollowRulesInWB, Forest, Impassable, Lake, MaxDistanceLand, MinDistanceLand, MinDistanceNW, "
           "MovementChange, Name, NaturalWonder, NoAdjacentFeatures, NoCoast, NoResource, NoRiver, NotCliff, "
           "NotNearFeature, Quote, QuoteAudio, Removable, RemoveTech, RequiresRiver, Settlement, "
           "SightThroughModifier, Tiles FROM Features ORDER BY rowid";
}

} // namespace GameCore::Definition
