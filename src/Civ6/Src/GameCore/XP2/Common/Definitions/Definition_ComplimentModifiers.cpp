#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ComplimentModifiers.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/ComplimentModifiers.cpp.h"
#include "au/GameCore/Definition/ComplimentModifiersCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0ad0
GameCore::Definition::ComplimentModifiers * ComplimentModifiersCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222af10
    auto* row = new ComplimentModifiers();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCommemorationType(query->GetText(1));
    row->SetModifierId(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
