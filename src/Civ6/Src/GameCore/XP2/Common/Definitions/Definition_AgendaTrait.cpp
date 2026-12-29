#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTrait.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/AgendaTrait.cpp.h"
#include "au/GameCore/Definition/AgendaTraitCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8450
GameCore::Definition::AgendaTrait * AgendaTraitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2221130
    auto* row = new AgendaTrait();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaType(query->GetText(1));
    row->SetTraitType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
