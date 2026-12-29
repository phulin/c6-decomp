#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MomentIllustrationType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231d060
const char * MomentIllustrationType::GetTypeName() const {
    return m_MomentIllustrationType.c_str();
}

// Linux XP2 RVA 0x2203340
GameCore::Definition::MomentIllustrationType * MomentIllustrationTypeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223f430
    auto* row = new MomentIllustrationType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetMomentIllustrationType(query->GetText(1));
    return row;
}

// Linux XP2 RVA 0x2203300
void MomentIllustrationType::SetMomentIllustrationType(const char * momentIllustrationType) {
    if (momentIllustrationType) {
        m_MomentIllustrationType = momentIllustrationType;
        m_MomentIllustrationTypeHash = GameCore::Utilities::MakeHash(momentIllustrationType);
    } else {
        m_MomentIllustrationType.Empty();
        m_MomentIllustrationTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22033c0
const char * MomentIllustrationTypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MomentIllustrationTypes";
}

// Linux XP2 RVA 0x22033d0
const char * MomentIllustrationTypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, MomentIllustrationType FROM MomentIllustrationTypes ORDER BY rowid";
}

} // namespace GameCore::Definition
