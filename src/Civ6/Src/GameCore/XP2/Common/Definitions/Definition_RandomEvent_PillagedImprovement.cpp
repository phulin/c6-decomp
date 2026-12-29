#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_PillagedImprovement.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/RandomEvent_PillagedImprovement.cpp.h"
#include "au/GameCore/Definition/RandomEvent_PillagedImprovementCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209a80
GameCore::Definition::RandomEvent_PillagedImprovement * RandomEvent_PillagedImprovementCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22460b0
    auto* row = new RandomEvent_PillagedImprovement();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetImprovementType(query->GetText(1));
    row->SetRandomEventType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
