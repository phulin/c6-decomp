#include "GameCore/Definition/RandomEvent_FrequencyCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/RandomEvent_Frequency.hpp"
#include "au/GameCore/Definition/RandomEvent_FrequencyCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22092b0
GameCore::Definition::RandomEvent_Frequency * RandomEvent_FrequencyCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2245df0
    auto* row = new RandomEvent_Frequency();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetOccurrencesPerGame(query->GetFloat(1));
    row->SetRandomEventType(query->GetText(2));
    row->SetRealismSettingType(query->GetText(3));
    return row;
}





} // namespace GameCore::Definition
