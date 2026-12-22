#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/AI/DistrictDefenses.hpp"
#include "GameCore/IndexList.inl"
#include "GameCore/AI/CityKnowledge.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "Types/Vector.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/AI/Operation/Operation.hpp"
#include "AutoVariableString.hpp"
#include "FAutoArchive.hpp"
#include "FAutoVariableBase.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Operation/OperationEvaluator.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "GameCore/AI/Operation/TeamDefinition.hpp"
#include "GameCore/AI/Operation/TeamRequirement.hpp"
#include "GameCore/AI/Operation/OperationsListReader.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Rules/Players/Shared/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "RecycledIDContainer.hpp"
#include "String/Basic.hpp"

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x214ee60
void Operation::SetIsEmergency(bool emergency) {
    m_isEmergency = emergency;
}

// Linux XP2 RVA 0x214f3a0
void Operation::SetEnemyPlayer(GameCore::PlayerTypes player) {
    m_target.edit().Enemy = player;
}

// Linux XP2 RVA 0x214f3c0
void Operation::ForceReadiness() {
    m_forceReady = true;
}

// Linux XP2 RVA 0x214f610
FAutoArchive & Operation::GetAutoArchive() {
    return m_syncArchive;
}

// Linux XP2 RVA 0x2162060
Operation::~Operation() {
    Uninitialize();
}

// Linux XP2 RVA 0x26e6170
void Operation::ForceTargetSwitch() {
    m_forceTargetSwitch = true;
}

// Linux XP2 RVA 0x2702ea0
const GameCore::Player::Instance * Operation::GetOwner() const {
    return m_player;
}

// Linux XP2 RVA 0x2702eb0
void Operation::SetWarReady(bool ready) {
    m_warReady = ready;
}

} // namespace GameCore::AI::Operation

// Linux XP2 RVA 0x214f330
bool GameCore::AI::Operation::Operation::IsWarReady() const { return m_warReady.get(); }

// Linux XP2 RVA 0x2702c30
bool GameCore::AI::Operation::Operation::IsEmergencyOperation() const { return m_isEmergency.get(); }

// Linux XP2 RVA 0x214ef60
const GameCore::AI::Operation::OperationDef & GameCore::AI::Operation::Operation::GetOpDef() const { return m_opDefinition.get(); }

// Linux XP2 RVA 0x214ee50
int GameCore::AI::Operation::Operation::GetCombatStrength() const { return m_opStrength.get(); }

// Linux XP2 RVA 0x2702cf0
int GameCore::AI::Operation::Operation::GetTargetStrength() const { return m_targetStrength.get(); }

namespace GameCore::AI::Operation {

// Linux XP2 RVA 0x215c8c0
void Operation::InitArchive() {
    const Player::ComponentID key{m_player ? m_player->GetID() : PlayerTypes::NO_PLAYER, m_controlId.get(), Player::ComponentID::AI_OPERATION};
    m_syncArchive.SetID(key.GetBits());
}

// Linux XP2 RVA 0x206dfc0
const GameCore::PlotCoord & Operation::GetTargetPoint() const {
    return m_target.get().Location;
}

// Linux XP2 RVA 0x2702c80
bool Operation::HasBackupTarget() const {
    return m_backupTarget.get().Location.IsValid() && m_backupTarget.get().TargetType == m_target.get().TargetType;
}

// Linux XP2 RVA 0x2163c80
void Operation::ClearBackupTarget() {
    m_backupTarget.edit().Enemy = PlayerTypes{-1};
    m_backupTarget.edit().Location = PlotCoord{};
    m_backupTarget.edit().Rally = PlotCoord{};
    m_backupTarget.edit().TargetType = AiTargetType{-1};
}

// Linux XP2 RVA 0x2162610
void Operation::SetTargetAndRallyPoints(const GameCore::PlotCoord & target, const GameCore::PlotCoord & rally) {
    m_target.edit().Location = target;
    m_rallyPoint = rally;
    for (auto& team : m_teams.edit()) {
        team.SetRallyPoint(m_rallyPoint.get());
        team.SetTargetPoint(m_target.get().Location);
    }
}

} // namespace GameCore::AI::Operation
