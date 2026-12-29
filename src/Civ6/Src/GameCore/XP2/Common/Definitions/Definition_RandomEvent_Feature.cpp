#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Feature.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209170
GameCore::Definition::RandomEvent_Feature * RandomEvent_FeatureCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2245d80
    auto* row = new RandomEvent_Feature();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFeatureType(query->GetText(1));
    row->SetRandomEventType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x22090f0
void RandomEvent_Feature::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
        m_FeatureTypeHash = GameCore::Utilities::MakeHash(featureType);
    } else {
        m_FeatureType.Empty();
        m_FeatureTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2209130
void RandomEvent_Feature::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2209210
const char * RandomEvent_FeatureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Features";
}

// Linux XP2 RVA 0x2209220
const char * RandomEvent_FeatureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType, RandomEventType FROM RandomEvent_Features ORDER BY rowid";
}

} // namespace GameCore::Definition
