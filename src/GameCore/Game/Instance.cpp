#include "GameCore/RandomAccess.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Message/SignalBase/CollectorDefault.hpp"
#include "GameCore/Message/Functions.inl"
#include "AutoVariable/Functions.hpp"
#include "GameCore/Lua/GameSignals.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Game/Processor.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Game/Instance.inl"
#include "FAutoVariable.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Cache/Dispatcher.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/GameSpeed.hpp"
#include "GameCore/Definition/GameSpeed_Turn.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Diplomacy/Deal/Manager.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Formation/Movement.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Initializer.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Trade/Movement.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/AI/Functions.hpp"
#include "Platform/Memory.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Game/Component/IInstance.hpp"

// The shared GameEffects unit instantiates this signal destructor (0x241b350).
namespace GameCore::Message::SignalBase {
extern template ProtoSignal<void(), CollectorDefault<void>>::~ProtoSignal();
// Unit movement is also owned by GameEffects (0x243d170).
extern template ProtoSignal<void(Unit::Instance*, const PlotCoord&, const PlotCoord&),
                            CollectorDefault<void>>::~ProtoSignal();
} // namespace GameCore::Message::SignalBase

namespace GameCore::Game {

// Linux XP2 RVA 0x2660bf0
// Linux XP2 RVA 0x2660a70
Instance::~Instance() {
    delete m_pkAnalysisManager;
    delete m_pkPlayers;
    delete m_pkMap;
    delete m_pkGlobalAi;
    delete m_pkVictoryManager;
    delete m_pkFixedParameters;
    delete m_pkGameSummary;
}

// Linux XP2 RVA 0x26614e0
void Instance::InitializeComponents() {
    for (unsigned int i = 0; i < GetComponentCount(); ++i)
        EditComponentByIndex(i)->Initialize(this);
}

// Linux XP2 RVA 0x2661540
void Instance::UninitializeComponents() {
    for (auto count = GetComponentCount(); count > 0; --count)
        EditComponentByIndex(count - 1)->Uninitialize();
}

// Linux XP2 RVA 0x2667800
GameCore::GameSummary::Instance & Instance::EditGameSummary() {
    return *m_pkGameSummary;
}

// Linux XP2 RVA 0x2667a40
bool Instance::IsKindOf(uint uiType) const { return uiType == 0; }

// Linux XP2 RVA 0x2667a50
bool Instance::IsFinalKindOf(uint uiType) const { return uiType == 0; }

// Linux XP2 RVA 0x290d950
GameCore::GameSummary::Instance & Instance::GetGameSummary() {
    return *m_pkGameSummary;
}

// Linux XP2 RVA 0x2d7b500
const GameCore::GameSummary::Instance & Instance::GetGameSummary() const {
    return *m_pkGameSummary;
}

// Linux XP2 RVA 0x21043d0
const GameCore::AI::GlobalAi & Instance::GetGlobalAi() const {
    return *m_pkGlobalAi;
}

// Linux XP2 RVA 0x21043f0
bool Instance::HasGlobalAi() const {
    return m_pkGlobalAi != nullptr;
}

// Linux XP2 RVA 0x27a1060
const GameCore::Analysis::Manager & Instance::GetAnalysisManager() const {
    return *m_pkAnalysisManager;
}

// Linux XP2 RVA 0x2667830
GameCore::Analysis::Manager & Instance::EditAnalysisManager() {
    return *m_pkAnalysisManager;
}

// Linux XP2 RVA 0x2d7b4d0
const GameCore::Random & Instance::GetSyncRandom() const {
    return m_kSyncRandom.get();
}

// Linux XP2 RVA 0x2661cb0
bool Instance::IsTurnProcessing() const {
    return Game::Processor::IsTurnProcessing();
}

// Linux XP2 RVA 0x2661cc0
bool Instance::IsHumanFirstActivated() const {
    return Player::Processor::IsHumanFirstActivated();
}

// Linux XP2 RVA 0x2661cd0
int Instance::GetCurrentTurnPhase() const {
    return Phase::Processor::GetCurrentPhase();
}

// Linux XP2 RVA 0x2661d00
const char * Instance::GetCurrentTurnPhaseName() const {
    return Phase::Processor::GetPhaseName();
}

// Linux XP2 RVA 0x2661d20
const char * Instance::GetCurrentTurnSegmentName() const {
    return Phase::Processor::GetCurrentTurnSegmentName();
}

// Linux XP2 RVA 0x2661d10
GameCore::TurnSegmentTypes Instance::GetCurrentTurnSegment() const {
    return Phase::Processor::GetCurrentTurnSegment();
}

// Linux XP2 RVA 0x2661ce0
bool Instance::IsAllowStrategicCommands(GameCore::PlayerTypes ePlayer) {
    return Phase::Processor::IsAllowStrategicCommands(ePlayer);
}

// Linux XP2 RVA 0x2661cf0
bool Instance::IsAllowTacticalCommands(GameCore::PlayerTypes ePlayer) {
    return Phase::Processor::IsAllowTacticalCommands(ePlayer);
}

// Linux XP2 RVA 0x2661dc0
uint32 Instance::GetPhaseTimeLimitForPlayer(GameCore::PlayerTypes playerID, bool scaleOffTurn) {
    return Player::Processor::GetPhaseTimeLimitForPlayer(playerID, scaleOffTurn);
}

// Linux XP2 RVA 0x2661dd0
uint32 Instance::CountSeqHumanTurnsUntilPlayerTurn(GameCore::PlayerTypes playerID, bool onlyCountFinishedPlayers) {
    return Player::Processor::CountSeqHumanTurnsUntilPlayerTurn(playerID, onlyCountFinishedPlayers);
}

// Linux XP2 RVA 0x2661de0
uint32 Instance::GetBasePhaseTimeLimit() {
    return Phase::Processor::GetPhaseTimeLimit();
}

// Linux XP2 RVA 0x2661af0
GameCore::PlayerTypes Instance::GetLocalPlayer() const {
    return m_pkPlayers->GetLocalPlayer();
}

// Linux XP2 RVA 0x2661b00
GameCore::PlayerTypes Instance::GetLocalObserver() const {
    return m_pkPlayers->GetLocalObserver();
}

// Linux XP2 RVA 0x2661b10
bool Instance::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    return m_pkPlayers->ObserverCanSeePlayer(ePlayer);
}

// Linux XP2 RVA 0x2661ae0
GameCore::Player::Instance & Instance::GetPlayer(GameCore::PlayerTypes ePlayer) {
    return m_pkPlayers->GetPlayer(ePlayer);
}

// Linux XP2 RVA 0x2661b20
GameCore::Player::Instance & Instance::EditPlayer(GameCore::PlayerTypes ePlayer) {
    return m_pkPlayers->GetPlayer(ePlayer);
}

// Linux XP2 RVA 0x2661b30
const GameCore::Player::Instance & Instance::GetPlayer(GameCore::PlayerTypes ePlayer) const {
    return m_pkPlayers->GetPlayer(ePlayer);
}

// Linux XP2 RVA 0x2667730
GameCore::Player::Manager & Instance::EditPlayerManager() {
    return *m_pkPlayers;
}

// Linux XP2 RVA 0x24251c0
const GameCore::Player::Manager & Instance::GetPlayerManager() const {
    return *m_pkPlayers;
}

// Linux XP2 RVA 0x214f390
GameCore::Map::Instance & Instance::EditMap() {
    return *m_pkMap;
}

// Linux XP2 RVA 0x20de950
const GameCore::Game::GlobalParameters & Instance::GetParameters() {
    return *m_pkFixedParameters;
}

// Linux XP2 RVA 0x21043e0
GameCore::AI::GlobalAi & Instance::EditGlobalAi() {
    return *m_pkGlobalAi;
}

// Linux XP2 RVA 0x26677f0
GameCore::Game::VictoryManager & Instance::EditVictoryManager() {
    return *m_pkVictoryManager;
}

// Linux XP2 RVA 0x2003820
GameCore::Game::VictoryManager & Instance::GetVictoryManager() {
    return *m_pkVictoryManager;
}

// Linux XP2 RVA 0x242a320
const GameCore::Game::VictoryManager & Instance::GetVictoryManager() const {
    return *m_pkVictoryManager;
}

// Linux XP2 RVA 0x2661d30
GameEffects::Instance * Instance::GetGameEffects() {
    return m_GameEffects.get();
}

// Linux XP2 RVA 0x2661d40
const GameEffects::Instance * Instance::GetGameEffects() const {
    return m_GameEffects.get();
}

// Linux XP2 RVA 0x2661590
const GameCore::Context::Instance & Instance::GetParent() const {
    return *m_pkParent;
}

// Linux XP2 RVA 0x2660e70
GameCore::Context::Instance & Instance::EditParent() {
    return *m_pkParent;
}

// Linux XP2 RVA 0x289bdb0
bool Instance::IsGameStateLocked() const {
    return m_uiGameStateLock != 0;
}

// Linux XP2 RVA 0x2660620
const GameCore::Game::Instance & Instance::Get() {
    return *Context::Globals::GetGame();
}

// Linux XP2 RVA 0x2660630
GameCore::Game::Instance & Instance::Edit() {
    return *Context::Globals::GetGame();
}

// Linux XP2 RVA 0x2660640
bool Instance::IsInstanced() {
    return Context::Globals::GetGame() != nullptr;
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x1fe2220
GameCore::Map::Instance& GameCore::Game::Instance::GetMap() {
    return *m_pkMap;
}

// Linux XP2 RVA 0x2661530
bool GameCore::Game::Instance::IsInitialized() const { return m_Initialized; }

// Linux XP2 RVA 0x2167500
bool GameCore::Game::Instance::IsUninitializing() const { return m_Uninitializing; }

// Linux XP2 RVA 0x2425200
int GameCore::Game::Instance::GetMaxGameTurns() const { return m_iMaxTurns.get(); }

// Linux XP2 RVA 0x1fe4810
int GameCore::Game::Instance::GetCurrentGameTurn() const { return m_iCurrentTurn.get(); }

// Linux XP2 RVA 0x281b720
bool GameCore::Game::Instance::IsPaused() const { return m_gamePaused.get(); }

// Linux XP2 RVA 0x2421a60
const ::Data::TypedVariantMap & GameCore::Game::Instance::GetDynamicProperties() const { return m_kProperties.get(); }

// Linux XP2 RVA 0x2661e40
void GameCore::Game::Instance::DoBeginTurn() {}

// Linux XP2 RVA 0x26614d0
void GameCore::Game::Instance::OnMapInitialized(GameCore::Map::Instance *) {}

namespace GameCore::Game {

// Linux XP2 RVA 0x2660670
Instance::Instance(GameCore::Context::Instance * pkParent)
    : m_syncArchive(*this, AutoVariableString("Game::Instance"), AutoVariable::GetSyncManager()),
      m_iCurrentTurn(AutoVariableString("m_iCurrentTurn"), m_syncArchive, 1, false),
      m_iMaxTurns(AutoVariableString("m_iMaxTurns"), m_syncArchive, 0, false),
      m_kSyncRandom(AutoVariableString("m_kSyncRandom"), m_syncArchive),
      m_kKeyedParameters(AutoVariableString("m_kKeyedParameters"), m_syncArchive),
      m_kProperties(AutoVariableString("m_kProperties"), m_syncArchive),
      m_gamePaused(AutoVariableString("m_gamePaused"), m_syncArchive, false, false),
      m_pkPlayers(nullptr), m_pkMap(nullptr), m_pkGlobalAi(nullptr), m_pkVictoryManager(nullptr),
      m_pkGameSummary(nullptr), m_pkParent(pkParent), m_pkFixedParameters(nullptr),
      m_pkAnalysisManager(nullptr), m_uiGameStateLock(0), m_Initialized(false),
      m_Initializing(false), m_Uninitializing(false), m_autoPlayerGame(true) {
    m_kSyncRandom.edit().SetSynchronous(true);
    m_syncArchive.SetID(GameCore::Game::GameID(
        GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME).GetBits());
}

// Linux XP2 RVA 0x1fe5240
GameCore::IntRange Instance::GetRandNum(GameCore::IntRange iNum, const char * pszLog) {
    return m_kSyncRandom.edit().Get(iNum, pszLog);
}

// Linux XP2 RVA 0x2660c10
void Instance::CreateComponents() {
    m_pkFixedParameters = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Game_Instance.cpp", 167, 51, 0)
        GameCore::Game::GlobalParameters(nullptr);
    for (const auto& entry : m_kComponentRegistry) {
        AddComponent(entry.m_kCreator(), entry.m_szID.c_str());
    }
    m_pkPlayers = CreatePlayerManager();
    m_pkMap = CreateMap();
    m_pkMap->RegisterComponents();
    m_pkMap->CreateComponents();
    m_pkGlobalAi = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Game_Instance.cpp", 179, 51, 0)
        GameCore::AI::GlobalAi();
    m_pkVictoryManager = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Game_Instance.cpp", 180, 51, 0)
        GameCore::Game::VictoryManager();
    m_pkAnalysisManager = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Game_Instance.cpp", 181, 51, 0)
        GameCore::Analysis::Manager();
    m_pkGameSummary = new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Game_Instance.cpp", 182, 51, 0)
        GameCore::GameSummary::Instance(this);
    m_pkPlayers->CreateComponents();
}

// Linux XP2 RVA 0x2660e50
void Instance::RegisterComponents() {
    EditParent().RegisterComponents(0xbd0269ddu);
}

// Linux XP2 RVA 0x2660e80
uint Instance::RegisterComponent(const char * pszComponentName, GameCore::Game::CreateComponentFunc kFunc) {
    if (!pszComponentName) return UINT32_MAX;
    const uint uiComponentID = GameCore::Utilities::MakeHash(pszComponentName);
    auto itr = m_kComponentRegistry.begin();
    uint uiIndex = 0;
    for (; itr != m_kComponentRegistry.end(); ++itr, ++uiIndex) {
        if (itr->m_uiID == uiComponentID) break;
    }
    if (itr != m_kComponentRegistry.end()) {
        itr->m_uiID = uiComponentID;
        itr->m_szID = pszComponentName;
        itr->m_kCreator = kFunc;
    } else {
        ComponentEntry kEntry;
        kEntry.m_uiID = uiComponentID;
        kEntry.m_szID = pszComponentName;
        kEntry.m_kCreator = kFunc;
        uiIndex = m_kComponentRegistry.size();
        m_kComponentRegistry.push_back(std::move(kEntry));
    }
    return uiIndex;
}

// Linux XP2 RVA 0x2660fb0
void Instance::Reset() {
    if (m_Initialized) Uninitialize();
    Initialize();
}

// Linux XP2 RVA 0x2660fd0
void Instance::Uninitialize() {
    if (!m_Initialized) return;
    m_Uninitializing = true;
    m_Initialized = false;
    m_iCurrentTurn = 1;
    m_autoPlayerGame = true;
    UninitializeComponents();
    GameCore::Lua::GameSignals::Unsubscribe();
    m_kMapInitializedSignal.Unsubscribe();
    EditGlobalAi().Uninitialize();
    EditVictoryManager().Uninitialize();
    EditAnalysisManager().Uninitialize();
    m_GameEffects.reset();
    EditGameSummary().Uninitialize();
    GameCore::Diplomacy::Deal::Manager::Uninitialize();
    GameCore::Diplomacy::Manager::Uninitialize();
    GameCore::Game::Processor::Uninitialize();
    GameCore::Messages::Manager::Uninitialize();
    GameCore::Player::Operations::Manager::Uninitialize();
    GameCore::Combat::Manager::Uninitialize();
    GameCore::Trade::Movement::GetInstance().Uninitialize();
    GameCore::Formation::Movement::GetInstance().Uninitialize();
    EditPlayerManager().Uninitialize();
    EditMap().Uninitialize();
    GameCore::Rules::Manager::Get().Uninitialize();
    m_pkGameSignals.reset();
    m_kKeyedParameters.edit().Clear(nullptr);
    m_Uninitializing = false;
    m_uiGameStateLock = 0;
}

// Linux XP2 RVA 0x2661150
bool Instance::Initialize() {
    if (m_Initialized) return true;
    m_Initializing = true;
    m_uiGameStateLock = 0;
    EditSyncRandom().Lock();
    m_pkGameSignals.reset(new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Game_Instance.cpp", 261, 51, 0)
        GameCore::Game::Signals);
    m_GameEffects.reset(new GameEffects::Instance());
    m_pkFixedParameters->Initialize(m_pkParent->GetGameplayDatabase());
    GameCore::Game::Capabilities::Manager::Edit().Initialize(this);
    GameCore::Rules::Manager::Get().Initialize();
    m_iCurrentTurn = 1;
    m_iMaxTurns = CalculateMaxTurn();
    EditPlayerManager().Initialize();
    m_kMapInitializedSignal = GetSignals().OnMapInitialized.Subscribe(
        GameCore::Message::Slot<Instance, void, GameCore::Map::Instance*>(this, &Instance::OnMapInitialized));
    GameCore::Formation::Movement::GetInstance().Initialize();
    GameCore::Trade::Movement::GetInstance().Initialize();
    EditGlobalAi().Uninitialize();
    if (GameCore::AI::IsActive()) EditGlobalAi().Initialize();
    EditMap().Initialize();
    GameCore::Game::Processor::Initialize(this);
    GameCore::Messages::Manager::Initialize(this);
    GameCore::Diplomacy::Manager::Initialize(this);
    GameCore::Diplomacy::Deal::Manager::Initialize(this);
    GameCore::Player::Operations::Manager::Initialize();
    GameCore::Combat::Manager::Initialize(this);
    EditVictoryManager().Initialize();
    EditGameSummary().Initialize();
    GameCore::Lua::GameSignals::Subscribe();
    InitializeComponents();
    EditSyncRandom().Unlock();
    m_Initialized = true;
    m_Initializing = false;
    return true;
}

// Linux XP2 RVA 0x2661420
int Instance::CalculateMaxTurn() {
    const auto * pConfig = GameCore::Context::Globals::GetConfiguration();
    const auto turnLimit = pConfig->GetTurnLimitType();
    int maxTurns = 0;
    if (turnLimit == static_cast<GameCore::TurnLimitTypes>(-1) ||
        turnLimit == static_cast<GameCore::TurnLimitTypes>(0x809925deu)) return 0;
    if (turnLimit == static_cast<GameCore::TurnLimitTypes>(0x026a0850u)) {
        const int maxTurns = pConfig->GetMaxTurns();
        if (maxTurns > 0) return maxTurns;
    } else {
        const auto gameSpeed = pConfig->GetGameSpeedType();
        const auto& definitions = GameCore::Definitions::GetGameSpeedDefinitions();
        const auto * definition = definitions.Find(static_cast<unsigned int>(gameSpeed));
        if (definition) {
            const auto& turns = definition->GetGameSpeedTurnCollection();
            for (const auto * turn : turns) {
                if (turn) maxTurns += turn->GetTurnsPerIncrement();
            }
        }
    }
    if (maxTurns <= 0) maxTurns = 500;
    return maxTurns;
}

// Linux XP2 RVA 0x26615a0
GameCore::Player::Manager * Instance::CreatePlayerManager() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Game_Instance.cpp", 413, 51, 0)
        GameCore::Player::Manager();
}

// Linux XP2 RVA 0x2661610
GameCore::Map::Instance * Instance::CreateMap() {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Game_Instance.cpp", 419, 51, 0)
        GameCore::Map::Instance(this);
}

// Linux XP2 RVA 0x26618f0
bool Instance::RestoreVisibility() {
    return EditMap().RestoreVisibility(static_cast<GameCore::Map::Player::Visibility::VisibilityMask>(0xff));
}

// Linux XP2 RVA 0x2661910
bool Instance::SwapVisibility(GameCore::PlayerTypes ePrevPlayer) {
    if (ePrevPlayer != static_cast<GameCore::PlayerTypes>(-1)) return EditMap().SwapVisibility(ePrevPlayer);
    return RestoreVisibility();
}

// Linux XP2 RVA 0x2661930
void Instance::InitializeLocalPlayer() {
    if (GameCore::WorldBuilder::Manager::GetInstance().IsActive()) {
        EditPlayerManager().InitializeLocalPlayer(static_cast<GameCore::PlayerTypes>(-1));
        EditPlayerManager().InitializeLocalObserver(static_cast<GameCore::PlayerTypes>(1000));
        return;
    }
    if (GameCore::Context::Globals::GetConfiguration()->IsHotseat()) {
        auto localPlayer = static_cast<GameCore::PlayerTypes>(1000);
        for (auto * player : GameCore::Player::Manager::GetInstance().GetAlive()) {
            if (player->IsHuman() && player->IsTurnActive()) {
                localPlayer = player->GetID();
                break;
            }
        }
        if (localPlayer == static_cast<GameCore::PlayerTypes>(1000)) {
            for (auto * player : GameCore::Player::Manager::GetInstance().GetAlive()) {
                if (player->IsHuman()) {
                    localPlayer = player->GetID();
                    break;
                }
            }
        }
        EditPlayerManager().InitializeLocalPlayer(localPlayer);
        return;
    }
    const auto localPlayer = GameCore::Context::Globals::GetEngineUtility()->GetNetworkLocalPlayerID();
    if (!GetPlayerManager().IsValid(localPlayer)) {
        EditPlayerManager().InitializeLocalPlayer(static_cast<GameCore::PlayerTypes>(-1));
        return;
    }
    GameCore::Player::Instance & kPlayer = GetPlayer(localPlayer);
    EditPlayerManager().InitializeLocalPlayer(kPlayer.GetID());
}

// Linux XP2 RVA 0x2661b40
int Instance::GetNumPlayersAlive() const {
    int count = 0;
    for (auto * player : GameCore::Player::Manager::GetInstance().GetAlive()) {
        count += player->IsBarbarian();
    }
    return count;
}

// Linux XP2 RVA 0x2661ba0
void Instance::Update() {
    GameCore::Game::Processor::Update();
    GameCore::Diplomacy::Manager::ProcessPending();
    GameCore::Cache::Dispatcher::DoProfile();
}

// Linux XP2 RVA 0x2661bc0
bool Instance::IsAiProcessing() const {
    if (!GetGlobalAi().IsProcessingAi()) return false;
    const auto& players = GameCore::Context::Globals::GetPlayerManager().GetWasEverAlive();
    for (auto * player : players) {
        if (player->IsHuman() || !player->IsTurnActive()) continue;
        const auto playerID = player->GetID();
        if (GameCore::Context::Globals::GetConfiguration()->IsAnyMultiplayer()) continue;
        const auto active = static_cast<GameCore::PlayerControlTypes>(1);
        const auto direction = static_cast<GameCore::Diplomacy::DiplomacyDirection>(2);
        if (GameCore::Diplomacy::Manager::HasPendingSessionStatements(active, direction) ||
            GameCore::Diplomacy::Manager::HasOpenSession(active) ||
            GameCore::Diplomacy::Manager::HasPendingAction(playerID, direction) ||
            GameCore::Diplomacy::Manager::HasPendingDeal(playerID, direction)) return false;
    }
    return true;
}

// Linux XP2 RVA 0x2661d50
int Instance::GetGameStartTurn() const {
    return GameCore::Game::Initializer::GetStartTurn(*GameCore::Context::Globals::GetConfiguration());
}

// Linux XP2 RVA 0x2661d60
int Instance::GetGameEndTurn() const {
    int iGameEndTurn = GetGameStartTurn() + GetMaxGameTurns();
    const GameCore::Configuration::Game::Instance * kConfig = GameCore::Context::Globals::GetConfiguration();
    if (kConfig) {
        const GameCore::TurnLimitTypes turnlimit = kConfig->GetTurnLimitType();
        switch (turnlimit) {
        case GameCore::TurnLimitTypes::NO_TURNLIMIT:
        case GameCore::TurnLimitTypes::TURNLIMIT_NONE:
            iGameEndTurn = 0;
            break;
        case GameCore::TurnLimitTypes::TURNLIMIT_GAMESPEED:
            iGameEndTurn = GetMaxGameTurns() + 1;
            break;
        default:
            break;
        }
    }
    return iGameEndTurn;
}

// Linux XP2 RVA 0x2661df0
void Instance::SetPaused(bool gamePaused) {
    CopyAssignment(m_gamePaused, gamePaused);
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x562fd140u), int(gamePaused));
}

// Linux XP2 RVA 0x2661e30
void Instance::PostInitialize(bool bWasLoad) {
    GameCore::Game::Processor::PostInitialize(bWasLoad);
}

// Linux XP2 RVA 0x29fb730
void Instance::SetCurrentGameTurn(int iTurn) {
    CopyAssignment(m_iCurrentTurn, iTurn);
}

// Linux XP2 RVA 0x2cb3d90
GameCore::Game::GameID Instance::GetComponentID() const {
    return GameCore::Game::GameID(GameCore::PlayerTypes(-1), 0, GameCore::Player::ComponentID::GAME);
}

// Linux XP2 RVA 0x2cb53a0
GameCore::Random::SeedType Instance::GetRandomSeed() const {
    return m_kSyncRandom.get().GetSeed();
}

// Linux XP2 RVA 0x2cb5400
void Instance::SetRandomSeed(GameCore::Random::SeedType newSeed) {
    m_kSyncRandom.edit().Reseed(newSeed);
}

// Linux XP2 RVA 0x2661690
bool Instance::RestoreVisualState() {
    bool bResult = EditMap().RestoreVisualState();
    for (uint i = 0; i < GetComponentCount(); ++i)
        EditComponentByIndex(i)->RestoreVisualState(Component::VisualStateSequence::PrePlayer);
    GetSignals().OnRestoreVisualState.Dispatch(Component::VisualStateSequence::PrePlayer, bResult);
    for (GameCore::Player::Instance * pkPlayer : GameCore::Player::Manager::GetInstance().GetAlive())
        bResult &= pkPlayer->RestoreVisualState();
    for (uint i = 0; i < GetComponentCount(); ++i)
        EditComponentByIndex(i)->RestoreVisualState(Component::VisualStateSequence::PostPlayer);
    GetSignals().OnRestoreVisualState.Dispatch(Component::VisualStateSequence::PostPlayer, bResult);
    return bResult;
}

// Linux XP2 RVA 0x26617c0
bool Instance::InitializeVisualState() {
    bool bResult = EditMap().RestoreVisualState();
    for (uint i = 0; i < GetComponentCount(); ++i)
        EditComponentByIndex(i)->InitializeVisualState(Component::VisualStateSequence::PrePlayer);
    GetSignals().OnInitializeVisualState.Dispatch(Component::VisualStateSequence::PrePlayer, bResult);
    for (GameCore::Player::Instance * pkPlayer : GameCore::Player::Manager::GetInstance().GetAlive())
        bResult &= pkPlayer->RestoreVisibility();
    for (uint i = 0; i < GetComponentCount(); ++i)
        EditComponentByIndex(i)->InitializeVisualState(Component::VisualStateSequence::PostPlayer);
    GetSignals().OnInitializeVisualState.Dispatch(Component::VisualStateSequence::PostPlayer, bResult);
    return bResult;
}

} // namespace GameCore::Game
