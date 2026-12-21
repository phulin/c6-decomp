#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Discussion.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2038e00
uint32 GameCore::Definition::Discussion::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x20511f0
uint32 GameCore::Definition::Discussion::GetTypeHash() const {
    return m_DiscussionTypeHash;
}

// Linux XP2 RVA 0x210e4b0
int32 GameCore::Definition::Discussion::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x222e230
void GameCore::Definition::Discussion::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22c2350
void GameCore::Definition::Discussion::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x27ba890
uint32 GameCore::Definition::Discussion::GetProposalTypeHash() const {
    return m_ProposalTypeHash;
}

// Linux XP2 RVA 0x27ba8c0
uint32 GameCore::Definition::Discussion::GetEmergencyTypeHash() const {
    return m_EmergencyTypeHash;
}

// Linux XP2 RVA 0x2c4f9d0
uint32 GameCore::Definition::Discussion::GetDiscussionTypeHash() const {
    return m_DiscussionTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2038dd0
const GameCore::Definition::EmergencyAlliance * Discussion::GetEmergencyReference() const { return m_EmergencyReference; }

// Linux XP2 RVA 0x21f45b0
void Discussion::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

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

// Linux XP2 RVA 0x21f4690
void Discussion::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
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

// Linux XP2 RVA 0x228d1d0
void Discussion::SetEmergencyReference(const GameCore::Definition::EmergencyAlliance * emergencyReference) { m_EmergencyReference = emergencyReference; }

// Linux XP2 RVA 0x231b9f0
void Discussion::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231ba20
const char * Discussion::GetTypeName() const {
    return m_DiscussionType.c_str();
}

// Linux XP2 RVA 0x27ba8b0
const char * Discussion::GetName() const {
    return m_Name.c_str();
}

// Linux XP2 RVA 0x27ba8d0
const char * Discussion::GetDescription() const {
    return m_Description.c_str();
}

// Linux XP2 RVA 0x2c4f9a0
const char * Discussion::GetEmergencyType() const { return m_EmergencyType.IsValid() ? m_EmergencyType.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2c4feb0
const char * Discussion::GetDiscussionType() const {
    return m_DiscussionType.c_str();
}

// Linux XP2 RVA 0x222e170
Discussion::Discussion() = default;

// Linux XP2 RVA 0x227abc0
// Linux XP2 RVA 0x227ac20
Discussion::~Discussion() = default;

// Linux XP2 RVA 0x203bba0
const CongressAiChangeReferenceCollection & Discussion::GetAiChangeCollectionReference() const {
    return m_AiChangeCollectionReference;
}

// Linux XP2 RVA 0x228d0b0
void Discussion::SetAiChangeCollectionReference(CongressAiChangeReferenceCollection && aiChangeCollectionReference) {
    m_AiChangeCollectionReference = std::move(aiChangeCollectionReference);
}

} // namespace GameCore::Definition
