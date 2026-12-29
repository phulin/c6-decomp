#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaInEra.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/RandomAgendaInEraCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2208290
GameCore::Definition::RandomAgendaInEra * RandomAgendaInEraCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2244a80
    auto* row = new RandomAgendaInEra();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetEraType(query->GetText(1));
    row->SetNumAgendas(query->GetInt(2));
    row->SetVisibilityType(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition
