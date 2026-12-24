#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Map/UnitContainer.inl"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "Types/StaticArray.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/TurnManager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Game/Processor.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Phase/Processor.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Unit/CInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Interfaces/IEngineUtility1.hpp"
#include "GameCore/AI/Control/Functions.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Messages/GameTurnComplete.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Stopwatch.inl"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Placement.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/SimpleTimer.hpp"
#include "Serialization/ContainerStreams.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.inl"
#include "String/Buffer.hpp"
#include "String/Buffer.inl"
#include "Types/Vector.inl"

#include "Platform/Logging.hpp"
#include "Platform/Memory.hpp"
#include "Platform/String.hpp"

namespace GameCore::Player {

static ::Types::StaticArray<bool, 64> ms_abNeedsTurnActivateEvent;
static ::Types::StaticArray<bool, 64> ms_abNeedsFirstTurnActivate;
static ::Types::StaticArray<bool, 64> ms_abNeedsTurnActivate;
static ::Types::StaticArray<bool, 64> ms_abProcessedTurnAutomation;
static ::Types::StaticArray<bool, 64> ms_abIsTurnComplete;
static ::Types::StaticArray<bool, 64> ms_abIsGameTurnComplete;
static ::Types::StaticArray<uint, 64> ms_UpdatesThisPhase;
static ::Types::StaticArray<uint, 64> ms_UpdatesThisTurn;
static ::Types::StaticArray<uint, 64> ms_AIUpdatesThisTurn;
static uint ms_uiActiveCount;
static bool ms_humanFirstActivated;
static PlayerTypes ms_ePlayerProcessingAutomation;
static const int CurrentVersion = 2;

// Linux XP2 RVA 0x27a9f20
Processor::UnitCounts::UnitCounts() {
    m_uiTotalUnits = m_uiCanMoveCount = m_uiAutomatedMoveCount = m_uiNeedsAttentionCount = 0;
}

// Linux XP2 RVA 0x2b5a7b0
void Processor::Initialize(Game::Instance * pkGame) {
    ms_humanFirstActivated = false;
    ms_uiActiveCount = 0;
    ms_ePlayerProcessingAutomation = PlayerTypes::NO_PLAYER;
    for (uint i = 0; i < 64; ++i) {
        ms_abNeedsTurnActivateEvent[i] = true;
        ms_abNeedsFirstTurnActivate[i] = true;
        ms_abNeedsTurnActivate[i] = true;
        ms_abProcessedTurnAutomation[i] = false;
        ms_abIsTurnComplete[i] = false;
        ms_abIsGameTurnComplete[i] = false;
        ms_UpdatesThisPhase[i] = 0;
        ms_UpdatesThisTurn[i] = 0;
        ms_AIUpdatesThisTurn[i] = 0;
    }
}

// Linux XP2 RVA 0x2b5b7d0
void Processor::SetNeedsTurnActivate(Instance & kPlayer, bool bState) {
    ms_abNeedsTurnActivate[static_cast<long>(kPlayer.GetID())] = bState;
}

// Linux XP2 RVA 0x2b5adc0
void Processor::SetTurnActive(Instance & kPlayer, bool bState) {
    if (kPlayer.IsTurnActive() == bState) return;

    ms_uiActiveCount += bState ? 1u : static_cast<uint>(-1);
    CopyAssignment(kPlayer.m_bIsTurnActive, bState);

    ms_abProcessedTurnAutomation[static_cast<long>(kPlayer.GetID())] = false;

    unsigned long loggingEnabled = 1;
    unsigned long loggingOptions = 1;
    Platform::DateTime time;
    char message[0x117];
    Platform::GetLoggingOptions(loggingEnabled, loggingOptions);
    if (loggingEnabled) {
        Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());

        const uint eventLength = Platform::vscprintf_dargs(
            "Player %i set TurnActive %i, TurnActiveCount: %i\r\n",
            static_cast<int>(kPlayer.GetID()),
            static_cast<int>(kPlayer.m_bIsTurnActive.get()),
            static_cast<int>(ms_uiActiveCount));
        const uint timeLength = Platform::snprintf(
            message, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t", time.Year,
            time.Month, time.Day, time.Hour, time.Minute, time.Second);
        const uint combinedLength = eventLength + timeLength;
        if (combinedLength >= 0x118) {
            const uint allocationSize = combinedLength + 1;
            const unsigned long bufferSize = allocationSize;
            char* event = static_cast<char*>(Platform::Malloc(
                bufferSize, "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Player_Processor.cpp",
                0x144, 3, 0));
            char* fullMessage = static_cast<char*>(Platform::Malloc(
                bufferSize, "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Player_Processor.cpp",
                0x144, 3, 0));
            Platform::memset(event, 0, bufferSize);
            Platform::memset(fullMessage, 0, bufferSize);
            Platform::snprintf(event, combinedLength,
                               "Player %i set TurnActive %i, TurnActiveCount: %i\r\n",
                               static_cast<int>(kPlayer.GetID()),
                               static_cast<int>(kPlayer.m_bIsTurnActive.get()),
                               static_cast<int>(ms_uiActiveCount));
            Platform::strncat(fullMessage, message, bufferSize);
            Platform::strncat(fullMessage, event, bufferSize);
            Platform::LogEvent(L"net_message_debug", fullMessage, combinedLength);
            Platform::Free(event);
            Platform::Free(fullMessage);
        } else {
            char event[0x100];
            Platform::snprintf(event, sizeof(event),
                               "Player %i set TurnActive %i, TurnActiveCount: %i\r\n",
                               static_cast<int>(kPlayer.GetID()),
                               static_cast<int>(kPlayer.m_bIsTurnActive.get()),
                               static_cast<int>(ms_uiActiveCount));
            Platform::strncat(message, event, 0x117 - timeLength);
            Platform::LogEvent(L"net_message_debug", message, eventLength);
        }
    } else {
        const int eventLength = Platform::snprintf(
            message, sizeof(message),
            "Player %i set TurnActive %i, TurnActiveCount: %i\r\n",
            static_cast<int>(kPlayer.GetID()),
            static_cast<int>(kPlayer.m_bIsTurnActive.get()),
            static_cast<int>(ms_uiActiveCount));
        Platform::LogEvent(L"net_message_debug", message,
                           static_cast<unsigned int>(eventLength));
    }

    if (bState) {
        ms_abIsTurnComplete[static_cast<long>(kPlayer.GetID())] = false;
        ms_abNeedsTurnActivate[static_cast<long>(kPlayer.GetID())] = false;
        ms_abNeedsTurnActivateEvent[static_cast<long>(kPlayer.GetID())] = true;

        if (!ms_humanFirstActivated && kPlayer.IsHuman()) {
            ms_humanFirstActivated = true;
        }
        if (GameCore::Context::Globals::GetConfiguration()->IsHotseat() && kPlayer.IsHuman()) {
            GameCore::Context::Globals::GetGame()->GetPlayerManager().SetLocalPlayerTo(kPlayer.GetID());
        }
    }

    if (kPlayer.GetID() == GameCore::Context::Globals::GetLocalPlayer()) {
        const uint eventType = bState ? 0x11c07b90u : 0x6e63a083u;
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(eventType),
                                         static_cast<int>(kPlayer.GetID()));
    } else {
        const uint eventType = bState ? 0xd7b3572bu : 0xf16721cfu;
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(eventType),
                                         static_cast<int>(kPlayer.GetID()));
    }
}

// Linux XP2 RVA 0x2b5b7f0
void Processor::SetPlayerRevived(Instance & kPlayer) {
    SetTurnComplete(kPlayer, true, Events::TurnRequest::RequestSubTypes::NONE);
    ms_abProcessedTurnAutomation[static_cast<long>(kPlayer.GetID())] = true;
    ms_abNeedsTurnActivate[static_cast<long>(kPlayer.GetID())] = false;
}

// Linux XP2 RVA 0x2b5bb60
bool Processor::IsTurnComplete(const Instance & kPlayer) {
    return ms_abIsTurnComplete[static_cast<long>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5bb80
bool Processor::IsGameTurnComplete(Instance & kPlayer) {
    return ms_abIsGameTurnComplete[static_cast<long>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5bba0
bool Processor::SetGameTurnComplete(Instance & kPlayer, bool bState) {
    ms_abIsGameTurnComplete[static_cast<long>(kPlayer.GetID())] = bState;
    return true;
}

// Linux XP2 RVA 0x2b5bbc0
bool Processor::PreviouslyActiveThisTurn(Instance & kPlayer) {
    return !ms_abNeedsTurnActivateEvent[static_cast<long>(kPlayer.GetID())] && !kPlayer.IsTurnActive();
}

// Linux XP2 RVA 0x2b5bbf0
bool Processor::NeedsTurnActivate(const Instance & kPlayer) {
    if (kPlayer.IsAlive()) {
        if (!kPlayer.IsTurnActive()) {
            if (ms_abNeedsTurnActivate[static_cast<long>(kPlayer.GetID())]) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b5bc30
bool Processor::NeedsTurnActivateUpdate(const Instance & kPlayer) {
    if (kPlayer.IsAlive()) {
        if (kPlayer.IsTurnActive()) {
            if (ms_abNeedsTurnActivateEvent[static_cast<long>(kPlayer.GetID())]) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b5bc70
bool Processor::IsTurnActiveAndUpdated(const Instance & kPlayer) {
    if (kPlayer.IsAlive()) {
        if (kPlayer.IsTurnActive()) {
            if (!ms_abNeedsTurnActivateEvent[static_cast<long>(kPlayer.GetID())]) return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b5bcb0
bool Processor::NeedsSimultaneousActivate(const Instance & kPlayer) {
    if (NeedsTurnActivate(kPlayer)) {
        if (kPlayer.IsSimultaneousTurns()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b5bce0
bool Processor::NeedsSequentialActivate(const Instance & kPlayer) {
    if (NeedsTurnActivate(kPlayer)) {
        if (!kPlayer.IsSimultaneousTurns()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b5bd10
uint Processor::GetPhaseUpdateCount(const Instance & kPlayer) {
    return ms_UpdatesThisPhase[static_cast<long>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5bd30
uint Processor::GetTurnUpdateCount(const Instance & kPlayer) {
    return ms_UpdatesThisTurn[static_cast<long>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5bd50
uint Processor::GetAITurnUpdateCount(const Instance & kPlayer) {
    return ms_AIUpdatesThisTurn[static_cast<long>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5be70
bool Processor::IsHumanFirstActivated() {
    return ms_humanFirstActivated;
}

// Linux XP2 RVA 0x2b5c230
bool Processor::HasProcessedAutomation(Instance & kPlayer) {
    return ms_abProcessedTurnAutomation[static_cast<long>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5c3c0
PlayerTypes Processor::GetPlayerProcessingAutomation() {
    return ms_ePlayerProcessingAutomation;
}

// Linux XP2 RVA 0x2b5c610
uint Processor::GetActivePlayerCount() {
    return ms_uiActiveCount;
}

// Linux XP2 RVA 0x2b5c620
uint Processor::GetActiveAIPlayerCount() {
    uint count = 0;
    for (const auto* player : Manager::GetInstance().GetAlive()) {
        if (!player->IsHuman() && player->IsTurnActive()) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b5c6a0
uint Processor::GetActiveHumanPlayerCount() {
    uint count = 0;
    for (const auto* player : Manager::GetInstance().GetAlive()) {
        if (player->IsHuman() && player->IsTurnActive()) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b5c890
bool Processor::AnyNeedTurnActivate() {
    for (const auto* player : Manager::GetInstance().GetAlive()) {
        if (NeedsTurnActivate(*player)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b5b840
bool Processor::SetTurnComplete(Instance & kPlayer, bool bState, Events::TurnRequest::RequestSubTypes eRequestType) {
    ms_abIsTurnComplete[static_cast<long>(kPlayer.GetID())] = bState;
    if (bState) {
        auto& players = Manager::GetInstance();
        // XP2 calls the completing player's turn manager once per valid slot.
        for (int i = 0; i < 64; ++i) {
            if (players.IsValid(PlayerTypes(i)) && kPlayer.IsAlive()) {
                kPlayer.EditTurnManager().DoSetTurnComplete(eRequestType);
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x2b5c250
uint Processor::GetUnprocessedAutomationCount(bool ignoreGameTurnComplete) {
    uint count = 0;
    for (const auto* player : Manager::GetInstance().GetAlive()) {
        if (ms_abProcessedTurnAutomation[static_cast<long>(player->GetID())]) continue;
        if (ignoreGameTurnComplete && ms_abIsGameTurnComplete[static_cast<long>(player->GetID())]) continue;
        ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b5c300
IDList Processor::GetUnprocessedAutomationIDList() {
    IDList players;
    IDList::base_type& basePlayers = players;
    for (const auto* player : Manager::GetInstance().GetAlive()) {
        if (!ms_abProcessedTurnAutomation[static_cast<long>(player->GetID())]) basePlayers.push_back(player->GetID());
    }
    return players;
}

// Linux XP2 RVA 0x2b5acb0
void Processor::DoTurn(Instance & kPlayer) {
    kPlayer.EditTurnManager().DoTurn();
    ++ms_UpdatesThisPhase[static_cast<long>(kPlayer.GetID())];
    ++ms_UpdatesThisTurn[static_cast<long>(kPlayer.GetID())];
    if (!kPlayer.IsHuman()) ++ms_AIUpdatesThisTurn[static_cast<long>(kPlayer.GetID())];
}

// Linux XP2 RVA 0x2b5b1a0
void Processor::DoAutomation(Instance & kPlayer) {
    if (ms_abProcessedTurnAutomation[static_cast<long>(kPlayer.GetID())]) return;

    if (!GameCore::Phase::Processor::IsAllowTacticalCommands(kPlayer.GetID()) || !kPlayer.IsAlive()) {
        ms_abProcessedTurnAutomation[static_cast<long>(kPlayer.GetID())] = true;
        return;
    }

    const bool isHuman = kPlayer.IsHuman();
    ms_ePlayerProcessingAutomation = kPlayer.GetID();
    Units & units = kPlayer.EditUnits();
    auto unit = units.Begin();
    char eventBuffer[0x100];
    char message[0x117];

    bool hasUnitNeedingAttention = false;
    while (unit != units.End()) {
        GameCore::Unit::Instance & kUnit = *unit;
        const bool hasPendingOperations = kUnit.HasPendingOperations();
        GameCore::Unit::Operations::Manager::Edit().UpdateAutomation(&kUnit);

        if (isHuman && !GameCore::Unit::Operations::Manager::Get().IsDoingPartialMove(&kUnit) &&
            hasPendingOperations && ms_abIsTurnComplete[static_cast<long>(kPlayer.GetID())] &&
            kUnit.IsReadyToMove() && !kUnit.IsDelayedDeath() && !kUnit.IsAutomated() &&
            !kUnit.CanCyclePast()) {
            kUnit.SetNeedsAttention(true);

            unsigned long loggingEnabled = 1;
            unsigned long loggingOptions = 1;
            Platform::GetLoggingOptions(loggingEnabled, loggingOptions);
            if (loggingEnabled) {
                Platform::DateTime time;
                Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());

                const int playerID = static_cast<int>(kPlayer.GetID());
                const int unitID = static_cast<int>(kUnit.GetID());
                const uint eventLength = Platform::vscprintf_dargs(
                    "Player %i Unit %i has movement remaining after completing automation.  Attempting to turn active player.\r\n",
                    playerID, unitID);
                const uint timeLength = Platform::snprintf(
                    message, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t",
                    time.Year, time.Month, time.Day, time.Hour, time.Minute, time.Second);
                const uint combinedLength = eventLength + timeLength;
                if (combinedLength >= 0x118) {
                    const uint allocationSize = combinedLength + 1;
                    const unsigned long bufferSize = allocationSize;
                    char* event = static_cast<char*>(Platform::Malloc(
                        bufferSize,
                        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Player_Processor.cpp",
                        0x300, 3, 0));
                    char* fullMessage = static_cast<char*>(Platform::Malloc(
                        bufferSize,
                        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Player_Processor.cpp",
                        0x300, 3, 0));
                    Platform::memset(event, 0, bufferSize);
                    Platform::memset(fullMessage, 0, bufferSize);
                    const int messagePlayerID = static_cast<int>(kPlayer.GetID());
                    const int messageUnitID = static_cast<int>(kUnit.GetID());
                    Platform::snprintf(
                        event, combinedLength,
                        "Player %i Unit %i has movement remaining after completing automation.  Attempting to turn active player.\r\n",
                        messagePlayerID, messageUnitID);
                    Platform::strncat(fullMessage, message, bufferSize);
                    Platform::strncat(fullMessage, event, bufferSize);
                    Platform::LogEvent(L"net_message_debug", fullMessage, combinedLength);
                    Platform::Free(event);
                    Platform::Free(fullMessage);
                } else {
                    const int messagePlayerID = static_cast<int>(kPlayer.GetID());
                    const int messageUnitID = static_cast<int>(kUnit.GetID());
                    Platform::snprintf(
                        eventBuffer, sizeof(eventBuffer),
                        "Player %i Unit %i has movement remaining after completing automation.  Attempting to turn active player.\r\n",
                        messagePlayerID, messageUnitID);
                    Platform::strncat(message, eventBuffer, 0x117 - timeLength);
                    Platform::LogEvent(L"net_message_debug", message, eventLength);
                }
            } else {
                const uint eventLength = Platform::snprintf(
                    message, sizeof(message),
                    "Player %i Unit %i has movement remaining after completing automation.  Attempting to turn active player.\r\n",
                    static_cast<int>(kPlayer.GetID()), static_cast<int>(kUnit.GetID()));
                Platform::LogEvent(L"net_message_debug", message, eventLength);
            }
            hasUnitNeedingAttention = true;
        }

        ++unit;
    }

    ms_ePlayerProcessingAutomation = PlayerTypes::NO_PLAYER;

    const auto direction = GameCore::Diplomacy::ANY_DIRECTION;
    const bool hasDiplomacyWork =
        GameCore::Diplomacy::Manager::HasPendingSessionStatements(kPlayer.GetID(), direction) ||
        GameCore::Diplomacy::Manager::HasOpenSession(kPlayer.GetID(), PlayerTypes::NO_PLAYER) ||
        GameCore::Diplomacy::Manager::HasPendingSessionStatements(kPlayer.GetID(), direction) ||
        GameCore::Diplomacy::Manager::HasPendingAction(kPlayer.GetID(), direction) ||
        GameCore::Diplomacy::Manager::HasPendingDeal(kPlayer.GetID(), direction) ||
        GameCore::Diplomacy::Manager::HasPendingSessionStatements(
            PlayerControlTypes::AI_CONTROL, direction);

    using Request = GameCore::Events::TurnRequest::RequestSubTypes;
    Request requestType = Request::NONE;
    bool shouldRequestUnready = false;
    if (hasDiplomacyWork) {
        const bool anyMultiplayer = GameCore::Context::Globals::GetConfiguration()->IsAnyMultiplayer();
        shouldRequestUnready = !anyMultiplayer;
        if (anyMultiplayer) requestType = Request::DIPLOMACY;

        if (!GameCore::Context::Globals::GetConfiguration()->IsNetworkMultiplayer() &&
            GameCore::Context::Globals::GetEngineUtility()->IsRequestingPlayerReactivation(kPlayer.GetID())) {
            if (requestType == Request::NONE) requestType = Request::APP_UI;
            shouldRequestUnready = true;
        }
    }

    const bool noHumanUnits = !hasUnitNeedingAttention || !isHuman;
    if (!noHumanUnits || shouldRequestUnready) {
        Request reason = requestType == Request::NONE ? Request::UNIT_NEEDS_ORDERS : requestType;
        if (noHumanUnits) reason = requestType;
        if (RequestTurnUnready(kPlayer, reason)) {
            ms_abIsTurnComplete[static_cast<long>(kPlayer.GetID())] = false;
            SetTurnActive(kPlayer, true);
        }
    }

    if (ms_abIsTurnComplete[static_cast<long>(kPlayer.GetID())] || !isHuman) {
        ms_abProcessedTurnAutomation[static_cast<long>(kPlayer.GetID())] = true;
    }
}

// Linux XP2 RVA 0x2b5caa0
void Processor::PlayerTypeChanged(PlayerTypes ePlayer) {
    if (!Manager::GetInstance().IsValid(ePlayer)) return;
    const auto& player = Manager::GetInstance().GetPlayer(ePlayer);
    if (!player.IsHuman() && player.IsTurnActive()) Game::Processor::SetNeedsUpdate(true);
}

// Linux XP2 RVA 0x2b5a620
void Processor::Read(::Serialization::IStream & stream) {
    int version;
    stream >> version;
    Serialization::operator>><bool, 64>(stream, ms_abNeedsTurnActivateEvent);
    Serialization::operator>><bool, 64>(stream, ms_abNeedsFirstTurnActivate);
    Serialization::operator>><bool, 64>(stream, ms_abNeedsTurnActivate);
    Serialization::operator>><bool, 64>(stream, ms_abProcessedTurnAutomation);
    Serialization::operator>><bool, 64>(stream, ms_abIsTurnComplete);
    if (version >= 2) Serialization::operator>><bool, 64>(stream, ms_abIsGameTurnComplete);
    Serialization::operator>><uint, 64>(stream, ms_UpdatesThisPhase);
    Serialization::operator>><uint, 64>(stream, ms_UpdatesThisTurn);
    Serialization::operator>><uint, 64>(stream, ms_AIUpdatesThisTurn);
    stream >> ms_uiActiveCount;
    stream >> ms_humanFirstActivated;
}

// Linux XP2 RVA 0x2b5a6f0
void Processor::Write(::Serialization::OStream & stream) {
    stream << CurrentVersion;
    Serialization::operator<<<bool, 64>(stream, ms_abNeedsTurnActivateEvent);
    Serialization::operator<<<bool, 64>(stream, ms_abNeedsFirstTurnActivate);
    Serialization::operator<<<bool, 64>(stream, ms_abNeedsTurnActivate);
    Serialization::operator<<<bool, 64>(stream, ms_abProcessedTurnAutomation);
    Serialization::operator<<<bool, 64>(stream, ms_abIsTurnComplete);
    Serialization::operator<<<bool, 64>(stream, ms_abIsGameTurnComplete);
    Serialization::operator<<<uint, 64>(stream, ms_UpdatesThisPhase);
    Serialization::operator<<<uint, 64>(stream, ms_UpdatesThisTurn);
    Serialization::operator<<<uint, 64>(stream, ms_AIUpdatesThisTurn);
    stream << ms_uiActiveCount;
    stream << ms_humanFirstActivated;
}

// Linux XP2 RVA 0x2b5a8c0
void Processor::BeginTurn() {
    Manager & players = Manager::GetInstance();
    ms_humanFirstActivated = false;
    ms_uiActiveCount = 0;
    ms_ePlayerProcessingAutomation = PlayerTypes::NO_PLAYER;
    for (int i = 0; i < 64; ++i) {
        ms_abNeedsTurnActivateEvent[i] = true;
        ms_abNeedsFirstTurnActivate[i] = true;
        ms_abNeedsTurnActivate[i] = true;
        ms_abProcessedTurnAutomation[i] = false;
        ms_abIsTurnComplete[i] = false;
        ms_abIsGameTurnComplete[i] = false;
        ms_UpdatesThisTurn[i] = 0;
        ms_AIUpdatesThisTurn[i] = 0;
        const PlayerTypes id = static_cast<PlayerTypes>(i);
        if (!players.IsValid(id)) continue;
        Instance & player = players.GetPlayer(id);
        player.m_eEndTurnBlockingType = GameCore::EndTurnBlockingTypes::NO_ENDTURN_BLOCKING;
        if (player.IsAlive()) player.EditTurnManager().DoBeginTurn();
    }
}

// Linux XP2 RVA 0x2b5aa00
void Processor::EndTurn() {
    Platform::SimpleTimer timer;
    Manager & players = Manager::GetInstance();
    for (int i = 0; i < 64; ++i) {
        const PlayerTypes id = static_cast<PlayerTypes>(i);
        if (!players.IsValid(id)) continue;
        Instance & player = players.GetPlayer(id);
        if (player.IsAlive()) player.EditTurnManager().DoEndTurn();
    }
    const uint64 elapsed = static_cast<uint64>(timer.Peek() * 1000.0);
    const uint64 aiTime = GameCore::AI::Control::GetAccumulatedTurnTime();
    GameCore::AI::Control::ResetAccumulatedTurnTime();
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x1be52206u),
                                     static_cast<int>(elapsed), static_cast<int>(aiTime));
    GameCore::Messages::GameTurnComplete message(GameCore::Context::Globals::GetLocalPlayer());
    GameCore::Messages::Manager::BroadcastMessage(message);
}

// Linux XP2 RVA 0x2b5ab10
void Processor::BeginPhase() {
    for (const auto * player : Manager::GetInstance().GetAlive()) {
        if (player->IsHuman()) {
            ms_abNeedsTurnActivate[static_cast<long>(player->GetID())] = true;
        }
    }
    for (int i = 0; i < 64; ++i) ms_UpdatesThisPhase[i] = 0;
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0xd3f37746u), GameCore::Phase::Processor::GetCurrentPhase());
}

// Linux XP2 RVA 0x2b5abe0
void Processor::EndPhase() {
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x93dd170fu), GameCore::Phase::Processor::GetCurrentPhase());
}

// Linux XP2 RVA 0x2b5ac00
void Processor::DoTurnActivate(Instance & kPlayer) {
    const long id = static_cast<long>(kPlayer.GetID());
    if (!ms_abNeedsTurnActivateEvent[id]) return;
    const bool first = ms_abNeedsFirstTurnActivate[id];
    ms_abNeedsFirstTurnActivate[id] = false;
    ms_abNeedsTurnActivateEvent[id] = false;
    kPlayer.EditTurnManager().DoTurnActivate(first);
    GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x8953f126u),
                                     static_cast<int>(kPlayer.GetID()), static_cast<int>(first));
}

// Linux XP2 RVA 0x2b5ad20
void Processor::DoTurnDeactivate(Instance & kPlayer) {
    SetTurnActive(kPlayer, false);
    DoAutomation(kPlayer);
    if (!kPlayer.IsTurnActive()) {
        kPlayer.EditTurnManager().DoTurnDeactivate();
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x6c4dc5c4u),
                                         static_cast<int>(kPlayer.GetID()));
    } else {
        ms_abNeedsTurnActivateEvent[static_cast<long>(kPlayer.GetID())] = false;
        GameCore::Reporting::Event::Send(
            GameCore::Reporting::Event::Type(0x8953f126u, 0x07085d90u),
            static_cast<int>(kPlayer.GetID()), 0);
    }
}

// Linux XP2 RVA 0x2b5b8d0
bool Processor::RequestTurnUnready(PlayerTypes ePlayer, Events::TurnRequest::RequestSubTypes eRequestType) {
    if (static_cast<unsigned int>(ePlayer) <= 64u) {
        return RequestTurnUnready(GameCore::Context::Globals::GetPlayer(ePlayer), eRequestType);
    }
    unsigned long loggingEnabled = 1;
    unsigned long loggingOptions = 1;
    Platform::GetLoggingOptions(loggingEnabled, loggingOptions);
    if (loggingEnabled) {
        Platform::DateTime time;
        Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());
        const int playerID = static_cast<int>(ePlayer);
        const uint eventLength = Platform::vscprintf_dargs(
            "RequestTurnUnready Error, Invalid ePlayer=%i", playerID);
        char message[0x117];
        const uint timeLength = Platform::snprintf(
            message, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t", time.Year, time.Month,
            time.Day, time.Hour, time.Minute, time.Second);
        const uint combinedLength = eventLength + timeLength;
        if (combinedLength >= 0x118) {
            const uint allocationSize = combinedLength + 1;
            const unsigned long bufferSize = allocationSize;
            char * event = static_cast<char *>(Platform::Malloc(
                bufferSize, "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Player_Processor.cpp",
                0x186, 3, 0));
            char * fullMessage = static_cast<char *>(Platform::Malloc(
                bufferSize, "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Player_Processor.cpp",
                0x186, 3, 0));
            Platform::memset(event, 0, bufferSize);
            Platform::memset(fullMessage, 0, bufferSize);
            Platform::snprintf(event, combinedLength,
                               "RequestTurnUnready Error, Invalid ePlayer=%i", playerID);
            Platform::strncat(fullMessage, message, bufferSize);
            Platform::strncat(fullMessage, event, bufferSize);
            Platform::LogEvent(L"net_message_debug.log", fullMessage, combinedLength);
            Platform::Free(event);
            Platform::Free(fullMessage);
        } else {
            char event[0x100];
            Platform::snprintf(event, sizeof(event),
                               "RequestTurnUnready Error, Invalid ePlayer=%i", playerID);
            Platform::strncat(message, event, 0x117 - timeLength);
            Platform::LogEvent(L"net_message_debug.log", message, eventLength);
        }
    } else {
        char message[0x117];
        const int eventLength = Platform::snprintf(
            message, sizeof(message), "RequestTurnUnready Error, Invalid ePlayer=%i",
            static_cast<int>(ePlayer));
        Platform::LogEvent(L"net_message_debug.log", message, static_cast<unsigned int>(eventLength));
    }
    return false;
}

// Linux XP2 RVA 0x2b5bb00
bool Processor::RequestTurnUnready(Instance & kPlayer, Events::TurnRequest::RequestSubTypes eRequestType) {
    if (!GameCore::Phase::Processor::IsAllowTurnUnready(kPlayer.GetID())) return false;
    return GameCore::Context::Globals::GetEngineUtility()->RequestTurnUnready(kPlayer.GetID(), eRequestType);
}

// Linux XP2 RVA 0x2b5bd70
void Processor::UpdateEndTurnBlockingState(Instance & kPlayer) {
    auto blocking = GameCore::Reporting::Notification::Manager::Get().GetEndTurnBlocking(kPlayer.GetID());
    if (!ms_abIsTurnComplete[static_cast<long>(kPlayer.GetID())]) {
        GameCore::Reporting::Notification::Manager::Edit().Update(kPlayer.GetID());
        blocking = GameCore::Reporting::Notification::Manager::Get().GetEndTurnBlocking(kPlayer.GetID());
    }
    SetEndTurnBlockingState(kPlayer, blocking);
}

// Linux XP2 RVA 0x2b5be10
void Processor::SetEndTurnBlockingState(Instance & kPlayer, EndTurnBlockingTypes eEndTurnBlockingType) {
    const EndTurnBlockingTypes previous = kPlayer.m_eEndTurnBlockingType;
    if (previous == eEndTurnBlockingType) return;
    kPlayer.m_eEndTurnBlockingType = eEndTurnBlockingType;
    if (kPlayer.GetID() == GameCore::Context::Globals::GetLocalPlayer()) {
        GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x55f15a7bu),
                                         static_cast<int>(previous), static_cast<int>(eEndTurnBlockingType));
    }
}

// Linux XP2 RVA 0x2b5be80
void Processor::SetSimultaneousTurns(PlayerTypes ePlayer, bool bState) {
    Instance & player = GameCore::Context::Globals::GetPlayer(ePlayer);
    if (player.m_bDynamicTurnsSimultaneousMode.get() == bState) return;
    CopyAssignment(player.m_bDynamicTurnsSimultaneousMode, bState);
    if (!GameCore::Phase::Processor::HasDynamicTurnPhases()) return;
    if (bState) {
        Localization::String szMessage;
        szMessage = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_SIMULTANEOUS_TURNS"));
        Localization::String szSummary;
        szSummary = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_SIMULTANEOUS_TURNS_TT"));
        const GameCore::Reporting::Notification::Type type(0x2f25b411u);
        const GameCore::Player::ComponentID componentID(
            ePlayer, 0, GameCore::Player::ComponentID::PLAYER);
        GameCore::Reporting::Notification::Send(ePlayer, type, componentID, szMessage, szSummary);
    } else {
        Localization::String szMessage;
        szMessage = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_SEQUENTIAL_TURNS"));
        Localization::String szSummary;
        szSummary = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_SEQUENTIAL_TURNS_TT"));
        const GameCore::Reporting::Notification::Type type(0x798f27ffu);
        const GameCore::Player::ComponentID componentID(
            ePlayer, 0, GameCore::Player::ComponentID::PLAYER);
        GameCore::Reporting::Notification::Send(ePlayer, type, componentID, szMessage, szSummary);
    }
}

// Linux XP2 RVA 0x2b5c0d0
void Processor::GetUnitCounts(const Instance & kPlayer, Processor::UnitCounts & kCounts) {
    const Units & units = kPlayer.GetUnits();
    const bool human = kPlayer.IsHuman();
    auto unit = units.Begin();
    while (unit != units.End()) {
        const GameCore::Unit::Instance & kUnit = *unit;
        ++kCounts.m_uiTotalUnits;
        if (human || !kUnit.HasProcessedTurn()) {
            if (!kUnit.IsDelayedDeath()) {
                if (kUnit.NeedsAttention()) ++kCounts.m_uiNeedsAttentionCount;
                if (kUnit.CanMove() && !kUnit.CanCyclePast()) {
                    ++kCounts.m_uiCanMoveCount;
                    if (!kUnit.IsReadyToMove() ||
                        (kUnit.IsAutomated() && kUnit.GetAIType() != GameCore::UnitAITypes::NO_UNIT_AI) ||
                        (kUnit.GetFormation()->HasMoved() && !kUnit.NeedsAttention())) {
                        ++kCounts.m_uiAutomatedMoveCount;
                    }
                }
            }
        }
        ++unit;
    }
}

// Linux XP2 RVA 0x2b5c3d0
void Processor::DoOverstackedCheck(Instance & kPlayer) {
    if (!kPlayer.IsHuman()) {
        using UnitIDArray = Types::Vector<unsigned int, Types::LinearAlloc::Default<1, 0>>;
        UnitIDArray kUnitIDs;
        Units & kUnits = kPlayer.EditUnits();
        kUnits.GetUnitIDs(kUnitIDs);
        for (UnitIDArray::const_iterator itr = kUnitIDs.begin(); itr != kUnitIDs.end(); ++itr) {
            GameCore::Unit::Instance * pkUnit = kUnits.Find(*itr);
            if (pkUnit) {
                bool bMoveMe = false;
                int iNumTurnsFortified = pkUnit->GetFortifyTurns();
                const GameCore::Map::Plot::Instance * pkPlot = pkUnit->GetPlot();
                (void)pkPlot;
                const GameCore::Map::ComponentIDFixedVector & kPlotUnits =
                    GameCore::Context::Globals::GetMap()->GetUnits().GetUnits(pkUnit->GetLayeredLocation());
                for (GameCore::Map::ComponentIDFixedVector::const_iterator itrUnit = kPlotUnits.begin();
                     itrUnit != kPlotUnits.end(); ++itrUnit) {
                    GameCore::Unit::Instance * pkPlotUnit =
                        GameCore::Context::Globals::GetPlayer(itrUnit->GetOwner())
                            .GetUnits().Find(itrUnit->GetID());
                    if (pkPlotUnit && pkUnit != pkPlotUnit) {
                        if (pkPlotUnit->GetOwner() == pkUnit->GetOwner()) {
                            if (GameCore::Unit::Placement::CanShareLocation(pkUnit, pkPlotUnit) &&
                                GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(pkUnit, kPlotUnits, false) >
                                    GameCore::Context::Globals::GetParameters()->PLOT_UNIT_LIMIT()) {
                                if (pkPlotUnit->GetFortifyTurns() >= iNumTurnsFortified) {
                                    bMoveMe = true;
                                }
                            }
                        }
                    }
                }
                if (bMoveMe) {
                    GameCore::Unit::Placement::ValidateRange(pkUnit, 1, true);
                    break;
                }
                GameCore::Unit::Manager::Edit().DoDelayedDeath(pkUnit);
            }
        }
    }
}

// Linux XP2 RVA 0x2b5c720
void Processor::Update(Instance & kPlayer) {
    String::Buffer<256, String::ASCII> message;
    GameCore::Stopwatch stopwatch(nullptr, 0x762684d8u, nullptr, 0, false, true);
    const bool turnActive = kPlayer.IsTurnActive();
    if (turnActive) {
        DoTurnActivate(kPlayer);
        DoTurn(kPlayer);
        if (ms_UpdatesThisPhase[static_cast<long>(kPlayer.GetID())] == 1) {
            kPlayer.m_eEndTurnBlockingType = static_cast<GameCore::EndTurnBlockingTypes>(-1);
        }
        UpdateEndTurnBlockingState(kPlayer);
    } else {
        kPlayer.GetAiControlManager().DoTurn();
    }
    if (kPlayer.IsHuman()) {
        stopwatch.SetDisabled(true);
    } else if (GameCore::Stopwatch::GetGlobalEnabled()) {
        message.Format("Player::Processor::Update player=%d turnActive=%d turn=%d",
                       static_cast<int>(kPlayer.GetID()), static_cast<int>(turnActive),
                       static_cast<int>(GameCore::Game::GetInstance().GetCurrentGameTurn()));
        stopwatch.SetMessage(message.c_str());
        stopwatch.SetData0(static_cast<int>(kPlayer.GetID()));
    }
}

// Linux XP2 RVA 0x2b5c8f0
uint32 Processor::GetPhaseTimeLimitForPlayer(PlayerTypes playerID, bool scaleOffTurn) {
    (void)playerID;
    if (Game::Processor::IsTurnProcessing() || GameCore::Phase::Processor::GetCurrentPhase() == -1) return 0;
    const auto & alive = Manager::GetInstance().GetAlive();
    auto player = alive.begin();
    if (player == alive.end()) return 0;
    Instance * firstPlayer = *player;
    if (scaleOffTurn && !firstPlayer->IsTurnActive()) {
        int turns = static_cast<int>(CountSeqHumanTurnsUntilPlayerTurn(firstPlayer->GetID(), false));
        if (turns == 0) turns = 1;
        return static_cast<uint32>(GameCore::Phase::Processor::GetPhaseTimeLimit() * turns);
    }
    return GameCore::Phase::Processor::GetPhaseTimeLimit();
}

// Linux XP2 RVA 0x2b5c990
uint32 Processor::CountSeqHumanTurnsUntilPlayerTurn(PlayerTypes playerID, bool onlyCountFinishedPlayers) {
    uint32 totalPlayersWaitingOn = 0;
    uint turnOrderIdx = 0;
    uint32 finishedPlayersWaitingOn = 0;
    for (; turnOrderIdx < 64; ++turnOrderIdx) {
        const int turnOrderPlayerID = Game::Processor::GetPlayerIDForTurnOrder(turnOrderIdx);
        Manager & players = Manager::GetInstance();
        if (!players.IsValid(static_cast<PlayerTypes>(turnOrderPlayerID))) continue;
        Instance & kTurnOrderPlayer =
            GameCore::Context::Globals::GetPlayer(static_cast<PlayerTypes>(turnOrderPlayerID));
        if (kTurnOrderPlayer.GetID() == playerID) {
            if (ms_abNeedsTurnActivate[static_cast<long>(playerID)]) break;
            continue;
        }
        if (!kTurnOrderPlayer.IsAlive() || !kTurnOrderPlayer.IsHuman() ||
            kTurnOrderPlayer.IsSimultaneousTurns()) continue;
        ++totalPlayersWaitingOn;
        if (!ms_abNeedsTurnActivate[static_cast<long>(kTurnOrderPlayer.GetID())] &&
            !kTurnOrderPlayer.IsTurnActive()) ++finishedPlayersWaitingOn;
    }
    return onlyCountFinishedPlayers ? finishedPlayersWaitingOn : totalPlayersWaitingOn;
}

} // namespace GameCore::Player
