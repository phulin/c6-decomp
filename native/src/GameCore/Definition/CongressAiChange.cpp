#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/CongressAiChange.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/Yield.hpp"

// Linux XP2 RVA 0x203bbe0
int32 GameCore::Definition::CongressAiChange::GetValue() const {
    return m_Value;
}

// Linux XP2 RVA 0x222b010
void GameCore::Definition::CongressAiChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x222b020
void GameCore::Definition::CongressAiChange::SetValue(int32 value) {
    this->m_Value = value;
}

// Linux XP2 RVA 0x228bb10
int32 GameCore::Definition::CongressAiChange::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22ba470
void GameCore::Definition::CongressAiChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x203bbd0
const GameCore::Definition::PseudoYield * CongressAiChange::GetPseudoYieldReference() const { return m_PseudoYieldReference; }

// Linux XP2 RVA 0x21f0b90
void CongressAiChange::SetDiscussionType(const char * discussionType) {
    if (discussionType) m_DiscussionType = discussionType;
    else m_DiscussionType.Clear();
}

// Linux XP2 RVA 0x21f0bf0
void CongressAiChange::SetPseudoYieldType(const char * pseudoYieldType) {
    if (pseudoYieldType) m_PseudoYieldType = pseudoYieldType;
    else m_PseudoYieldType.Clear();
}

// Linux XP2 RVA 0x21f0c50
void CongressAiChange::SetResolutionType(const char * resolutionType) {
    if (resolutionType) m_ResolutionType = resolutionType;
    else m_ResolutionType.Clear();
}

// Linux XP2 RVA 0x21f0cb0
void CongressAiChange::SetYieldType(const char * yieldType) {
    if (yieldType) m_YieldType = yieldType;
    else m_YieldType.Clear();
}

// Linux XP2 RVA 0x228bb30
void CongressAiChange::SetDiscussionReference(const GameCore::Definition::Discussion * discussionReference) { m_DiscussionReference = discussionReference; }

// Linux XP2 RVA 0x228bb60
void CongressAiChange::SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference) { m_PseudoYieldReference = pseudoYieldReference; }

// Linux XP2 RVA 0x228bb90
void CongressAiChange::SetResolutionReference(const GameCore::Definition::Resolution * resolutionReference) { m_ResolutionReference = resolutionReference; }

// Linux XP2 RVA 0x228bbc0
void CongressAiChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }

// Linux XP2 RVA 0x231b540
void CongressAiChange::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x222af80
CongressAiChange::CongressAiChange() = default;

// Linux XP2 RVA 0x227a370
// Linux XP2 RVA 0x227a3b0
CongressAiChange::~CongressAiChange() = default;

} // namespace GameCore::Definition
