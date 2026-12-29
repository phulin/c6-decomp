#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ProposalType.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/ProposalType.cpp.h"

// Linux XP2 RVA 0x27ba8a0
uint32 GameCore::Definition::ProposalType::GetProposalTypeHash() const {
    return m_ProposalTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x22076a0
void ProposalType::SetProposalType(const char * proposalType) {
    if (proposalType) {
        m_ProposalType = proposalType;
        m_ProposalTypeHash = GameCore::Utilities::MakeHash(proposalType);
    } else {
        m_ProposalType.Clear();
        m_ProposalTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231d790
const char * ProposalType::GetTypeName() const {
    return m_ProposalType ? m_ProposalType.Get().c_str() : nullptr;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/ProposalTypeCollectionBuilder.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2207720
ProposalType * ProposalTypeCollectionBuilder::BuildDefinition(Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22440e0
    auto* row = new ProposalType();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsBigVersion(query->GetBool(1));
    row->SetDescription(query->GetText(2));
    if (query->ColumnType(3) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetIcon(Optional<int>(nullptr));
    } else {
        row->SetIcon(Optional<int>(query->GetInt(3)));
    }
    row->SetName(query->GetText(4));
    if (query->ColumnType(5) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetProposalType(nullptr);
    } else {
        row->SetProposalType(query->GetText(5));
    }
    row->SetSort(query->GetInt(6));
    return row;
}

} // namespace GameCore::Definition
