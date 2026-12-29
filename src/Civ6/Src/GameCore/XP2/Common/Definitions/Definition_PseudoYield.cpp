#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207900
GameCore::Definition::PseudoYield * PseudoYieldCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22441b0
    auto* row = new PseudoYield();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDefaultValue(query->GetFloat(1));
    row->SetPseudoYieldType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x22078c0
void PseudoYield::SetPseudoYieldType(const char * pseudoYieldType) {
    if (pseudoYieldType) {
        m_PseudoYieldType = pseudoYieldType;
        m_PseudoYieldTypeHash = GameCore::Utilities::MakeHash(pseudoYieldType);
    } else {
        m_PseudoYieldType.Empty();
        m_PseudoYieldTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22079a0
const char * PseudoYieldCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from PseudoYields";
}

// Linux XP2 RVA 0x22079b0
const char * PseudoYieldCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DefaultValue, PseudoYieldType FROM PseudoYields ORDER BY rowid";
}

} // namespace GameCore::Definition
