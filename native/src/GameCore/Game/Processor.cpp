#include "Types/StaticArray.inl"
#include "Types/Vector.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Processor.hpp"

#include "AutoVariableString.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Game/Autoplay/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/PromiseData.hpp"
#include "GameCore/Player/OldPromiseData_Do_Not_Use.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Type.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.hpp"
#include "GameCore/Stopwatch.hpp"
#include "Platform/Functions.hpp"
#include "Platform/Logging.hpp"
#include "Platform/Memory.hpp"
#include "Platform/String.hpp"
#include "Serialization/Functions.hpp"
#include "Serialization/ContainerStreams.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.inl"

namespace GameCore::Configuration::Game {
extern Data::VariantKey Key_LastTurnPhaseType;
Instance & EditInstance();
}

namespace GameCore::Game {

static ::Types::StaticArray<int, 64> ms_aiLastTurnInitialAIProcessed;
static ::Types::StaticArray<int, 64> ms_aiTurnOrder;
static int ms_iLastTurnAIProcessed = -1;
static bool ms_bTurnComplete;
static bool ms_bAdvanceTurn;
static bool ms_bNewGame;
static bool ms_bNeedsUpdate;
static const int CurrentVersion = 2;

// Linux XP2 RVA 0x2a0b120
void Processor::Read(::Serialization::IStream & stream) {
    int iVersion;
    stream >> iVersion;
    Serialization::operator>><int, 64>(stream, ms_aiLastTurnInitialAIProcessed);
    Serialization::operator>><int, 64>(stream, ms_aiTurnOrder);
    stream >> ms_iLastTurnAIProcessed;
    stream >> ms_bTurnComplete;
    stream >> ms_bAdvanceTurn;
    if (iVersion >= 2) {
        stream >> ms_bNewGame;
    } else {
        ms_bNewGame = false;
    }
    Player::Processor::Read(stream);
    Phase::Processor::Read(stream);
}

// Linux XP2 RVA 0x2a0b1c0
void Processor::Write(::Serialization::OStream & stream) {
    stream << CurrentVersion;
    Serialization::operator<<<int, 64>(stream, ms_aiLastTurnInitialAIProcessed);
    Serialization::operator<<<int, 64>(stream, ms_aiTurnOrder);
    stream << ms_iLastTurnAIProcessed;
    stream << ms_bTurnComplete;
    stream << ms_bAdvanceTurn;
    stream << ms_bNewGame;
    Player::Processor::Write(stream);
    Phase::Processor::Write(stream);
}

// Linux XP2 RVA 0x2a0b240
void Processor::Initialize(GameCore::Game::Instance * pkGame) {
    Player::Processor::Initialize(pkGame);
    Phase::Processor::Initialize(pkGame);
    for (int iI = 0; iI < 64; ++iI) {
        ms_aiLastTurnInitialAIProcessed[static_cast<uint>(iI)] = -1;
        ms_aiTurnOrder[static_cast<uint>(iI)] = iI;
    }
    ms_bAdvanceTurn = false;
    ms_bTurnComplete = false;
    ms_iLastTurnAIProcessed = -1;
    ms_bNewGame = true;
    Game::Autoplay::Manager::Initialize(pkGame);
}

// Linux XP2 RVA 0x2a0b2d0
void Processor::Uninitialize() {
    Game::Autoplay::Manager::Uninitialize();
}

// Linux XP2 RVA 0x2a0b2e0
void Processor::SetInitialAIProcessed(GameCore::PlayerTypes ePlayer) {
    const int iCurrentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    const long playerIndex = static_cast<long>(ePlayer);
    if (ms_aiLastTurnInitialAIProcessed[playerIndex] == iCurrentTurn) return;

    Player::Instance & kPlayer = Context::Globals::GetPlayer(ePlayer);
    Player::Processor::UnitCounts kCounts;
    Player::Processor::GetUnitCounts(kPlayer, kCounts);
    if (kPlayer.IsTurnActive() && kCounts.m_uiAutomatedMoveCount != 0) return;

    ms_aiLastTurnInitialAIProcessed[playerIndex] = iCurrentTurn;
    if (ePlayer == Context::Globals::GetLocalPlayer()) {
        Context::Globals::GetEngineUtility()->SendMessage(0x91d5ac36u);
    }
}

// Linux XP2 RVA 0x2a0b390
void Processor::InitializePostLoad() {
    Configuration::Game::Instance & kGameConfig = Configuration::Game::EditInstance();
    const TurnPhaseTypes curPhaseType = kGameConfig.GetTurnPhaseType();
    const TurnPhaseTypes lastPhaseType = kGameConfig.GetLastTurnPhaseType();
    if (curPhaseType == lastPhaseType) return;

    int firstSeqActiveHumanPlayer = -1;
    const auto & alivePlayers = Context::Globals::GetPlayerManager().GetAlive();
    for (Player::Instance * pkPlayer : alivePlayers) {
        if (pkPlayer->IsHuman() && pkPlayer->IsTurnActive() && !pkPlayer->IsSimultaneousTurns()) {
            if (firstSeqActiveHumanPlayer == -1) {
                firstSeqActiveHumanPlayer = static_cast<int>(pkPlayer->GetID());
            } else if (static_cast<int>(pkPlayer->GetID()) < firstSeqActiveHumanPlayer) {
                firstSeqActiveHumanPlayer = static_cast<int>(pkPlayer->GetID());
            }
        }
    }

    for (Player::Instance * pkPlayer : Context::Globals::GetPlayerManager().GetAlive()) {
        if (!pkPlayer->IsHuman() || pkPlayer->IsSimultaneousTurns()) continue;
        if (pkPlayer->IsTurnActive() && static_cast<int>(pkPlayer->GetID()) != firstSeqActiveHumanPlayer) {
            Player::Processor::SetTurnActive(*pkPlayer, false);
            Player::Processor::SetNeedsTurnActivate(*pkPlayer, true);
        }
        if (kGameConfig.IsPlayByCloud() &&
            static_cast<int>(pkPlayer->GetID()) > firstSeqActiveHumanPlayer &&
            !Player::Processor::NeedsTurnActivate(*pkPlayer)) {
            Player::Processor::SetNeedsTurnActivate(*pkPlayer, true);
        }
    }

    if (!ms_bAdvanceTurn && !ms_bTurnComplete && !ms_bNewGame) {
        for (Player::Instance * pkPlayer : Context::Globals::GetPlayerManager().GetAlive()) {
            if (pkPlayer->IsHuman() && Player::Processor::NeedsSimultaneousActivate(*pkPlayer))
                Player::Processor::SetTurnActive(*pkPlayer, true);
        }
    }

    kGameConfig.SetLastTurnPhaseType(curPhaseType);
    GameCore::Reporting::ConfigurationEvent::Type type(
        0x2e6f8494u, Configuration::Game::Key_LastTurnPhaseType);
    GameCore::Reporting::ConfigurationEvent::Send(type, kGameConfig.EditRootValues());
}

// Linux XP2 RVA 0x2a0beb0
void Processor::SetAIProcessed() {
    const int currentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    if (ms_iLastTurnAIProcessed == currentTurn) return;
    Context::Globals::GetEngineUtility()->SendMessage(0x4fc6296au);
    ms_iLastTurnAIProcessed = currentTurn;
}

// Linux XP2 RVA 0x2a0bef0
void Processor::ActivatePlayersAtTurnStart() {
    const auto & alivePlayers = Player::Manager::GetInstance().GetAlive();
    for (const Player::Instance * pkPlayer : alivePlayers) {
        const PlayerTypes ePlayer = pkPlayer->GetID();
        const bool simultaneous = !pkPlayer->IsHuman() ||
            !pkPlayer->GetDiplomacy().IsAtWarWithHumans();
        Player::Processor::SetSimultaneousTurns(ePlayer, simultaneous);
    }
    ActivateNextPlayer();
}

// Linux XP2 RVA 0x2a0bf90
bool Processor::ActivateNextPlayer() {
    Player::Manager & kPlayerManager = Player::Manager::GetInstance();
    const Configuration::Game::Instance & kConfiguration = *Context::Globals::GetConfiguration();
    if (kConfiguration.IsNetworkMultiplayer()) {
        for (int iI = 0; iI < 64; ++iI) {
            const PlayerTypes ePlayer = static_cast<PlayerTypes>(ms_aiTurnOrder[static_cast<uint>(iI)]);
            if (!kPlayerManager.IsValid(ePlayer)) continue;
            Player::Instance & kPlayer = kPlayerManager.GetPlayer(ePlayer);
            if (Player::Processor::NeedsSequentialActivate(kPlayer) && !kPlayer.IsHuman()) {
                Player::Processor::SetTurnActive(kPlayer, true);
                return false;
            }
        }
    }

    bool phaseProgressed = false;
    if (Phase::Processor::GetCurrentPhase() == -1 || !Player::Processor::AnyNeedTurnActivate()) {
        if (!Phase::Processor::ActivateNextTurnPhase(phaseProgressed)) return false;
    }

    for (int iI = 0; iI < 64; ++iI) {
        PlayerTypes ePlayer = static_cast<PlayerTypes>(ms_aiTurnOrder[static_cast<uint>(iI)]);
        if (!kPlayerManager.IsValid(ePlayer)) continue;
        Player::Instance & kPlayer = kPlayerManager.GetPlayer(ePlayer);
        if (!Player::Processor::NeedsSequentialActivate(kPlayer)) continue;
        Player::Processor::SetTurnActive(kPlayer, true);
        return phaseProgressed;
    }
    return phaseProgressed;
}

// Linux XP2 RVA 0x2a0c0c0
void Processor::GetPlayersToProcess(GameCore::Game::PlayerArray & kPlayersToProcess) {
    kPlayersToProcess.clear();
    const auto & alivePlayers = Context::Globals::GetPlayerManager().GetAlive();
    for (Player::Instance * pkPlayer : alivePlayers) {
        if (pkPlayer->IsTurnActive() && !pkPlayer->IsHuman()) {
            PlayerTypes ePlayer = pkPlayer->GetID();
            kPlayersToProcess.push_back(std::move(ePlayer));
            return;
        }
    }

    const int iCurrentTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    (void)iCurrentTurn;
    SetAIProcessed();
    const PlayerTypes eLocalPlayer = Context::Globals::GetGame()->GetLocalPlayer();
    if (eLocalPlayer != PlayerTypes::NO_PLAYER &&
        Context::Globals::GetConfiguration()->GetPlayerConfiguration(static_cast<uint>(eLocalPlayer)).
            GetSlotStatus() == SlotStatus::SS_OBSERVER) {
        Context::Globals::GetEngineUtility()->SendMessage(0x715c87d1u);
    }

    bool addedAiToPlayerTurn = Context::Globals::GetGame()->m_autoPlayerGame;
    for (Player::Instance * pkPlayer : Context::Globals::GetPlayerManager().GetAlive()) {
        SetInitialAIProcessed(pkPlayer->GetID());
        if (pkPlayer->IsTurnActive() && pkPlayer->IsHuman()) {
            PlayerTypes ePlayer = pkPlayer->GetID();
            kPlayersToProcess.push_back(std::move(ePlayer));
        } else if (!addedAiToPlayerTurn && !pkPlayer->IsTurnActive() &&
                   pkPlayer->GetAiControlManager().HasOutOfTurnProcessing()) {
            PlayerTypes ePlayer = pkPlayer->GetID();
            kPlayersToProcess.push_back(std::move(ePlayer));
            addedAiToPlayerTurn = true;
        }
    }
}

// Linux XP2 RVA 0x2a0c2b0
void Processor::GetPlayersToDeactivate(GameCore::Game::PlayerArray & kPlayersToProcess) {
    kPlayersToProcess.clear();
    for (int iI = 0; iI < 64; ++iI) {
        int iLoopPlayer = ms_aiTurnOrder[static_cast<uint>(iI)];
        if (!Player::Manager::GetInstance().IsValid(static_cast<PlayerTypes>(iLoopPlayer))) continue;
        Player::Instance & kPlayer = Context::Globals::GetPlayer(static_cast<PlayerTypes>(iLoopPlayer));
        if (!kPlayer.IsTurnActive()) continue;
        if (Player::Processor::IsTurnComplete(kPlayer) || Player::Processor::IsGameTurnComplete(kPlayer)) {
            Context::Globals::GetGame()->m_autoPlayerGame = false;
            kPlayersToProcess.push_back(static_cast<PlayerTypes>(iLoopPlayer));
            continue;
        }
        if (kPlayer.IsHuman()) continue;
        if (!kPlayer.GetAiControlManager().IsDoneTurn()) continue;
        Diplomacy::Manager::ValidatePending(kPlayer.GetID());
        if (Diplomacy::Manager::HasPendingSessionStatements(kPlayer.GetID(), Diplomacy::ANY_DIRECTION) ||
            Diplomacy::Manager::HasPendingAction(kPlayer.GetID(), Diplomacy::ANY_DIRECTION) ||
            Diplomacy::Manager::HasPendingDeal(kPlayer.GetID(), Diplomacy::ANY_DIRECTION) ||
            Diplomacy::Manager::HasPendingSessionStatements(PlayerControlTypes::AI_CONTROL,
                                                             Diplomacy::OUTGOING)) {
            if (!Context::Globals::GetConfiguration()->IsAnyMultiplayer()) continue;
        }
        {
            Player::Processor::UnitCounts kCounts;
            Player::Processor::GetUnitCounts(kPlayer, kCounts);
        }
        kPlayersToProcess.push_back(static_cast<PlayerTypes>(iLoopPlayer));
    }
}

// Linux XP2 RVA 0x2a0c430
bool Processor::IsNewTurn() {
    if (ms_bTurnComplete && ms_bAdvanceTurn) return true;
    return ms_bNewGame;
}

// Linux XP2 RVA 0x2a0c460
void Processor::BeginTurn() {
    GameCore::Reporting::Event::Type beginType(0x1e39e493u);
    GameCore::Reporting::Event::Send(
        beginType, Context::Globals::GetGame()->m_iCurrentTurn.get() + static_cast<int>(ms_bAdvanceTurn));
    Player::Processor::BeginTurn();
    Phase::Processor::BeginTurn();
    if (ms_bAdvanceTurn) {
        GameCore::Game::Instance * game = Context::Globals::GetGame();
        int nextTurn = game->m_iCurrentTurn.get() + 1;
        game->m_iCurrentTurn = std::move(nextTurn);
    }

    {
    unsigned long loggingEnabled = 1;
    unsigned long loggingOptions = 1;
    char message[0x117];
    const uint maxMessageSize = 0x117;
    Platform::GetLoggingOptions(loggingEnabled, loggingOptions);
    if (loggingEnabled) {
        Platform::DateTime time;
        Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());
        uint eventLength = Platform::vscprintf_dargs(
            "Game Turn: %i\r\n", Context::Globals::GetGame()->m_iCurrentTurn.get());
        const uint timestampLength = Platform::snprintf(
            message + 8, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t",
            time.Year, time.Month, time.Day, time.Hour, time.Minute, time.Second);
        eventLength += timestampLength;
        if (eventLength >= 0x118) {
            const uint allocationSize = eventLength + 1;
            const char* const allocationPath =
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Game_Processor.cpp";
            char* event = static_cast<char*>(Platform::Malloc(
                allocationSize, allocationPath, 0x20d, 3, 0));
            char* fullMessage = static_cast<char*>(Platform::Malloc(
                allocationSize, allocationPath, 0x20d, 3, 0));
            Platform::memset(event, 0, allocationSize);
            Platform::memset(fullMessage, 0, allocationSize);
            Platform::snprintf(event, eventLength, "Game Turn: %i\r\n",
                               Context::Globals::GetGame()->m_iCurrentTurn.get());
            Platform::strncat(fullMessage, message, eventLength);
            Platform::strncat(fullMessage, event, eventLength);
            Platform::LogEvent(L"net_message_debug.log", fullMessage, eventLength);
            Platform::Free(event);
            Platform::Free(fullMessage);
        } else {
            char event[0x100];
            Platform::snprintf(event, 0x100, "Game Turn: %i\r\n",
                               Context::Globals::GetGame()->m_iCurrentTurn.get());
            Platform::strncat(message, event, maxMessageSize - timestampLength);
            Platform::LogEvent(L"net_message_debug.log", message, eventLength);
        }
    } else {
        const uint eventLength = Platform::snprintf(
            message, maxMessageSize, "Game Turn: %i\r\n",
            Context::Globals::GetGame()->m_iCurrentTurn.get());
        Platform::LogEvent(L"net_message_debug.log", message, eventLength);
    }
    }

    GameCore::Game::Instance * game = Context::Globals::GetGame();
    game->DoBeginTurn();
    GameCore::Reporting::Event::Type turnType(0x21535587u);
    GameCore::Reporting::Event::Send(turnType, Context::Globals::GetGame()->m_iCurrentTurn.get());
    Context::Globals::GetGame()->GetSignals().OnGameTurnStarted.Dispatch(
        static_cast<uint>(Context::Globals::GetGame()->m_iCurrentTurn.get()));
    ActivatePlayersAtTurnStart();
    ms_bTurnComplete = false;
    ms_bAdvanceTurn = false;
    ms_bNewGame = false;
}

// Linux XP2 RVA 0x2a0c750
void Processor::EndTurn() {
    ms_bAdvanceTurn = true;
    ms_bTurnComplete = true;
    Player::Processor::EndTurn();
    Phase::Processor::EndTurn();

    {
    unsigned long loggingEnabled = 1;
    unsigned long loggingOptions = 1;
    char message[0x117];
    const uint maxMessageSize = 0x117;
    Platform::GetLoggingOptions(loggingEnabled, loggingOptions);
    if (loggingEnabled) {
        Platform::DateTime time;
        Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());
        uint eventLength = Platform::vscprintf_dargs(
            "Game Turn Ended: %i\r\n", Context::Globals::GetGame()->m_iCurrentTurn.get());
        const uint timestampLength = Platform::snprintf(
            message + 8, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t",
            time.Year, time.Month, time.Day, time.Hour, time.Minute, time.Second);
        eventLength += timestampLength;
        if (eventLength >= 0x118) {
            const uint allocationSize = eventLength + 1;
            const char* const allocationPath =
                "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Game_Processor.cpp";
            char* event = static_cast<char*>(Platform::Malloc(
                allocationSize, allocationPath, 0x227, 3, 0));
            char* fullMessage = static_cast<char*>(Platform::Malloc(
                allocationSize, allocationPath, 0x227, 3, 0));
            Platform::memset(event, 0, allocationSize);
            Platform::memset(fullMessage, 0, allocationSize);
            Platform::snprintf(event, eventLength, "Game Turn Ended: %i\r\n",
                               Context::Globals::GetGame()->m_iCurrentTurn.get());
            Platform::strncat(fullMessage, message, eventLength);
            Platform::strncat(fullMessage, event, eventLength);
            Platform::LogEvent(L"net_message_debug.log", fullMessage, eventLength);
            Platform::Free(event);
            Platform::Free(fullMessage);
        } else {
            char event[0x100];
            Platform::snprintf(event, 0x100, "Game Turn Ended: %i\r\n",
                               Context::Globals::GetGame()->m_iCurrentTurn.get());
            Platform::strncat(message, event, maxMessageSize - timestampLength);
            Platform::LogEvent(L"net_message_debug.log", message, eventLength);
        }
    } else {
        const uint eventLength = Platform::snprintf(
            message, maxMessageSize, "Game Turn Ended: %i\r\n",
            Context::Globals::GetGame()->m_iCurrentTurn.get());
        Platform::LogEvent(L"net_message_debug.log", message, eventLength);
    }
    }

    GameCore::Reporting::Event::Type type(0x66ade3b3u);
    GameCore::Reporting::Event::Send(type, Context::Globals::GetGame()->m_iCurrentTurn.get());
    Context::Globals::GetGame()->GetSignals().OnGameTurnEnded.Dispatch(
        static_cast<uint>(Context::Globals::GetGame()->m_iCurrentTurn.get()));
    GameCore::Game::Autoplay::Manager::EndTurn();
}

// Linux XP2 RVA 0x2a0c9d0
bool Processor::IsTurnProcessing() {
    return ms_bTurnComplete;
}

// Linux XP2 RVA 0x2a0c9e0
void Processor::BeginPhase(int iPreviousPhase) {
    Player::Processor::BeginPhase();
    GameCore::Game::Instance * game = Context::Globals::GetGame();
    game->GetSignals().OnTurnPhaseStarted.Dispatch(static_cast<uint>(iPreviousPhase),
        static_cast<uint>(Phase::Processor::GetCurrentPhase()));
    Player::Manager & kPlayerManager = Player::Manager::GetInstance();
    for (int iI = 0; iI < 64; ++iI) {
        const PlayerTypes ePlayer = static_cast<PlayerTypes>(ms_aiTurnOrder[static_cast<uint>(iI)]);
        if (!kPlayerManager.IsValid(ePlayer)) continue;
        Player::Instance & kPlayer = kPlayerManager.GetPlayer(ePlayer);
        if (Player::Processor::NeedsSimultaneousActivate(kPlayer))
            Player::Processor::SetTurnActive(kPlayer, true);
    }
}

// Linux XP2 RVA 0x2a0ca90
void Processor::EndPhase() {
    GameCore::Game::Instance * game = Context::Globals::GetGame();
    game->GetSignals().OnTurnPhaseEnded.Dispatch(
        static_cast<uint>(Phase::Processor::GetCurrentPhase()));
    Player::Processor::EndPhase();
}

// Linux XP2 RVA 0x2a0cac0
int Processor::GetPlayerIDForTurnOrder(uint turnOrderIdx) {
    return ms_aiTurnOrder[turnOrderIdx];
}

// Linux XP2 RVA 0x2a0cae0
void Processor::DoAutomation() {
    Player::Manager & kPlayerManager = Player::Manager::GetInstance();
    for (int iI = 0; iI < 64; ++iI) {
        const PlayerTypes ePlayer = static_cast<PlayerTypes>(ms_aiTurnOrder[static_cast<uint>(iI)]);
        if (!kPlayerManager.IsValid(ePlayer)) continue;
        Player::Instance & kPlayer = kPlayerManager.GetPlayer(ePlayer);
        Player::Processor::DoAutomation(kPlayer);
        if (!kPlayer.IsSimultaneousTurns() &&
            (kPlayer.IsTurnActive() || !Player::Processor::HasProcessedAutomation(kPlayer))) break;
    }
}

// Linux XP2 RVA 0x2a0cb70
void Processor::Update() {
    GameCore::Stopwatch kStopwatch("Game::Processor::Update", 0x239a5f04u, nullptr, 0, false, false);
    Game::Autoplay::Manager::Update();
    ms_bNeedsUpdate = false;
    bool bDone = false;
    bool bShowProfile = false;

    if (IsNewTurn()) {
        BeginTurn();
        GameCore::Game::PlayerArray kPlayersToProcess;
        GetPlayersToProcess(kPlayersToProcess);
        for (GameCore::PlayerTypes ePlayer : kPlayersToProcess) {
            const Player::Instance & kPlayer = Context::Globals::GetPlayer(ePlayer);
            if (kPlayer.IsHuman() && kPlayer.IsAlive()) bDone = true;
        }
        bShowProfile = true;
    }

    for (int iLoop = 0; !bDone && iLoop < 100; ++iLoop) {
        GameCore::Game::PlayerArray kPlayersToProcess;
        GetPlayersToProcess(kPlayersToProcess);
        for (GameCore::PlayerTypes ePlayer : kPlayersToProcess) {
            Player::Instance & kPlayer = Context::Globals::GetPlayer(ePlayer);
            if (kPlayer.IsHuman()) bDone = true;
            Player::Processor::Update(kPlayer);
        }

        GameCore::Game::PlayerArray kPlayersToDeactivate;
        GetPlayersToDeactivate(kPlayersToDeactivate);
        for (GameCore::PlayerTypes ePlayer : kPlayersToDeactivate) {
            Player::Instance & kPlayer = Context::Globals::GetPlayer(ePlayer);
            if (kPlayer.IsAlive() && !kPlayer.IsHuman()) bDone = true;
            Player::Processor::DoTurnDeactivate(kPlayer);
        }

        if (Player::Processor::GetActivePlayerCount() == 0 && !bDone) {
            ActivateNextPlayer();
            if (Player::Processor::GetActivePlayerCount() == 0 &&
                Player::Manager::GetInstance().GetAliveMajorIDs().size() != 0 &&
                Player::Processor::GetUnprocessedAutomationCount(true) != 0) {
                EndTurn();
                bDone = true;
            }
        }

        if (!bDone && Player::Processor::GetActivePlayerCount() == 0 &&
            Player::Manager::GetInstance().GetAliveMajorIDs().size() == 0) {
            bDone = true;
        }
        Context::Globals::GetGame()->GetGlobalAi().WaitForJobs();
        if (!bDone && !Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
            const auto & alivePlayers = Player::Manager::GetInstance().GetAlive();
            for (const Player::Instance * pkPlayer : alivePlayers) {
                if (!pkPlayer->IsTurnActive()) continue;
                const PlayerTypes ePlayer = pkPlayer->GetID();
                if (Diplomacy::Manager::HasPendingSessionStatements(ePlayer, Diplomacy::ANY_DIRECTION) ||
                    Diplomacy::Manager::HasPendingAction(ePlayer, Diplomacy::ANY_DIRECTION) ||
                    Diplomacy::Manager::HasOpenSession(ePlayer, PlayerTypes::NO_PLAYER) ||
                    Diplomacy::Manager::HasPendingDeal(ePlayer, Diplomacy::ANY_DIRECTION) ||
                    Diplomacy::Manager::HasPendingSessionStatements(PlayerControlTypes::AI_CONTROL,
                                                                     Diplomacy::ANY_DIRECTION)) {
                    bDone = true;
                    break;
                }
            }
        }
    }

    kStopwatch.SetDisabled(!bShowProfile);
    Game::Autoplay::Manager::Update();
}

// Linux XP2 RVA 0x2a0d490
void Processor::PostInitialize(bool bWasLoad) {
    Game::Autoplay::Manager::OnPostGameInitialize(bWasLoad);
}

// Linux XP2 RVA 0x2a0d4a0
bool Processor::NeedsUpdate() {
    return ms_bNeedsUpdate;
}

// Linux XP2 RVA 0x2a0d4b0
void Processor::SetNeedsUpdate(bool bState) {
    ms_bNeedsUpdate = bState;
}

// Linux XP2 RVA 0x2a0d4c0
bool Processor::NeedsTurnAdvance() {
    return ms_bAdvanceTurn;
}

} // namespace GameCore::Game
