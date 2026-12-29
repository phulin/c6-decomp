#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.parts/RandomEvent_Yield.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209d40
RandomEvent_Yield * RandomEvent_YieldCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2246190
    auto* row = new RandomEvent_Yield();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAmount(query->GetInt(1));
    row->SetFeatureType(query->GetText(2));
    row->SetPercentage(query->GetInt(3));
    row->SetRandomEventType(query->GetText(4));
    row->SetIsReplaceFeature(query->GetBool(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTurn(nullptr);
    } else {
        row->SetTurn(query->GetInt(6));
    }
    row->SetYieldType(query->GetText(7));
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.parts/RandomEvent_Yield.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209c80
void RandomEvent_Yield::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
        m_FeatureTypeHash = GameCore::Utilities::MakeHash(featureType);
    } else {
        m_FeatureType.Empty();
        m_FeatureTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2209cc0
void RandomEvent_Yield::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2209d00
void RandomEvent_Yield::SetYieldType(const char * yieldType) {
    if (yieldType) {
        m_YieldType = yieldType;
        m_YieldTypeHash = GameCore::Utilities::MakeHash(yieldType);
    } else {
        m_YieldType.Empty();
        m_YieldTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2209ed0
const char * RandomEvent_YieldCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Yields";
}

// Linux XP2 RVA 0x2209ee0
const char * RandomEvent_YieldCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Amount, FeatureType, Percentage, RandomEventType, ReplaceFeature, Turn, YieldType FROM"
           " RandomEvent_Yields ORDER BY rowid";
}

} // namespace GameCore::Definition
