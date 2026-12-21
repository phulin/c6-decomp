#include "GameCore/Definition/BeliefCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Belief.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eb0a0
GameCore::Definition::Belief * BeliefCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2222f20
    auto* row = new Belief();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBeliefClassType(query->GetText(1));
    row->SetBeliefType(query->GetText(2));
    row->SetDescription(query->GetText(3));
    row->SetName(query->GetText(4));
    return row;
}

// Linux XP2 RVA 0x21eb180
const char * BeliefCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Beliefs";
}

// Linux XP2 RVA 0x21eb190
const char * BeliefCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BeliefClassType, BeliefType, Description, Name FROM Beliefs ORDER BY rowid";
}

} // namespace GameCore::Definition
