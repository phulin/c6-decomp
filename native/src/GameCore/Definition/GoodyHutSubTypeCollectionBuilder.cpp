#include "GameCore/Definition/GoodyHutSubTypeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GoodyHutSubType.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fa340
GameCore::Definition::GoodyHutSubType * GoodyHutSubTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<GoodyHutSubType>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL ? nullptr : query->GetText(1));
    row->SetIsExperience(query->GetBool(2));
    row->SetGoodyHut(query->GetText(3));
    row->SetHeal(query->GetInt(4));
    row->SetIsMinOneCity(query->GetBool(5));
    row->SetModifierID(query->GetText(6));
    row->SetIsRelic(query->GetBool(7));
    row->SetIsRequiresUnit(query->GetBool(8));
    row->SetSubTypeGoodyHut(query->GetText(9));
    row->SetIsTrader(query->GetBool(10));
    row->SetTurn(query->GetInt(11));
    row->SetIsUpgradeUnit(query->GetBool(12));
    row->SetWeight(query->GetInt(13));
    return row.release();
}

// Linux XP2 RVA 0x21fa540
const char * GoodyHutSubTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GoodyHutSubTypes";
}

// Linux XP2 RVA 0x21fa550
const char * GoodyHutSubTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, Experience, GoodyHut, Heal, MinOneCity, ModifierID, Relic, RequiresUnit, "
           "SubTypeGoodyHut, Trader, Turn, UpgradeUnit, Weight FROM GoodyHutSubTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
