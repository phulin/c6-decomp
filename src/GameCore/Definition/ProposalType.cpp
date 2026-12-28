#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/ProposalType.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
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
