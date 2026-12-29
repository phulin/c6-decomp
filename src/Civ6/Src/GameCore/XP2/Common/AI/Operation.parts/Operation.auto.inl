#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
namespace GameCore::AI::Operation {
inline void Operation::SetIsEmergency(bool emergency) {
    m_isEmergency = emergency;
}
}
namespace GameCore::AI::Operation {
inline void Operation::SetEnemyPlayer(GameCore::PlayerTypes player) {
    m_target.edit().Enemy = player;
}
}
namespace GameCore::AI::Operation {
inline FAutoArchive & Operation::GetAutoArchive() {
    return m_syncArchive;
}
}
namespace GameCore::AI::Operation {
inline void Operation::ForceTargetSwitch() {
    m_forceTargetSwitch = true;
}
}
namespace GameCore::AI::Operation {
inline const GameCore::Player::Instance * Operation::GetOwner() const {
    return m_player;
}
}
namespace GameCore::AI::Operation {
inline void Operation::SetWarReady(bool ready) {
    m_warReady = ready;
}
}
namespace GameCore::AI::Operation {
inline GameCore::IDType Operation::GetControlId() const {
    return m_controlId.get();
}
}
namespace GameCore::AI::Operation {
inline const GameCore::AI::AiTargetType Operation::GetTargetType() const {
    return m_target.get().TargetType;
}
}
namespace GameCore::AI::Operation {
inline Operation::const_iterator Operation::end() const {
    return m_teams.get().end();
}
}
namespace GameCore::AI::Operation {
inline Operation::const_iterator Operation::begin() const {
    return m_teams.get().begin();
}
}
namespace GameCore::AI::Operation {
inline Operation::iterator Operation::begin() {
    return m_teams.edit().begin();
}
}
namespace GameCore::AI::Operation {
inline Operation::iterator Operation::end() {
    return m_teams.edit().end();
}
}
inline bool GameCore::AI::Operation::Operation::IsWarReady() const { return m_warReady.get(); }
inline bool GameCore::AI::Operation::Operation::IsEmergencyOperation() const { return m_isEmergency.get(); }
inline const GameCore::AI::Operation::OperationDef & GameCore::AI::Operation::Operation::GetOpDef() const { return m_opDefinition.get(); }
inline int GameCore::AI::Operation::Operation::GetCombatStrength() const { return m_opStrength.get(); }
inline int GameCore::AI::Operation::Operation::GetTargetStrength() const { return m_targetStrength.get(); }
namespace GameCore::AI::Operation {
inline void Operation::InitArchive() {
    const Player::ComponentID key{m_player ? m_player->GetID() : PlayerTypes::NO_PLAYER, m_controlId.get(), Player::ComponentID::AI_OPERATION};
    m_syncArchive.SetID(key.GetBits());
}
}
namespace GameCore::AI::Operation {
inline void Operation::ForceReadiness() {
    m_forceReady = true;
}
}
namespace GameCore::AI::Operation {
inline void Operation::SetControlId(GameCore::IDType id) {
    m_controlId = id;
    InitArchive();
}
}
namespace GameCore::AI::Operation {
inline bool Operation::HasBackupTarget() const {
    return m_backupTarget.get().Location.IsValid() && m_backupTarget.get().TargetType == m_target.get().TargetType;
}
}
