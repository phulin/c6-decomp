#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/CongressAiChange.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "au/GameCore/Definition/CongressAiChange.cpp.h"











namespace GameCore::Definition {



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













} // namespace GameCore::Definition
