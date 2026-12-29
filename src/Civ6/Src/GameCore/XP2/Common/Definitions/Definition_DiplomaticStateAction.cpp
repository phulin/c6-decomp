#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.parts/DiplomaticStateAction.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticState.h"
#include "au/GameCore/Definition/DiplomaticStateAction.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f35c0
void DiplomaticStateAction::SetTransitionToState(const char * transitionToState) {
    if (transitionToState) m_TransitionToState = transitionToState;
    else m_TransitionToState.Clear();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticStateAction.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/DiplomaticStateActionCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f3620
GameCore::Definition::DiplomaticStateAction * DiplomaticStateActionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222ce20
    auto* row = new DiplomaticStateAction();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAiAllowed(query->GetBool(1));
    row->SetCost(query->GetInt(2));
    row->SetDiplomaticActionType(query->GetInt(3));
    row->SetStateType(query->GetInt(4));
    row->SetIsTeamOnly(query->GetBool(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTransitionToState(nullptr);
    } else {
        row->SetTransitionToState(query->GetText(6));
    }
    row->SetWorth(query->GetInt(7));
    return row;
}

} // namespace GameCore::Definition
