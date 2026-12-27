#include "GameCore/Definition/StartBiasRiverCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/StartBiasRiver.hpp"
#include "au/GameCore/Definition/StartBiasRiverCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217ec0
GameCore::Definition::StartBiasRiver * StartBiasRiverCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226ea10
    auto* row = new StartBiasRiver();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivilizationType(query->GetText(1));
    row->SetTier(query->GetInt(2));
    return row;
}





} // namespace GameCore::Definition
