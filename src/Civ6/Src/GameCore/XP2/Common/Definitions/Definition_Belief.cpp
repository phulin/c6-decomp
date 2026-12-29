#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/BeliefCollectionBuilder.cpp.h"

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

} // namespace GameCore::Definition
