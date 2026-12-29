#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProposalBlocker.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/ProposalBlocker.cpp.h"
#include "au/GameCore/Definition/ProposalBlockerCollectionBuilder.cpp.h"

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

} // namespace GameCore::Definition
