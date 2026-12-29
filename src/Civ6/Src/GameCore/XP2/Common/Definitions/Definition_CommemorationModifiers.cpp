#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationModifiers.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/CommemorationModifiersCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f04d0
GameCore::Definition::CommemorationModifiers * CommemorationModifiersCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222a920
    auto* row = new CommemorationModifiers();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCommemorationType(query->GetText(1));
    row->SetModifierId(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
