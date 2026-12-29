#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Defeat.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f1d70
Defeat * DefeatCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x222b5c0
    auto* row = new Defeat();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBlurb(query->GetText(1));
    row->SetDefeatType(query->GetText(2));
    row->SetIsEnabledByDefault(query->GetBool(3));
    row->SetIsGlobal(query->GetBool(4));
    row->SetName(query->GetText(5));
    if (query->ColumnType(6) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIsOneMoreTurn(Optional<bool>(nullptr));
    } else {
        row->SetIsOneMoreTurn(Optional<bool>(query->GetBool(6)));
    }
    row->SetRequirementSetId(query->GetText(7));
    return row;
}

// Linux XP2 RVA 0x21f1cd0
void Defeat::SetBlurb(const char * blurb) {
    if (blurb) m_Blurb = blurb;
    else m_Blurb.Empty();
}

// Linux XP2 RVA 0x21f1cf0
void Defeat::SetDefeatType(const char * defeatType) {
    if (defeatType) {
        m_DefeatType = defeatType;
        m_DefeatTypeHash = GameCore::Utilities::MakeHash(defeatType);
    } else {
        m_DefeatType.Empty();
        m_DefeatTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f1d30
void Defeat::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x21f1d50
void Defeat::SetRequirementSetId(const char * requirementSetId) {
    if (requirementSetId) m_RequirementSetId = requirementSetId;
    else m_RequirementSetId.Empty();
}

// Linux XP2 RVA 0x21f1f00
const char * DefeatCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Defeats";
}

// Linux XP2 RVA 0x21f1f10
const char * DefeatCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Blurb, DefeatType, EnabledByDefault, Global, Name, OneMoreTurn, RequirementSetId FROM "
           "Defeats ORDER BY rowid";
}

} // namespace GameCore::Definition
