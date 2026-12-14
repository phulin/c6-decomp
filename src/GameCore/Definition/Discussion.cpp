#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f45b0
void Discussion::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x21f45d0
void Discussion::SetDiscussionType(const char* discussionType) {
    m_DiscussionType = discussionType ? discussionType : "";
    m_DiscussionTypeHash = discussionType ? GameCore::Utilities::MakeHash(discussionType) : 0;
}

// Linux XP2 RVA 0x21f4610
void Discussion::SetEmergencyType(const char* emergencyType) {
    if (emergencyType) m_EmergencyType = emergencyType;
    else m_EmergencyType.reset();
    m_EmergencyTypeHash = emergencyType ? GameCore::Utilities::MakeHash(emergencyType) : 0;
}

// Linux XP2 RVA 0x21f4690
void Discussion::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21f46b0
void Discussion::SetProposalType(const char* proposalType) {
    m_ProposalType = proposalType ? proposalType : "";
    m_ProposalTypeHash = proposalType ? GameCore::Utilities::MakeHash(proposalType) : 0;
}

// Linux XP2 RVA 0x222e170
Discussion::Discussion() = default;

// Linux XP2 RVA 0x227abc0
// Linux XP2 RVA 0x227ac20
Discussion::~Discussion() = default;

// Linux XP2 RVA 0x231b9f0
void Discussion::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ba20
const char* Discussion::GetTypeName() const {
    return m_DiscussionType.c_str();
}

// Linux XP2 RVA 0x27ba8b0
const char* Discussion::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x27ba8d0
const char* Discussion::GetDescription() const {
    return m_Description.c_str();
}

// Linux XP2 RVA 0x2c4feb0
const char* Discussion::GetDiscussionType() const {
    return m_DiscussionType.c_str();
}

} // namespace GameCore::Definition
