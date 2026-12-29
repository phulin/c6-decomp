#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_Feature.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/RandomEvent_Feature.cpp.h"
#include "au/GameCore/Definition/RandomEvent_FeatureCollectionBuilder.cpp.h"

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

} // namespace GameCore::Definition
