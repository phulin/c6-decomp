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

// XP2 pending 0x231b540
void CongressAiChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b540: ret
    */
    xp2::unimplemented(0x231b540);
}

} // namespace GameCore::Definition
