#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Strategy.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Victory.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Strategy.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218c00
void Strategy::SetVictoryType(const char * victoryType) {
    if (victoryType) m_VictoryType = victoryType;
    else m_VictoryType.Clear();
}

// Linux XP2 RVA 0x231e740
const char * Strategy::GetTypeName() const {
    return m_StrategyType.c_str();
}

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/StrategyCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218c60
GameCore::Definition::Strategy * StrategyCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226ff60
    auto* row = new Strategy();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetNumConditionsNeeded(query->GetInt(1));
    row->SetStrategyType(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetVictoryType(nullptr);
    } else {
        row->SetVictoryType(query->GetText(3));
    }
    return row;
}

} // namespace GameCore::Definition
