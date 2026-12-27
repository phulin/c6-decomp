#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/GovernmentCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Player/Influence.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fab80
GameCore::Definition::Government * GovernmentCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2235cf0
    auto* row = new Government();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAccumulatedBonusDesc(query->GetText(1));
    row->SetAccumulatedBonusShortDesc(query->GetText(2));
    row->SetBonusType(query->GetText(3));
    row->SetGovernmentType(query->GetText(4));
    row->SetInfluencePointsPerTurn(query->GetInt(5));
    row->SetInfluencePointsThreshold(query->GetInt(6));
    row->SetInfluenceTokensPerThreshold(query->GetInt(7));
    row->SetInherentBonusDesc(query->GetText(8));
    row->SetName(query->GetText(9));
    row->SetOtherGovernmentIntolerance(query->GetInt(10));
    if (query->ColumnType(11) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPolicyToUnlock(nullptr);
    } else {
        row->SetPolicyToUnlock(query->GetText(11));
    }
    if (query->ColumnType(12) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetPrereqCivic(nullptr);
    } else {
        row->SetPrereqCivic(query->GetText(12));
    }
    if (query->ColumnType(13) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTier(nullptr);
    } else {
        row->SetTier(query->GetText(13));
    }
    return row;
}

// Linux XP2 RVA 0x21fadf0
const char * GovernmentCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Governments";
}

// Linux XP2 RVA 0x21fae00
const char * GovernmentCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AccumulatedBonusDesc, AccumulatedBonusShortDesc, BonusType, GovernmentType, "
           "InfluencePointsPerTurn, InfluencePointsThreshold, InfluenceTokensPerThreshold, InherentBonusDesc, "
           "Name, OtherGovernmentIntolerance, PolicyToUnlock, PrereqCivic, Tier FROM Governments ORDER BY rowid";
}

} // namespace GameCore::Definition
