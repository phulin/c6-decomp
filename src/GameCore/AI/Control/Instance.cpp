#include "Serialization/FieldStreams.inl"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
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
#include "GameCore/Definitions/Functions.hpp"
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
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/AI/Control/Instance.hpp"
#include "GameCore/AI/Control/Callbacks.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2020dd0
void GameCore::AI::Control::Instance::MarkForDestroy() {
    this->m_destroy = true;
}

// Linux XP2 RVA 0x2020df0
bool GameCore::AI::Control::Instance::ShouldDestroy() const {
    return m_destroy;
}

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x201cee0
Instance::Instance()
    : m_id(UINT32_MAX),
      m_runPriority(ControlPriority::CP_LOW_PRIORITY),
      m_recruitPriority(ControlPriority::CP_LOW_PRIORITY),
      m_destroy(false),
      m_callbacks(nullptr) {}

// Linux XP2 RVA 0x201cf10
Instance::~Instance() = default;

// Linux XP2 RVA 0x201cf20
bool Instance::Initialize(GameCore::IDType id, Callbacks* functionoid) {
    if (id != UINT32_MAX && functionoid != nullptr) {
        m_id = id;
        m_callbacks = functionoid;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x200df60
GameCore::IDType Instance::GetID() const {
    return m_id;
}

// Linux XP2 RVA 0x2020dc0
bool Instance::IsValid() const {
    return m_callbacks != nullptr;
}

// Linux XP2 RVA 0x200dc90
Callbacks& Instance::GetCallbacks() const {
    return *m_callbacks;
}

// Linux XP2 RVA 0x213c870
void Instance::SetRunPriority(ControlPriority priority) {
    m_runPriority = priority;
    m_recruitPriority = priority;
}

} // namespace GameCore::AI::Control

// Linux XP2 RVA 0x2021440
GameCore::AI::Control::ControlPriority GameCore::AI::Control::Instance::GetRecruitPriority() const { return m_recruitPriority; }

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x201ce70
void Instance::Read(Serialization::IStream& stream) {
    unsigned version;
    int priority;
    stream >> version;
    stream >> m_id;
    stream >> priority;
    m_runPriority = static_cast<ControlPriority>(priority);
    Serialization::ReadVersioned(stream, m_recruitPriority, version, 2, ControlPriority::CP_MEDIUM_PRIORITY);
}

// Linux XP2 RVA 0x201ce00
void Instance::Write(Serialization::OStream& stream) const {
    stream << 2u;
    stream << m_id;
    stream << m_runPriority;
    stream << m_recruitPriority;
}

} // namespace GameCore::AI::Control
