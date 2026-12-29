#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaEraTag.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/RandomAgendaEraTag.cpp.h"
#include "au/GameCore/Definition/RandomAgendaEraTagCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207ff0
GameCore::Definition::RandomAgendaEraTag * RandomAgendaEraTagCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2244650
    auto* row = new RandomAgendaEraTag();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaTag(query->GetText(1));
    row->SetEraType(query->GetText(2));
    return row;
}

} // namespace GameCore::Definition
