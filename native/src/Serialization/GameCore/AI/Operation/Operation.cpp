#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

// Linux XP2 RVA 0x215c490
OStream& operator<<(OStream& stream, const GameCore::AI::Operation::Operation& value) {
    const unsigned int version = 6;
    stream << version;
    const int player = value.m_player ? static_cast<int>(value.m_player->GetID()) : -1;
    stream << player;
    stream << value.m_opDefinition;
    stream << value.m_teams;
    stream << value.m_target;
    stream << value.m_rallyPoint;
    stream << value.m_blockedTurns;
    stream << value.m_treeControlId;
    stream << value.m_treeManagerId;
    stream << value.m_backupTarget;
    stream << value.m_forceTargetSwitch;
    stream << value.m_opStrength;
    stream << value.m_targetStrength;
    stream << value.m_currentCombatStrength;
    stream << value.m_forceReady;
    stream << value.m_warReady;
    stream << value.m_isEmergency;
    stream << value.m_controlId;
    return stream;
}

} // namespace Serialization
