#include "String/BasicT.inl"
#include "GameCore/Definition/ProposalBlocker.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/ProposalBlocker.cpp.h"







namespace GameCore::Definition {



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



// Linux XP2 RVA 0x231d730
const char * ProposalBlocker::GetTypeName() const {
    return m_ProposalBlockerType.c_str();
}



} // namespace GameCore::Definition
