#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.parts/Happiness.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21fe410
Happiness * HappinessCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22397c0
    auto* row = new Happiness();
    row->SetDatabaseRowId(query->GetInt(0));
    if (query->ColumnType(1) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetGrowthModifier(nullptr);
    } else {
        row->SetGrowthModifier(query->GetFloat(1));
    }
    row->SetHappinessType(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMaximumAmenityScore(nullptr);
    } else {
        row->SetMaximumAmenityScore(query->GetInt(3));
    }
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetMinimumAmenityScore(nullptr);
    } else {
        row->SetMinimumAmenityScore(query->GetInt(4));
    }
    row->SetName(query->GetText(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetNonFoodYieldModifier(nullptr);
    } else {
        row->SetNonFoodYieldModifier(query->GetFloat(6));
    }
    row->SetRebellionPoints(query->GetInt(7));
    return row;
}

// Linux XP2 RVA 0x21fe3b0
void Happiness::SetHappinessType(const char * happinessType) {
    if (happinessType) {
        m_HappinessType = happinessType;
        m_HappinessTypeHash = GameCore::Utilities::MakeHash(happinessType);
    } else {
        m_HappinessType.Empty();
        m_HappinessTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21fe3f0
void Happiness::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x21fe660
const char * HappinessCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Happinesses";
}

// Linux XP2 RVA 0x21fe670
const char * HappinessCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GrowthModifier, HappinessType, MaximumAmenityScore, MinimumAmenityScore, Name, "
           "NonFoodYieldModifier, RebellionPoints FROM Happinesses ORDER BY rowid";
}

} // namespace GameCore::Definition
