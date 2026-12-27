#include "GameCore/Definition/VotingBlocker.inl"
#include "String/BasicT.inl"
#include "GameCore/Definition/VotingBlocker.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/VotingBlocker.cpp.h"











namespace GameCore::Definition {



// Linux XP2 RVA 0x221f230
void VotingBlocker::SetVotingBlockerType(const char * votingBlockerType) {
    if (votingBlockerType) {
        m_VotingBlockerType = votingBlockerType;
        m_VotingBlockerTypeHash = GameCore::Utilities::MakeHash(votingBlockerType);
    } else {
        m_VotingBlockerType.Empty();
        m_VotingBlockerTypeHash = 0;
    }
}



// Linux XP2 RVA 0x231f3b0
const char * VotingBlocker::GetTypeName() const {
    return m_VotingBlockerType.c_str();
}



} // namespace GameCore::Definition
