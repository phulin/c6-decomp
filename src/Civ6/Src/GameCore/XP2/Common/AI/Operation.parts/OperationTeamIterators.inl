#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x214f370
inline OperationTeam::const_iterator OperationTeam::begin() const {
    return m_teamMembers.begin();
}

// Linux XP2 RVA 0x214f380
inline OperationTeam::const_iterator OperationTeam::end() const {
    return m_teamMembers.end();
}

} // namespace GameCore::AI::Operation
