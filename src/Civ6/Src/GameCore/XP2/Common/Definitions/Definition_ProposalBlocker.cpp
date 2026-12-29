#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProposalBlocker.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231d730
const char * ProposalBlocker::GetTypeName() const {
    return m_ProposalBlockerType.c_str();
}

// Linux XP2 RVA 0x22075a0
GameCore::Definition::ProposalBlocker * ProposalBlockerCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2244070
    auto* row = new ProposalBlocker();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDescription(query->GetText(1));
    row->SetProposalBlockerType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2207540
void ProposalBlocker::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x2207560
void ProposalBlocker::SetProposalBlockerType(const char * proposalBlockerType) {
    if (proposalBlockerType) {
        m_ProposalBlockerType = proposalBlockerType;
        m_ProposalBlockerTypeHash = GameCore::Utilities::MakeHash(proposalBlockerType);
    } else {
        m_ProposalBlockerType.Empty();
        m_ProposalBlockerTypeHash = 0;
    }
}

// Linux XP2 RVA 0x2207640
const char * ProposalBlockerCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ProposalBlockers";
}

// Linux XP2 RVA 0x2207650
const char * ProposalBlockerCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Description, ProposalBlockerType FROM ProposalBlockers ORDER BY rowid";
}

} // namespace GameCore::Definition
