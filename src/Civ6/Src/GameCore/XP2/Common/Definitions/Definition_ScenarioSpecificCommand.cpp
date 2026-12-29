#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScenarioSpecificCommand.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/ScenarioSpecificCommand.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2216fc0
void ScenarioSpecificCommand::SetTargetHeuristic(const char * targetHeuristic) {
    if (targetHeuristic) {
        m_TargetHeuristic = targetHeuristic;
        m_TargetHeuristicHash = GameCore::Utilities::MakeHash(targetHeuristic);
    } else {
        m_TargetHeuristic.Clear();
        m_TargetHeuristicHash = 0;
    }
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/ScenarioSpecificCommandCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2217060
GameCore::Definition::ScenarioSpecificCommand * ScenarioSpecificCommandCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226dc10
    auto* row = new ScenarioSpecificCommand();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCommandName(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetTargetHeuristic(nullptr);
    } else {
        row->SetTargetHeuristic(query->GetText(2));
    }
    row->SetTraitName(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition
