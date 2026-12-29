#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_MODE.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_MODE.parts/GreatWork_MODE.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork_MODE.parts/GreatWork_MODECollectionBuilder.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c830
const char * GreatWork_MODE::GetTypeName() const {
    return m_GreatWorkType.c_str();
}

void GreatWork_MODE::SetRequiredGovernor(const char * requiredGovernor) {
    if (requiredGovernor) {
        m_RequiredGovernor = requiredGovernor;
        m_RequiredGovernorHash = GameCore::Utilities::MakeHash(requiredGovernor);
    } else {
        m_RequiredGovernor.Clear();
        m_RequiredGovernorHash = 0;
    }
}

GameCore::Definition::GreatWork_MODE * GreatWork_MODECollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2239360
    auto* row = new GreatWork_MODE();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatWorkType(query->GetText(1));
    if (query->ColumnType(2) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetRequiredGovernor(nullptr);
    } else {
        row->SetRequiredGovernor(query->GetText(2));
    }
    return row;
}

} // namespace GameCore::Definition
