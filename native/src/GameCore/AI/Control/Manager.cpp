#include "GameCore/Player/ComponentID.hpp"
#include "RecycledIDContainer.inl"
#include "Types/Vector.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/Callbacks.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Control/Instance.hpp"
#include "GameCore/AI/Control/UnitEvaluator.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/RegionEvaluator.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/BarbarianAttackForce.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definition/BarbarianTribe_MapCondition.hpp"
#include "GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/ISignal.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x201d690
Manager::~Manager() {
    Uninitialize();
}

} // namespace GameCore::AI::Control

// Linux XP2 RVA 0x2018e10
bool GameCore::AI::Control::Manager::IsInitialized() const { return m_bInitialized.get(); }

// Linux XP2 RVA 0x2a0d560
bool GameCore::AI::Control::Manager::HasOutOfTurnProcessing() const { return m_hasOutOfTurnProcessing.get(); }

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x201dbd0
void Manager::InitArchive() {
    m_syncArchive.SetID(m_player->IsParticipant()
        ? Player::ComponentID{m_player->GetID(), 0, Player::ComponentID::AI_CONTROL_MANAGER}.GetBits()
        : UINT32_MAX);
    m_activationFunctions.clear();
    m_turnFunctions.clear();
    m_deactivationFunctions.clear();
}

// Linux XP2 RVA 0x201f0e0
void Manager::DirectlyAddContract(GameCore::AI::Control::Contract * contract) {
    if (contract) m_managedContracts.push_back(contract);
}

// Linux XP2 RVA 0x201e5e0
GameCore::AI::Control::Instance * Manager::Find(GameCore::IDType id) {
    auto* controller = m_controllers.Find(id);
    return controller && controller->GetID() == id ? controller : nullptr;
}

// Linux XP2 RVA 0x201e620
const GameCore::AI::Control::Instance * Manager::Find(GameCore::IDType id) const {
    auto* controller = m_controllers.Find(id);
    return controller && controller->GetID() == id ? controller : nullptr;
}

} // namespace GameCore::AI::Control
