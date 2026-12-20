#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/EmergencyAlliance_XP2.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2053d00
uint32 GameCore::Definition::EmergencyAlliance_XP2::GetTypeHash() const {
    return m_EmergencyTypeHash;
}

// Linux XP2 RVA 0x21d5ad0
bool GameCore::Definition::EmergencyAlliance_XP2::IsHostile() const {
    return m_Hostile;
}

// Linux XP2 RVA 0x22315e0
void GameCore::Definition::EmergencyAlliance_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22315f0
void GameCore::Definition::EmergencyAlliance_XP2::SetIsHostile(bool hostile) {
    this->m_Hostile = hostile;
}

// Linux XP2 RVA 0x2231600
void GameCore::Definition::EmergencyAlliance_XP2::SetIsNoCongress(bool noCongress) {
    this->m_NoCongress = noCongress;
}

// Linux XP2 RVA 0x2231610
void GameCore::Definition::EmergencyAlliance_XP2::SetIsNoTarget(bool noTarget) {
    this->m_NoTarget = noTarget;
}

// Linux XP2 RVA 0x2290520
int32 GameCore::Definition::EmergencyAlliance_XP2::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22c5de0
void GameCore::Definition::EmergencyAlliance_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2938be0
bool GameCore::Definition::EmergencyAlliance_XP2::IsNoCongress() const {
    return m_NoCongress;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f6270
void EmergencyAlliance_XP2::SetEmergencyType(const char * emergencyType) {
    if (emergencyType) m_EmergencyType = emergencyType;
    else m_EmergencyType.Clear();
    m_EmergencyTypeHash = emergencyType ? GameCore::Utilities::MakeHash(emergencyType) : 0;
}

// Linux XP2 RVA 0x21f62f0
void EmergencyAlliance_XP2::SetUIBackgroundPrefix(const char * uIBackgroundPrefix) {
    if (uIBackgroundPrefix) m_UIBackgroundPrefix = uIBackgroundPrefix;
    else m_UIBackgroundPrefix.Clear();
}

// Linux XP2 RVA 0x21f6350
void EmergencyAlliance_XP2::SetUIType(const char * uIType) {
    if (uIType) m_UIType = uIType;
    else m_UIType.Clear();
    m_UITypeHash = uIType ? GameCore::Utilities::MakeHash(uIType) : 0;
}

// Linux XP2 RVA 0x2290860
void EmergencyAlliance_XP2::SetEmergencyReference(const GameCore::Definition::EmergencyAlliance * emergencyReference) { m_EmergencyReference = emergencyReference; }

// Linux XP2 RVA 0x231bbc0
void EmergencyAlliance_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231bbf0
const char * EmergencyAlliance_XP2::GetTypeName() const {
    return m_EmergencyType ? m_EmergencyType.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2231550
EmergencyAlliance_XP2::EmergencyAlliance_XP2() = default;

// Linux XP2 RVA 0x227b460
// Linux XP2 RVA 0x227b4b0
EmergencyAlliance_XP2::~EmergencyAlliance_XP2() = default;

// Linux XP2 RVA 0x203bb70
const DiscussionReferenceCollection & EmergencyAlliance_XP2::GetDiscussionCollectionReference() const {
    return m_DiscussionCollectionReference;
}

// Linux XP2 RVA 0x22907a0
void EmergencyAlliance_XP2::SetDiscussionCollectionReference(DiscussionReferenceCollection && discussionCollectionReference) {
    m_DiscussionCollectionReference = std::move(discussionCollectionReference);
}

// Linux XP2 RVA 0x206dde0
const EmergencyScoreSourceReferenceCollection & EmergencyAlliance_XP2::GetScoreSources() const {
    return m_ScoreSources;
}

// Linux XP2 RVA 0x2290b50
void EmergencyAlliance_XP2::SetScoreSources(EmergencyScoreSourceReferenceCollection && scoreSources) {
    m_ScoreSources = std::move(scoreSources);
}

} // namespace GameCore::Definition
