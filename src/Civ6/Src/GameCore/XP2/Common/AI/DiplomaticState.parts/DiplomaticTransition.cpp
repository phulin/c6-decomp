#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/DiplomaticTransition.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x20948c0
OStream& operator<<(OStream& stream, const GameCore::AI::DiplomaticTransition& value) {
    const unsigned int version = 2;
    stream << version;
    stream << (value.m_playerDiplomacy ? value.m_playerDiplomacy->GetPlayerId() : GameCore::PlayerTypes(-1));
    stream << value.m_opponentPlayer;
    stream << value.m_currentScore;
    stream << value.m_transitionIndex;
    stream << value.m_nextState;
    stream << value.m_nextStateIndex;
    stream << value.m_hasRequiredMin;
    stream << value.m_requiredMin;
    stream << value.m_hasRequiredMax;
    stream << value.m_requiredMax;
    stream << value.m_hasAllowedMin;
    stream << value.m_allowedMin;
    stream << value.m_hasAllowedMax;
    stream << value.m_allowedMax;
    stream << value.m_mustTransition;
    stream << value.m_transitionScore;
    stream << value.m_throttleTurns;
    stream << value.m_conditionHash;
    stream << value.m_transitionHash;
    stream << value.m_transitionActions;
    stream << value.m_actionsGained;
    stream << value.m_actionsLost;
    return stream;
}

// Linux XP2 RVA 0x2094a10
IStream& operator>>(IStream& stream, GameCore::AI::DiplomaticTransition& value) {
    unsigned int version;
    stream >> version;
    GameCore::PlayerTypes player;
    stream >> player;
    value.m_playerDiplomacy = player == GameCore::PlayerTypes(-1)
        ? nullptr : &GameCore::Player::Manager::GetInstance().GetPlayer(player).GetDiplomaticAI();
    stream >> value.m_opponentPlayer;
    stream >> value.m_currentScore;
    stream >> value.m_transitionIndex;
    stream >> value.m_nextState;
    stream >> value.m_nextStateIndex;
    stream >> value.m_hasRequiredMin;
    stream >> value.m_requiredMin;
    stream >> value.m_hasRequiredMax;
    stream >> value.m_requiredMax;
    stream >> value.m_hasAllowedMin;
    stream >> value.m_allowedMin;
    stream >> value.m_hasAllowedMax;
    stream >> value.m_allowedMax;
    stream >> value.m_mustTransition;
    stream >> value.m_transitionScore;
    stream >> value.m_throttleTurns;
    stream >> value.m_conditionHash;
    stream >> value.m_transitionHash;
    GameCore::Context::Globals::GetGame()->GetGlobalAi().GetDiplomaticSupport().SetupFunctions(value);
    ReadVersioned(stream, value.m_transitionActions, version, 2, value.m_transitionActions);
    stream >> value.m_actionsGained;
    stream >> value.m_actionsLost;
    return stream;
}

} // namespace Serialization
