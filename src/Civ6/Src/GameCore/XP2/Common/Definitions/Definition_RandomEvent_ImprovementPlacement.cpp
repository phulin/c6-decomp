#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_ImprovementPlacement.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209410
GameCore::Definition::RandomEvent_ImprovementPlacement * RandomEvent_ImprovementPlacementCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2245e70
    auto* row = new RandomEvent_ImprovementPlacement();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    row->SetRandomEventType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2209390
void RandomEvent_ImprovementPlacement::SetImprovementType(const char * improvementType) {
    if (improvementType) {
        m_ImprovementType = improvementType;
        m_ImprovementTypeHash = GameCore::Utilities::MakeHash(improvementType);
    } else {
        m_ImprovementType.Empty();
        m_ImprovementTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22093d0
void RandomEvent_ImprovementPlacement::SetRandomEventType(const char * randomEventType) {
    if (randomEventType) {
        m_RandomEventType = randomEventType;
        m_RandomEventTypeHash = GameCore::Utilities::MakeHash(randomEventType);
    } else {
        m_RandomEventType.Empty();
        m_RandomEventTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22094b0
const char * RandomEvent_ImprovementPlacementCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomEvent_Improvement_Placements";
}

// Linux XP2 RVA 0x22094c0
const char * RandomEvent_ImprovementPlacementCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ImprovementType, RandomEventType FROM RandomEvent_Improvement_Placements ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
