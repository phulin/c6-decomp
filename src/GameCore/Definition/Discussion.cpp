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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x210e4b0
    [[nodiscard]] std::int32_t Discussion::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x222e230
    void Discussion::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22c2350
    void Discussion::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x27ba890
    [[nodiscard]] std::uint32_t Discussion::GetProposalTypeHash() const { return m_ProposalTypeHash; }

    // Linux XP2 RVA 0x203bba0
    [[nodiscard]] const CongressAiChangeReferenceCollection& Discussion::GetAiChangeCollectionReference() const { return m_AiChangeCollectionReference; }

    // Linux XP2 RVA 0x228d0b0
    void Discussion::SetAiChangeCollectionReference(CongressAiChangeReferenceCollection&& aiChangeCollectionReference) { m_AiChangeCollectionReference = std::move(aiChangeCollectionReference); }

    // Linux XP2 RVA 0x2038dd0
    [[nodiscard]] const EmergencyAlliance* Discussion::GetEmergencyReference() const { return m_EmergencyReference; }

    // Linux XP2 RVA 0x228d1d0
    void Discussion::SetEmergencyReference(const EmergencyAlliance* emergencyReference) { m_EmergencyReference = emergencyReference; }

    // Linux XP2 RVA 0x2c4f9a0
    [[nodiscard]] const char* Discussion::GetEmergencyType() const { return m_EmergencyType ? m_EmergencyType->c_str() : nullptr; }

    // Linux XP2 RVA 0x2038e00
    [[nodiscard]] std::uint32_t Discussion::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x2c4f9d0
    [[nodiscard]] std::uint32_t Discussion::GetDiscussionTypeHash() const { return m_DiscussionTypeHash; }

    // Linux XP2 RVA 0x27ba8c0
    [[nodiscard]] std::uint32_t Discussion::GetEmergencyTypeHash() const { return m_EmergencyTypeHash; }

    // Linux XP2 RVA 0x20511f0
    [[nodiscard]] std::uint32_t Discussion::GetTypeHash() const { return m_DiscussionTypeHash; }

}
