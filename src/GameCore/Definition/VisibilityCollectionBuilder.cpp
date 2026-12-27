#include "GameCore/Definition/VisibilityCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Visibility.hpp"
#include "au/GameCore/Definition/VisibilityCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221f010
GameCore::Definition::Visibility * VisibilityCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2277750
    auto* row = new Visibility();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetName(query->GetText(1));
    row->SetIsRevealAgendas(query->GetBool(2));
    row->SetVisibilityType(query->GetText(3));
    return row;
}





} // namespace GameCore::Definition
