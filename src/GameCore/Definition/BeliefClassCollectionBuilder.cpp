#include "GameCore/Definition/BeliefClassCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/BeliefClass.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eb210
GameCore::Definition::BeliefClass * BeliefClassCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22230c0
    auto* row = new BeliefClass();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAdoptionOrder(query->GetInt(1));
    row->SetBeliefClassType(query->GetText(2));
    row->SetMaxInReligion(query->GetInt(3));
    row->SetName(query->GetText(4));
    return row;
}

// Linux XP2 RVA 0x21eb2f0
const char * BeliefClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BeliefClasses";
}

// Linux XP2 RVA 0x21eb300
const char * BeliefClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AdoptionOrder, BeliefClassType, MaxInReligion, Name FROM BeliefClasses ORDER BY rowid";
}

} // namespace GameCore::Definition
