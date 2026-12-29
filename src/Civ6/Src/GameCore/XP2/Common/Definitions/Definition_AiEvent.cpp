#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiEvent.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/AiEvent.cpp.h"
#include "au/GameCore/Definition/AiEventCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e87b0
GameCore::Definition::AiEvent * AiEventCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2221480
    auto* row = new AiEvent();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetEventType(query->GetText(1));
    return row;
}

} // namespace GameCore::Definition
