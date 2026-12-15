#include "GameCore/Definition/CongressAiChange.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f0b90
void CongressAiChange::SetDiscussionType(const char* discussionType) {
    if (discussionType) m_DiscussionType = discussionType;
    else m_DiscussionType.reset();
}

// Linux XP2 RVA 0x21f0bf0
void CongressAiChange::SetPseudoYieldType(const char* pseudoYieldType) {
    if (pseudoYieldType) m_PseudoYieldType = pseudoYieldType;
    else m_PseudoYieldType.reset();
}

// Linux XP2 RVA 0x21f0c50
void CongressAiChange::SetResolutionType(const char* resolutionType) {
    if (resolutionType) m_ResolutionType = resolutionType;
    else m_ResolutionType.reset();
}

// Linux XP2 RVA 0x21f0cb0
void CongressAiChange::SetYieldType(const char* yieldType) {
    if (yieldType) m_YieldType = yieldType;
    else m_YieldType.reset();
}

// Linux XP2 RVA 0x222af80
CongressAiChange::CongressAiChange() = default;

// Linux XP2 RVA 0x227a370
// Linux XP2 RVA 0x227a3b0
CongressAiChange::~CongressAiChange() = default;

// Linux XP2 RVA 0x231b540
void CongressAiChange::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x228bb10
    [[nodiscard]] std::int32_t CongressAiChange::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x222b010
    void CongressAiChange::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22ba470
    void CongressAiChange::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x203bbe0
    [[nodiscard]] std::int32_t CongressAiChange::GetValue() const { return m_Value; }

    // Linux XP2 RVA 0x222b020
    void CongressAiChange::SetValue(std::int32_t value) { m_Value = value; }

    // Linux XP2 RVA 0x228bb30
    void CongressAiChange::SetDiscussionReference(const Discussion* discussionReference) { m_DiscussionReference = discussionReference; }

    // Linux XP2 RVA 0x203bbd0
    [[nodiscard]] const PseudoYield* CongressAiChange::GetPseudoYieldReference() const { return m_PseudoYieldReference; }

    // Linux XP2 RVA 0x228bb60
    void CongressAiChange::SetPseudoYieldReference(const PseudoYield* pseudoYieldReference) { m_PseudoYieldReference = pseudoYieldReference; }

    // Linux XP2 RVA 0x228bb90
    void CongressAiChange::SetResolutionReference(const Resolution* resolutionReference) { m_ResolutionReference = resolutionReference; }

    // Linux XP2 RVA 0x228bbc0
    void CongressAiChange::SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    [[nodiscard]] const Discussion* CongressAiChange::discussion_reference() const { return m_DiscussionReference; }

    [[nodiscard]] const Resolution* CongressAiChange::resolution_reference() const { return m_ResolutionReference; }

    [[nodiscard]] const Yield* CongressAiChange::yield_reference() const { return m_YieldReference; }

}
