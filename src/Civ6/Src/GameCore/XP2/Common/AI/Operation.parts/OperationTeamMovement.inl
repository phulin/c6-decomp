#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x214f360
inline const GameCore::PlotCoord & OperationTeam::GetOpPosition(GameCore::AI::Operation::OPERATION_POINTS point) const {
    return m_opPositions[int(point)];
}

// Linux XP2 RVA 0x26f4a70
inline const GameCore::IdList & OperationTeam::GetNewUnits() const {
    return m_newTeamMembers;
}

} // namespace GameCore::AI::Operation
