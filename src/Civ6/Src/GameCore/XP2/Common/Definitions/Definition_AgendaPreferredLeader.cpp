#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/AgendaPreferredLeaderCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8220
GameCore::Definition::AgendaPreferredLeader * AgendaPreferredLeaderCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2220d20
    auto* row = new AgendaPreferredLeader();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaType(query->GetText(1));
    row->SetLeaderType(query->GetText(2));
    row->SetPercentageChance(query->GetInt(3));
    return row;
}

} // namespace GameCore::Definition
