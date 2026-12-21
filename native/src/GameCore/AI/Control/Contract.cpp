#include "Serialization/FieldStreams.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/AI/Control/Contract.hpp"
#include "FAutoArchive.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/Economic.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Barbarian/ClansManager.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/MutuallyExclusiveBuilding.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/ISignal.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x200dbd0
void GameCore::AI::Control::Contract::InitializePostLoad() {
}

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x1fe3a90
void Contract::FailContract() { m_status.edit() = ContractProgress::CP_FAILED; }

// Linux XP2 RVA 0x1fe4b80
void Contract::CancelContract() { m_status.edit() = ContractProgress::CP_CANCELLED; }

// Linux XP2 RVA 0x200dc40
void Contract::SetStatus(GameCore::AI::Control::Contract::ContractProgress status) {
    m_status.edit() = status;
}

// Linux XP2 RVA 0x200dcc0
void Contract::SetEstimate(int estimate) {
    m_timeEstimate.edit() = estimate;
}

// Linux XP2 RVA 0x200df40
void Contract::CompleteContract() {
    m_status.edit() = ContractProgress::CP_COMPLETED;
}

// Linux XP2 RVA 0x200e5c0
bool Contract::Execute(GameCore::AI::CultureAi & controller) {
    return Execute<CultureAi>(controller);
}

// Linux XP2 RVA 0x200e5d0
bool Contract::Execute(GameCore::AI::Diplomatic & controller) {
    return Execute<Diplomatic>(controller);
}

// Linux XP2 RVA 0x200e5e0
bool Contract::Execute(GameCore::AI::Research & controller) {
    return Execute<Research>(controller);
}

// Linux XP2 RVA 0x200e5f0
bool Contract::Update(const GameCore::AI::CultureAi & controller) {
    return Update<CultureAi>(controller);
}

// Linux XP2 RVA 0x200e600
bool Contract::Update(const GameCore::AI::Diplomatic & controller) {
    return Update<Diplomatic>(controller);
}

// Linux XP2 RVA 0x200e610
bool Contract::Update(const GameCore::AI::Research & controller) {
    return Update<Research>(controller);
}

// Linux XP2 RVA 0x200e620
bool Contract::Validate(const GameCore::AI::CultureAi & controller) const {
    return Validate<CultureAi>(controller);
}

// Linux XP2 RVA 0x200e630
bool Contract::Validate(const GameCore::AI::Diplomatic & controller) const {
    return Validate<Diplomatic>(controller);
}

// Linux XP2 RVA 0x200e640
bool Contract::Validate(const GameCore::AI::Research & controller) const {
    return Validate<Research>(controller);
}

// Linux XP2 RVA 0x200e650
void Contract::LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::Research & controller) const {
    LogContract<Research>(log, controller);
}

// Linux XP2 RVA 0x200e6c0
bool Contract::Execute(GameCore::AI::CityBuild & controller) {
    return Execute<CityBuild>(controller);
}

// Linux XP2 RVA 0x200e6d0
bool Contract::Execute(GameCore::AI::Economic & controller) {
    return Execute<Economic>(controller);
}

// Linux XP2 RVA 0x200e6e0
bool Contract::Execute(GameCore::AI::Religious & controller) {
    return Execute<Religious>(controller);
}

// Linux XP2 RVA 0x200e6f0
bool Contract::Update(const GameCore::AI::CityBuild & controller) {
    return Update<CityBuild>(controller);
}

// Linux XP2 RVA 0x200e700
bool Contract::Update(const GameCore::AI::Economic & controller) {
    return Update<Economic>(controller);
}

// Linux XP2 RVA 0x200e710
bool Contract::Update(const GameCore::AI::Religious & controller) {
    return Update<Religious>(controller);
}

// Linux XP2 RVA 0x200e720
bool Contract::Validate(const GameCore::AI::CityBuild & controller) const {
    return Validate<CityBuild>(controller);
}

// Linux XP2 RVA 0x200e730
bool Contract::Validate(const GameCore::AI::Economic & controller) const {
    return Validate<Economic>(controller);
}

// Linux XP2 RVA 0x200e740
bool Contract::Validate(const GameCore::AI::Religious & controller) const {
    return Validate<Religious>(controller);
}

// Linux XP2 RVA 0x200e750
void Contract::LogContract(GameCore::Interfaces::ILogFile1 * log, const GameCore::AI::CityBuild & controller) const {
    LogContract<CityBuild>(log, controller);
}

// Linux XP2 RVA 0x2018e00
void Contract::AddHandle() {
    ++m_numHandles;
}

// Linux XP2 RVA 0x2018e20
bool Contract::RemoveHandle() {
    return --m_numHandles == 0;
}

// Linux XP2 RVA 0x201cd30
FAutoArchive & Contract::GetAutoArchive() {
    return m_syncArchive;
}

// Linux XP2 RVA 0x2021200
void Contract::SubmitContract() {
    m_status.edit() = ContractProgress::CP_SUBMITTED;
}

// Linux XP2 RVA 0x2021310
void Contract::MarkContractAccepted() {
    m_status.edit() = ContractProgress::CP_ACCEPTED;
}

// Linux XP2 RVA 0x2702bf0
void Contract::SetTimeLimit(int limit) {
    m_timeLimit.edit() = limit;
}

} // namespace GameCore::AI::Control

// Linux XP2 RVA 0x1fe5790
int GameCore::AI::Control::Contract::GetPriority() const { return m_priority.get(); }

// Linux XP2 RVA 0x200dcf0
int GameCore::AI::Control::Contract::GetTimeLimit() const { return m_timeLimit.get(); }

// Linux XP2 RVA 0x26db260
int GameCore::AI::Control::Contract::TimeEstimate() const { return m_timeEstimate.get(); }

// Linux XP2 RVA 0x200d8d0
GameCore::PlayerTypes GameCore::AI::Control::Contract::GetPlayer() const { return m_player.get(); }

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x2018be0
void Contract::Read(Serialization::IStream& stream) {
    unsigned version;
    stream >> version >> m_status >> m_player >> m_priority;
    Serialization::ReadVersioned(stream, m_timeLimit, version, 3, -1);
    Serialization::ReadVersioned(stream, m_timeEstimate, version, 2, -1);
    stream >> m_id >> m_owner >> m_extraPresentValue;
    InitArchive();
}

// Linux XP2 RVA 0x2018cc0
void Contract::Write(Serialization::OStream& stream) const {
    stream << 3u << m_status << m_player << m_priority << m_timeLimit << m_timeEstimate
           << m_id << m_owner << m_extraPresentValue;
}

} // namespace GameCore::AI::Control
