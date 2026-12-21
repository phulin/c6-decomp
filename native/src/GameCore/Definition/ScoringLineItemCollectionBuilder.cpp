#include "GameCore/Definition/ScoringLineItemCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/ScoringLineItem.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217320
GameCore::Definition::ScoringLineItem * ScoringLineItemCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226de60
    auto* row = new ScoringLineItem();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsBuildings(query->GetBool(1));
    row->SetCategory(query->GetText(2));
    row->SetIsCities(query->GetBool(3));
    row->SetIsCivics(query->GetBool(4));
    row->SetIsConverted(query->GetBool(5));
    row->SetIsDistricts(query->GetBool(6));
    row->SetIsEraScore(query->GetBool(7));
    row->SetIsGoldPerTurn(query->GetBool(8));
    row->SetIsGreatPeople(query->GetBool(9));
    row->SetLineItemType(query->GetText(10));
    row->SetMultiplier(query->GetFloat(11));
    row->SetName(query->GetText(12));
    row->SetIsPillage(query->GetBool(13));
    row->SetIsPopulation(query->GetBool(14));
    row->SetIsReligion(query->GetBool(15));
    row->SetIsScaleByCost(query->GetBool(16));
    row->SetIsScoringScenario1(query->GetBool(17));
    row->SetIsScoringScenario2(query->GetBool(18));
    row->SetIsScoringScenario3(query->GetBool(19));
    row->SetIsTechs(query->GetBool(20));
    row->SetTieBreakerPriority(query->GetInt(21));
    row->SetIsTrade(query->GetBool(22));
    row->SetIsWonders(query->GetBool(23));
    return row;
}

// Linux XP2 RVA 0x2217610
const char * ScoringLineItemCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ScoringLineItems";
}

// Linux XP2 RVA 0x2217620
const char * ScoringLineItemCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Buildings, Category, Cities, Civics, Converted, Districts, EraScore, GoldPerTurn, "
           "GreatPeople, LineItemType, Multiplier, Name, Pillage, Population, Religion, ScaleByCost, "
           "ScoringScenario1, ScoringScenario2, ScoringScenario3, Techs, TieBreakerPriority, Trade, Wonders FROM"
           " ScoringLineItems ORDER BY rowid";
}

} // namespace GameCore::Definition
