#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityAIManager.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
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
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include <algorithm>

namespace GameCore::AI {

static const int CurrentVersion = 2;

// Linux XP2 RVA 0x1fcf640
CityManager::CityManager(GameCore::Player::Instance * pkPlayer)
    : m_pkPlayer(pkPlayer), m_eState(InitializationState::UNINITIALIZED) {}

// Linux XP2 RVA 0x1fcf740
void CityManager::Initialize(GameCore::Player::Instance * pkPlayer) {
    m_eState = InitializationState::INITIALIZING;
    m_cityAis.Clear();
    m_pkPlayer = pkPlayer;

    m_turnActivatedSignal = m_pkPlayer->GetSignals().OnTurnActivate.Subscribe(
        Message::Slot(this, &CityManager::DoTurnActivate));
    m_turnSignal = m_pkPlayer->GetSignals().OnDoTurn.Subscribe(
        Message::Slot(this, &CityManager::DoTurn));
    m_turnDeactivatedSignal = m_pkPlayer->GetSignals().OnDoTurnDeactivate.Subscribe(
        Message::Slot(this, &CityManager::DoTurnDeactivate));
    m_startTurnSignal = m_pkPlayer->GetSignals().OnStartNewTurn.Subscribe(
        Message::Slot(this, &CityManager::StartTurn));
    m_offTurnSignal = m_pkPlayer->GetSignals().OnOffTurnProcessing.Subscribe(
        Message::Slot(this, &CityManager::DoOffTurn));

    m_cityYieldsCalculated = false;
    m_eState = InitializationState::INITIALIZED;
}

// Linux XP2 RVA 0x1fcfe00
void CityManager::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    for (auto& build : m_cityAis) build.AddPlayerAgenda(agenda);
}

// Linux XP2 RVA 0x1fcfe90
void CityManager::Uninitialize() {
    m_eState = InitializationState::UNINITIALIZING;
    m_pkPlayer->GetSignals().OnDoTurn.Unsubscribe(m_turnSignal);
    m_pkPlayer->GetSignals().OnTurnActivate.Unsubscribe(m_turnActivatedSignal);
    m_pkPlayer->GetSignals().OnDoTurnDeactivate.Unsubscribe(m_turnDeactivatedSignal);
    m_pkPlayer->GetSignals().OnStartNewTurn.Unsubscribe(m_startTurnSignal);
    m_pkPlayer->GetSignals().OnOffTurnProcessing.Unsubscribe(m_offTurnSignal);
    m_eState = InitializationState::UNINITIALIZED;
}

// Linux XP2 RVA 0x1fcff70
GameCore::AI::CityBuild * CityManager::Find(GameCore::IDType id) {
    return m_cityAis.Find(id);
}

// Linux XP2 RVA 0x1fcff80
void CityManager::Destroy(GameCore::AI::CityBuild * ai) {
    if (ai) {
        GameCore::IDType id = ai->m_cityAiID.get();
        m_cityAis.Remove(id);
    }
}

// Linux XP2 RVA 0x1fcff20
GameCore::AI::CityBuild * CityManager::Create() {
    GameCore::AI::CityBuild * cityAi = nullptr;
    if (IsInitialized()) {
        GameCore::IDType cityId = m_cityAis.Add(&cityAi);
        cityAi->m_cityAiID = cityId;
    }
    return cityAi;
}

// Linux XP2 RVA 0x1fcf9f0
void CityManager::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    if (firstActivation) {
        for (auto& cityAi : m_cityAis) cityAi.DoTurnActivate(priority, firstActivation);
    }
}

// Linux XP2 RVA 0x1fcfa90
bool CityManager::DoTurn(GameCore::AI::Control::ControlPriority priority) {
    for (auto& cityAi : m_cityAis) cityAi.DoTurn(priority);
    return true;
}

// Linux XP2 RVA 0x1fcfb20
void CityManager::DoTurnDeactivate(GameCore::AI::Control::ControlPriority priority) {
    for (auto& cityAi : m_cityAis) cityAi.DoTurnDeactivate(priority);
}

// Linux XP2 RVA 0x1fcf530
void CityManager::Write(::Serialization::OStream & stream) const {
    stream << CurrentVersion;
    GameCore::PlayerTypes playerId = m_pkPlayer->GetID();
    stream << playerId;
    stream << m_cityAis;
}

// Linux XP2 RVA 0x1fcf5a0
void CityManager::Read(::Serialization::IStream & stream) {
    int iVersion;
    stream >> iVersion;
    GameCore::PlayerTypes playerId;
    const GameCore::PlayerTypes defaultPlayer = static_cast<GameCore::PlayerTypes>(-1);
    Serialization::ReadVersioned(stream, playerId, iVersion, 2,
        m_pkPlayer ? m_pkPlayer->GetID() : defaultPlayer);
    GameCore::Player::Instance * player;
    if (playerId != static_cast<GameCore::PlayerTypes>(-1)) {
        player = &GameCore::Player::Manager::GetInstance().GetPlayer(playerId);
        m_pkPlayer = player;
    } else {
        player = m_pkPlayer;
    }
    if (!player) {
        stream >> m_cityAis;
        return;
    }
    Initialize(player);
    stream >> m_cityAis;
}

// Linux XP2 RVA 0x1fd0030
FAutoArchive * CityManager::CreateCityBuildAi(
    FAutoArchiveHeader & archiveHeader, ::Serialization::IStream & archiveData) {
    const GameCore::Player::ComponentID cityAiID(archiveHeader.GetID());
    GameCore::Player::Instance & player =
        GameCore::Context::Globals::GetPlayer(cityAiID.GetPlayer());
    GameCore::AI::CityManager & cityAiManager = player.GetCityManager();
    GameCore::AI::CityBuild * cityBuild = cityAiManager.m_cityAis.AddAt(cityAiID.GetID());
    if (cityBuild) {
        cityBuild->GetAutoArchive().load(archiveData);
        cityBuild->PostAutoArchiveCreate();
        return &cityBuild->GetAutoArchive();
    }
    return nullptr;
}

// Linux XP2 RVA 0x1fd00c0
bool CityManager::DestroyCityBuildAi(FAutoArchiveHeader & destroyArchive) {
    const GameCore::Player::ComponentID cityAiID(destroyArchive.GetID());
    GameCore::Player::Instance & player =
        GameCore::Context::Globals::GetPlayer(cityAiID.GetPlayer());
    GameCore::AI::CityManager & cityAiManager = player.GetCityManager();
    if (!cityAiManager.m_cityAis.Find(cityAiID.GetID())) return false;
    cityAiManager.m_cityAis.Remove(cityAiID.GetID());
    return true;
}

// Linux XP2 RVA 0x1fcfbb0
bool CityManager::StartTurn(GameCore::AI::Control::ControlPriority priority) {
    for (auto& cityAi : m_cityAis) {
        cityAi.m_doneOffTurn = false;
        cityAi.m_threadedEvaluator.ResetTurn();
    }
    m_cityYieldsCalculated = false;
    return true;
}

// Linux XP2 RVA 0x1fcfc60
GameCore::AI::OffTurnProcessingStatus CityManager::DoOffTurn(
    GameCore::AI::ShouldContinueFunction shouldContinue) {
    GameCore::AI::OffTurnProcessingStatus status =
        GameCore::AI::OffTurnProcessingStatus::NOT_PROCESSED;
    bool doneOffTurn = true;
    for (const auto& cityAi : m_cityAis)
        doneOffTurn &= cityAi.HasAnalyzedSurroundings();
    if (doneOffTurn) return status;
    if (!m_cityYieldsCalculated) {
        for (auto& cityAi : m_cityAis) cityAi.CalculateYields();
        m_cityYieldsCalculated = true;
    }
    for (auto& cityAi : m_cityAis) {
        status = std::max(cityAi.DoOffTurn(shouldContinue), status);
    }
    return status;
}

CityManager::~CityManager() = default;
}

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Reconstruction/inc/GameEffects/Serialization/Functions.hpp"

namespace Serialization {

// Linux XP2 RVA 0x1fcf510
::Serialization::OStream & operator<<(::Serialization::OStream & stream, const GameCore::AI::CityManager & manager) {
    manager.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x1fcf580
::Serialization::IStream & operator>>(::Serialization::IStream & stream, GameCore::AI::CityManager & manager) {
    manager.Read(stream);
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {

// Linux XP2 RVA 0x1fcffa0
bool CityManager::IsDoneOffTurn() const {
    bool doneOffTurn = true;
    for (const auto& cityAi : m_cityAis)
        doneOffTurn &= cityAi.HasAnalyzedSurroundings();
    return doneOffTurn;
}

} // namespace GameCore::AI
