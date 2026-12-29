#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiEvent.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiEvent.parts/AiEvent.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiEvent.parts/AiEventCollectionBuilder.auto.inl"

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
