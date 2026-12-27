#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Discussion.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Discussion.cpp.h"









// Linux XP2 RVA 0x27ba890
uint32 GameCore::Definition::Discussion::GetProposalTypeHash() const {
    return m_ProposalTypeHash;
}



namespace GameCore::Definition {



// Linux XP2 RVA 0x21f45d0
void Discussion::SetDiscussionType(const char * discussionType) {
    if (discussionType) {
        m_DiscussionType = discussionType;
        m_DiscussionTypeHash = GameCore::Utilities::MakeHash(discussionType);
    } else {
        m_DiscussionType.Empty();
        m_DiscussionTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f4610
void Discussion::SetEmergencyType(const char * emergencyType) {
    if (emergencyType) m_EmergencyType = emergencyType;
    else m_EmergencyType.Clear();
    m_EmergencyTypeHash = emergencyType ? GameCore::Utilities::MakeHash(emergencyType) : 0;
}



// Linux XP2 RVA 0x21f46b0
void Discussion::SetProposalType(const char * proposalType) {
    if (proposalType) {
        m_ProposalType = proposalType;
        m_ProposalTypeHash = GameCore::Utilities::MakeHash(proposalType);
    } else {
        m_ProposalType.Empty();
        m_ProposalTypeHash = 0;
    }
}









// Linux XP2 RVA 0x27ba8d0
const char * Discussion::GetDescription() const {
    return m_Description.c_str();
}











} // namespace GameCore::Definition
