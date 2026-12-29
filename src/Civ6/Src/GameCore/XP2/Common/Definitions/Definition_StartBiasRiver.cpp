#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartBiasRiver.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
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
