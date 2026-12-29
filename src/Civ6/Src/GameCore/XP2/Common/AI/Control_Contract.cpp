#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Reconstruction/auto/Serialization/Functions.inl"

#include "Reconstruction/inc/GameCore/AI/Control/Functions.hpp"
namespace GameCore::AI::Control {
inline Serialization::OStream& operator<<(Serialization::OStream& out, const Contract::ContractProgress& status) {
    out << static_cast<int>(status);
    return out;
}
}
namespace GameCore::AI::Control {
inline Serialization::IStream& operator>>(Serialization::IStream& in, Contract::ContractProgress& status) {
    int value;
    in >> value;
    status = static_cast<Contract::ContractProgress>(value);
    return in;
}
}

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

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x2018560
AutoVariableString Handle::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("Player %i, Contract %i", m_player, m_id);
    return text;
}

} // namespace GameCore::AI::Control

// Linux XP2 RVA 0x2018dc0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Control::Contract::ContractProgress & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x2018250
OStream& operator<<(OStream& stream, const GameCore::AI::Control::Handle& value) {
    const int version = 1;
    stream << version;
    stream << value.m_player;
    stream << value.m_id;
    return stream;
}

// Linux XP2 RVA 0x20182a0
IStream& operator>>(IStream& stream, GameCore::AI::Control::Handle& value) {
    int version;
    stream >> version;
    stream >> value.m_player;
    stream >> value.m_id;
    return stream;
}

} // namespace Serialization

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x2018b80
void Contract::InitArchive() {
    const int32 contractId = (static_cast<unsigned int>(m_contractType) << 16) |
                             (m_id.get() & 0xffffu);
    m_syncArchive.SetID(Player::ComponentID(m_player.get(), contractId, Player::ComponentID::AI_CONTRACT).GetBits());
}

} // namespace GameCore::AI::Control
