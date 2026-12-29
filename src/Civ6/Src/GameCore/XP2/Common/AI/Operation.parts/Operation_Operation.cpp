#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/Operation/Operation.cpp.h"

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

// Linux XP2 RVA 0x215c5d0
IStream& operator>>(IStream& stream, GameCore::AI::Operation::Operation& value) {
    unsigned int version;
    stream >> version;
    int playerId;
    stream >> playerId;
    stream >> value.m_opDefinition;
    stream >> value.m_teams;
    stream >> value.m_target;
    stream >> value.m_rallyPoint;
    ReadVersioned(stream, value.m_blockedTurns, version, 4, 0);
    stream >> value.m_treeControlId;
    stream >> value.m_treeManagerId;
    stream >> value.m_backupTarget;
    stream >> value.m_forceTargetSwitch;
    stream >> value.m_opStrength;
    stream >> value.m_targetStrength;
    stream >> value.m_currentCombatStrength;
    ReadVersioned(stream, value.m_forceReady, version, 5, false);
    ReadVersioned(stream, value.m_warReady, version, 2, false);
    ReadVersioned(stream, value.m_isEmergency, version, 6, false);
    ReadVersioned(stream, value.m_controlId, version, 3, GameCore::INVALID_ID);
    value.m_player = playerId >= 0
        ? &GameCore::Context::Globals::GetPlayer(static_cast<GameCore::PlayerTypes>(playerId)) : nullptr;
    if (value.m_player) {
        for (unsigned int i = 0; i < value.m_teams.get().size(); ++i) {
            value.m_teams.edit()[i].Initialize(value.m_player, value.m_opDefinition.get().Teams[i]);
        }
    }
    if (value.m_treeManagerId != GameCore::INVALID_ID && value.m_player) {
        auto* behaviorTree = value.m_player->GetBehaviorTreeManager().FindById(value.m_treeManagerId.get());
        if (behaviorTree) {
            behaviorTree->AssignOperation(&value);
        }
    }
    value.InitArchive();
    return stream;
}

} // namespace Serialization
