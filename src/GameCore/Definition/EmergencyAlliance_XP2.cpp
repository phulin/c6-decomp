#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6270
void EmergencyAlliance_XP2::SetEmergencyType(const char* emergencyType) {
    if (emergencyType) m_EmergencyType = emergencyType;
    else m_EmergencyType.reset();
    m_EmergencyTypeHash = emergencyType ? GameCore::Utilities::MakeHash(emergencyType) : 0;
}

// Linux XP2 RVA 0x21f62f0
void EmergencyAlliance_XP2::SetUIBackgroundPrefix(const char* uIBackgroundPrefix) {
    if (uIBackgroundPrefix) m_UIBackgroundPrefix = uIBackgroundPrefix;
    else m_UIBackgroundPrefix.reset();
}

// Linux XP2 RVA 0x21f6350
void EmergencyAlliance_XP2::SetUIType(const char* uIType) {
    if (uIType) m_UIType = uIType;
    else m_UIType.reset();
    m_UITypeHash = uIType ? GameCore::Utilities::MakeHash(uIType) : 0;
}

// Linux XP2 RVA 0x2231550
EmergencyAlliance_XP2::EmergencyAlliance_XP2() = default;

// Linux XP2 RVA 0x227b460
// Linux XP2 RVA 0x227b4b0
EmergencyAlliance_XP2::~EmergencyAlliance_XP2() = default;

// Linux XP2 RVA 0x231bbc0
void EmergencyAlliance_XP2::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231bbf0
const char* EmergencyAlliance_XP2::GetTypeName() const {
    return m_EmergencyType ? m_EmergencyType->c_str() : nullptr;
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2290520
    [[nodiscard]] std::int32_t EmergencyAlliance_XP2::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22315e0
    void EmergencyAlliance_XP2::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22c5de0
    void EmergencyAlliance_XP2::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22315f0
    void EmergencyAlliance_XP2::SetIsHostile(bool hostile) { m_Hostile = hostile; }

    // Linux XP2 RVA 0x2231600
    void EmergencyAlliance_XP2::SetIsNoCongress(bool noCongress) { m_NoCongress = noCongress; }

    // Linux XP2 RVA 0x2231610
    void EmergencyAlliance_XP2::SetIsNoTarget(bool noTarget) { m_NoTarget = noTarget; }

    // Linux XP2 RVA 0x203bb70
    [[nodiscard]] const DiscussionReferenceCollection& EmergencyAlliance_XP2::GetDiscussionCollectionReference() const { return m_DiscussionCollectionReference; }

    // Linux XP2 RVA 0x22907a0
    void EmergencyAlliance_XP2::SetDiscussionCollectionReference(DiscussionReferenceCollection&& discussionCollectionReference) { m_DiscussionCollectionReference = std::move(discussionCollectionReference); }

    // Linux XP2 RVA 0x2290860
    void EmergencyAlliance_XP2::SetEmergencyReference(const EmergencyAlliance* emergencyReference) { m_EmergencyReference = emergencyReference; }

    // Linux XP2 RVA 0x206dde0
    [[nodiscard]] const EmergencyScoreSourceReferenceCollection& EmergencyAlliance_XP2::GetScoreSources() const { return m_ScoreSources; }

    // Linux XP2 RVA 0x2290b50
    void EmergencyAlliance_XP2::SetScoreSources(EmergencyScoreSourceReferenceCollection&& scoreSources) { m_ScoreSources = std::move(scoreSources); }

    // Linux XP2 RVA 0x21d5ad0
    [[nodiscard]] bool EmergencyAlliance_XP2::IsHostile() const { return m_Hostile; }

    // Linux XP2 RVA 0x2938be0
    [[nodiscard]] bool EmergencyAlliance_XP2::IsNoCongress() const { return m_NoCongress; }

    // Linux XP2 RVA 0x2053d00
    [[nodiscard]] std::uint32_t EmergencyAlliance_XP2::GetTypeHash() const { return m_EmergencyTypeHash; }

}
