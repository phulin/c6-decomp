#include "GameCore/Definition/TargetTypeCollectionBuilder.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "au/GameCore/Definition/TargetTypeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2219420
GameCore::Definition::TargetType * TargetTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2270970
    auto* row = new TargetType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetTargetType(query->GetText(1));
    return row;
}





} // namespace GameCore::Definition
