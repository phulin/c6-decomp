#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.parts/RandomEvent_Yield.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/RandomEvent_Yield.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Yield.h"
#include "au/GameCore/Definition/RandomEvent_YieldCollectionBuilder.cpp.h"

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
