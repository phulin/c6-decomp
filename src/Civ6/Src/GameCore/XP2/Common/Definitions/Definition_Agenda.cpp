#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Agenda.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8000
void Agenda::SetOperationList(const char * operationList) {
    if (operationList) m_OperationList = operationList;
    else m_OperationList.Clear();
}

// Linux XP2 RVA 0x2278180
// Linux XP2 RVA 0x22781f0

// Linux XP2 RVA 0x2915650
const TraitReferenceCollection & Agenda::GetTraitCollection() const {
    return m_TraitCollection;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/AgendaCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e8060
GameCore::Definition::Agenda * AgendaCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2220790
    auto* row = new Agenda();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaType(query->GetText(1));
    row->SetDescription(query->GetText(2));
    row->SetName(query->GetText(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetOperationList(nullptr);
    } else {
        row->SetOperationList(query->GetText(4));
    }
    return row;
}

} // namespace GameCore::Definition
