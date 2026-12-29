#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_VotingBlocker.h"

// Linux XP2 RVA 0x2038ed0
inline bool GameCore::Definition::VotingBlocker::IsNoDownvote() const {
    return m_NoDownvote;
}

// Linux XP2 RVA 0x2038ee0
inline bool GameCore::Definition::VotingBlocker::IsNoUpvote() const {
    return m_NoUpvote;
}
