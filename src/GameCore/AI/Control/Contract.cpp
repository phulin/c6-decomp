#include "FixedPointT.inl"
#include "Serialization/FieldStreams.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/InvalidID.hpp"
#include "AutoVariable/Functions.hpp"
#include "GameCore/AI/Control/Contract.inl"
#include "FAutoArchive.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/Handle.inl"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include <utility>
#include "GameCore/AI/Control/CivicResearchContract.hpp"
#include "GameCore/AI/Control/DiplomaticActionContract.hpp"
#include "GameCore/AI/Control/PurchasePlotContract.hpp"
#include "GameCore/AI/Control/TechResearchContract.hpp"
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

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x20185c0
Contract::Contract()
    : m_syncArchive(*this, "Control::Contract", AutoVariable::GetSyncManager()),
      m_status("m_status", m_syncArchive, ContractProgress::CP_INVALID, false),
      m_priority("m_priority", m_syncArchive, 0, false),
      m_timeLimit("m_timeLimit", m_syncArchive, -1, false),
      m_timeEstimate("m_timeEstimate", m_syncArchive, -1, false),
      m_id("m_id", m_syncArchive, INVALID_ID, false),
      m_owner("m_owner", m_syncArchive, INVALID_ID, false),
      m_player("m_player", m_syncArchive, PlayerTypes::NO_PLAYER, false),
      m_extraPresentValue("m_extraPresentValue", m_syncArchive, FixedPoint(0), false),
      m_numHandles(0) {}

// Linux XP2 RVA 0x2018960
// Linux XP2 RVA 0x2018ac0
Contract::~Contract() {
    if (m_player != PlayerTypes::NO_PLAYER && Player::Manager::GetInstance().IsValid(m_player.get()))
        Context::Globals::GetPlayer(m_player.get()).GetAiControlManager().RemoveContract(m_id.get());
}

// Linux XP2 RVA 0x20182e0
Handle::Handle() {
    m_contract = nullptr;
    m_player = static_cast<PlayerTypes>(-1);
    m_id = UINT32_MAX;
}

// Linux XP2 RVA 0x20182f0
Handle::~Handle() {
    Release();
    m_player = PlayerTypes::NO_PLAYER;
    m_id = UINT32_MAX;
}

// Linux XP2 RVA 0x20183c0
Handle::Handle(GameCore::AI::Control::Handle && other)
    : m_contract(nullptr), m_player(PlayerTypes::NO_PLAYER), m_id(UINT32_MAX) {
    *this = std::move(other);
}

// Linux XP2 RVA 0x20184a0
void Handle::InitializePostLoad() {
    if (!m_contract) Subscribe(m_player, m_id);
}

// Linux XP2 RVA 0x2018310
void Handle::Release() {
    bool alreadyDeleted = !Player::Manager::HasInstance();
    if (m_player != PlayerTypes::NO_PLAYER &&
        (alreadyDeleted || !Player::Manager::GetInstance().IsValid(m_player))) {
        m_contract = nullptr;
        m_player = PlayerTypes::NO_PLAYER;
        m_id = UINT32_MAX;
        return;
    }
    if (m_player != PlayerTypes::NO_PLAYER && !alreadyDeleted) {
        const Manager& controlManager = Context::Globals::GetPlayer(m_player).GetAiControlManager();
        if (!controlManager.IsInitialized()) {
            alreadyDeleted = true;
        } else if (!controlManager.CheckContract(m_id)) {
            alreadyDeleted = true;
            m_contract = nullptr;
        }
    }
    if (!alreadyDeleted && m_contract && m_contract->RemoveHandle()) {
        delete m_contract;
        m_contract = nullptr;
    }
    m_contract = nullptr;
    m_player = PlayerTypes::NO_PLAYER;
    m_id = UINT32_MAX;
}

// Linux XP2 RVA 0x2018430
void Handle::Subscribe(Contract* contract) {
    Release();
    if (contract) {
        contract->AddHandle();
        m_contract = contract;
        m_player = contract->GetPlayer();
        m_id = contract->GetId();
    }
}

// Linux XP2 RVA 0x20184c0
void Handle::Subscribe(PlayerTypes player, IDType id) {
    Release();
    if (player != PlayerTypes::NO_PLAYER) {
        if (auto* contract = Context::Globals::GetPlayer(player).GetAiControlManager().FindContract(id)) {
            Subscribe(contract);
            return;
        }
    }
    m_player = player;
    m_id = id;
}

// Linux XP2 RVA 0x2018510
Contract* Handle::get() {
    if (!m_contract && m_player != PlayerTypes::NO_PLAYER) {
        Subscribe(Context::Globals::GetPlayer(m_player).GetAiControlManager().FindContract(m_id));
    }
    return m_contract;
}

// Linux XP2 RVA 0x1fe3a80
GameCore::AI::Control::Contract * Handle::operator->() {
    return get();
}

// Linux XP2 RVA 0x1fe4900
const GameCore::AI::Control::Contract * Handle::operator->() const {
    return get();
}

// Linux XP2 RVA 0x2018550
const GameCore::AI::Control::Contract * Handle::get() const {
    return m_contract;
}

// Linux XP2 RVA 0x2018410
Handle::Handle(const GameCore::AI::Control::Handle & other)
    : m_contract(nullptr), m_player(other.m_player), m_id(other.m_id) {
    Subscribe(other.m_contract);
}

// Linux XP2 RVA 0x20183e0
GameCore::AI::Control::Handle & Handle::operator=(GameCore::AI::Control::Handle && rhs) {
    std::swap(m_contract, rhs.m_contract);
    std::swap(m_player, rhs.m_player);
    std::swap(m_id, rhs.m_id);
    return *this;
}

// Linux XP2 RVA 0x2018470
GameCore::AI::Control::Handle & Handle::operator=(const GameCore::AI::Control::Handle & rhs) {
    if (this != &rhs) {
        m_player = rhs.m_player;
        m_id = rhs.m_id;
        Subscribe(rhs.m_contract);
    }
    return *this;
}

} // namespace GameCore::AI::Control

// Linux XP2 RVA 0x200dbd0
void GameCore::AI::Control::Contract::InitializePostLoad() {
}

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200dc60
IDType Contract::GetOwner() const { return m_owner.get(); }

// Linux XP2 RVA 0x1fe48c0
Contract::ContractProgress Contract::GetProgress() const { return m_status.get(); }

// Linux XP2 RVA 0x1fe48e0
FixedPoint Contract::GetPresentValue() const { return m_extraPresentValue.get(); }

// Linux XP2 RVA 0x200dc00
void Contract::SetPresentValue(FixedPoint value) { m_extraPresentValue = value; }

// Linux XP2 RVA 0x2019140
void Contract::Claim(IDType owner) {
    m_status = ContractProgress::CP_CLAIMED;
    m_owner = owner;
}

// Linux XP2 RVA 0x2018b80
void Contract::InitArchive() {
    const int32 contractId = (static_cast<unsigned int>(m_contractType) << 16) |
                             (m_id.get() & 0xffffu);
    m_syncArchive.SetID(Player::ComponentID(m_player.get(), contractId, Player::ComponentID::AI_CONTRACT).GetBits());
}

// Linux XP2 RVA 0x2018ae0
Handle Contract::InitializeBase(PlayerTypes player, IDType systemOwner, int priority) {
    m_player = player;
    Claim(systemOwner);
    m_priority = priority;
    m_timeLimit = -1;
    InitArchive();
    Handle handle;
    handle.Subscribe(this);
    return handle;
}

// Linux XP2 RVA 0x1fe3a90
void Contract::FailContract() { m_status = ContractProgress::CP_FAILED; }

// Linux XP2 RVA 0x1fe4b80
void Contract::CancelContract() { m_status = ContractProgress::CP_CANCELLED; }

// Linux XP2 RVA 0x200dc40
void Contract::SetStatus(GameCore::AI::Control::Contract::ContractProgress status) {
    m_status = status;
}

// Linux XP2 RVA 0x200dcc0
void Contract::SetEstimate(int estimate) {
    m_timeEstimate = estimate;
}

// Linux XP2 RVA 0x200df40
void Contract::CompleteContract() {
    m_status = ContractProgress::CP_COMPLETED;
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
    m_status = ContractProgress::CP_SUBMITTED;
}

// Linux XP2 RVA 0x2021310
void Contract::MarkContractAccepted() {
    m_status = ContractProgress::CP_ACCEPTED;
}

// Linux XP2 RVA 0x2702bf0
void Contract::SetTimeLimit(int limit) {
    m_timeLimit = limit;
}

template void Contract::LogContract<Religious>(GameCore::Interfaces::ILogFile1*, const Religious&) const;

// Linux XP2 RVA 0x1fe4c00
template const UnitRequestContract* Handle::As<UnitRequestContract>() const;
// Linux XP2 RVA 0x26d1670
template const TechResearchContract* Handle::As<TechResearchContract>() const;
// Linux XP2 RVA 0x26d1690
template const CivicResearchContract* Handle::As<CivicResearchContract>() const;
// Linux XP2 RVA 0x26d16b0
template TechResearchContract* Handle::As<TechResearchContract>();
// Linux XP2 RVA 0x26d1760
template CivicResearchContract* Handle::As<CivicResearchContract>();
// Linux XP2 RVA 0x26e0200
template const PurchasePlotContract* Handle::As<PurchasePlotContract>() const;
// Linux XP2 RVA 0x26e0210
template PurchasePlotContract* Handle::As<PurchasePlotContract>();
// Linux XP2 RVA 0x2702ed0
template DiplomaticActionContract* Handle::As<DiplomaticActionContract>();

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
    stream >> version;
    stream >> m_status;
    stream >> m_player;
    stream >> m_priority;
    Serialization::ReadVersioned(stream, m_timeLimit, version, 3, -1);
    Serialization::ReadVersioned(stream, m_timeEstimate, version, 2, -1);
    stream >> m_id;
    stream >> m_owner;
    stream >> m_extraPresentValue;
    InitArchive();
}

// Linux XP2 RVA 0x2018cc0
void Contract::Write(Serialization::OStream& stream) const {
    const uint version = 3;
    stream << version;
    stream << m_status;
    stream << m_player;
    stream << m_priority;
    stream << m_timeLimit;
    stream << m_timeEstimate;
    stream << m_id;
    stream << m_owner;
    stream << m_extraPresentValue;
}

} // namespace GameCore::AI::Control

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x2018d60
Serialization::OStream& operator<<(Serialization::OStream& out, const Contract::ContractProgress& status) {
    out << static_cast<int>(status);
    return out;
}

// Linux XP2 RVA 0x2018d90
Serialization::IStream& operator>>(Serialization::IStream& in, Contract::ContractProgress& status) {
    int value;
    in >> value;
    status = static_cast<Contract::ContractProgress>(value);
    return in;
}

} // namespace GameCore::AI::Control

namespace Serialization {

// Linux XP2 RVA 0x2018210
OStream& operator<<(OStream& out, const GameCore::AI::Control::Contract& contract) {
    contract.Write(out);
    return out;
}

// Linux XP2 RVA 0x2018230
IStream& operator>>(IStream& in, GameCore::AI::Control::Contract& contract) {
    contract.Read(in);
    return in;
}

} // namespace Serialization

namespace GameCore::AI::Control {

static const char* const progressNames[] = {
    "INVALID", "CLAIMED", "SUBMITTED", "ACCEPTED", "FAILED", "IN PROGRESS", "CANCELLED", "COMPLETED"
};

// Linux XP2 RVA 0x2018bd0
const char* Contract::GetStatusString(ContractProgress progress) const {
    return progressNames[static_cast<int>(progress)];
}

} // namespace GameCore::AI::Control
