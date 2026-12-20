#include "GameCore/Definition/AgendaPreferredLeaderCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/AgendaPreferredLeader.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8220
GameCore::Definition::AgendaPreferredLeader * AgendaPreferredLeaderCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    auto row = std::make_unique<AgendaPreferredLeader>();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaType(query->GetText(1));
    row->SetLeaderType(query->GetText(2));
    row->SetPercentageChance(query->GetInt(3));
    return row.release();
}

// Linux XP2 RVA 0x21e82e0
const char * AgendaPreferredLeaderCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AgendaPreferredLeaders";
}

// Linux XP2 RVA 0x21e82f0
const char * AgendaPreferredLeaderCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaType, LeaderType, PercentageChance FROM AgendaPreferredLeaders ORDER BY rowid";
}

} // namespace GameCore::Definition
