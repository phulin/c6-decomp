#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Processor.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Autoplay_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Phase_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Reconstruction/inc/GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Stopwatch.inl"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Reconstruction/src/Platform/Logging.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Reconstruction/src/Serialization/ContainerStreams.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitEfficiencyManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/GameCore/Interfaces/IEngineUtility1.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.inl"
#include "Reconstruction/auto/Platform/Functions.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

template<class T, size_t N, bool Overflow, class Allocator>
AutoVariableString& operator<<(AutoVariableString&, const eastl::fixed_vector<T, N, Overflow, Allocator>&);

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
    const std::int64_t playerIndex = static_cast<std::int64_t>(ePlayer);
    if (ms_aiLastTurnInitialAIProcessed[playerIndex] == iCurrentTurn) return;

    Player::Instance & kPlayer = Context::Globals::GetPlayer(ePlayer);
    Player::Processor::UnitCounts kCounts;
    Player::Processor::GetUnitCounts(kPlayer, kCounts);
    if (kPlayer.IsTurnActive() && kCounts.m_uiAutomatedMoveCount != 0) return;

    ms_aiLastTurnInitialAIProcessed[playerIndex] = iCurrentTurn;
    if (Context::Globals::GetLocalPlayer() == ePlayer) {
        Context::Globals::GetEngineUtility()->SendMessage(0x91d5ac36u);
    }
}

// The logging macro evaluates its arguments once for sizing and again for formatting.
#define LOG_TURN(line, ...) do { \
    std::uint64_t loggingEnabled = 1; \
    std::uint64_t loggingOptions = 1; \
    char message[0x117]; \
    const uint maxMessageSize = 0x117; \
    uint eventLength; \
    Platform::GetLoggingOptions(loggingEnabled, loggingOptions); \
    if (loggingEnabled) { \
        Platform::DateTime time; \
        Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch()); \
        char stackEvent[0x100]; \
        eventLength = Platform::vscprintf_dargs(__VA_ARGS__); \
        const uint timestampLength = Platform::snprintf( \
            message, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t", \
            time.Year, time.Month, time.Day, time.Hour, time.Minute, time.Second); \
        const uint totalLength = eventLength + timestampLength; \
        if (totalLength >= 0x118) { \
            const uint allocationSize = totalLength + 1; \
            const char* const allocationPath = \
                C6_SRC_CORE_COMMON("Game_Processor.cpp"); \
            char* event = static_cast<char*>(Platform::Malloc( \
                allocationSize, allocationPath, line, 3, 0)); \
            char* fullMessage = static_cast<char*>(Platform::Malloc( \
                allocationSize, allocationPath, line, 3, 0)); \
            Platform::memset(event, 0, allocationSize); \
            Platform::memset(fullMessage, 0, allocationSize); \
            Platform::snprintf(event, totalLength, __VA_ARGS__); \
            Platform::strncat(fullMessage, message, totalLength); \
            Platform::strncat(fullMessage, event, totalLength); \
            Platform::LogEvent(L"net_message_debug.log", fullMessage, totalLength); \
            Platform::Free(event); \
            Platform::Free(fullMessage); \
        } else { \
            Platform::snprintf(stackEvent, 0x100, __VA_ARGS__); \
            Platform::strncat(message, stackEvent, maxMessageSize - timestampLength); \
            Platform::LogEvent(L"net_message_debug.log", message, \
                totalLength < maxMessageSize ? totalLength : maxMessageSize); \
        } \
    } else { \
        eventLength = Platform::snprintf( \
            message, maxMessageSize, __VA_ARGS__); \
        Platform::LogEvent(L"net_message_debug.log", message, eventLength); \
    } \
} while (false)

// Linux XP2 RVA 0x2a0b390
void Processor::InitializePostLoad() {
    Configuration::Game::Instance & kGameConfig = Configuration::Game::EditInstance();
    const TurnPhaseTypes curPhaseType = kGameConfig.GetTurnPhaseType();
    const TurnPhaseTypes lastPhaseType = kGameConfig.GetLastTurnPhaseType();
    if (curPhaseType == lastPhaseType) return;

    LOG_TURN(212, "Game Processor is validating game state for turn mode change.  "
                  "Current TurnPhaseType=%i, Save File TurnPhaseType=%i.\r\n", curPhaseType, lastPhaseType);
    PlayerTypes firstSeqActiveHumanPlayer = PlayerTypes::NO_PLAYER;
    for (Player::Instance* pkPlayer : Context::Globals::GetPlayerManager().EditAlive()) {
        if (pkPlayer->IsHuman() && pkPlayer->IsTurnActive() && !pkPlayer->IsSimultaneousTurns() &&
            (firstSeqActiveHumanPlayer == PlayerTypes::NO_PLAYER || pkPlayer->GetID() < firstSeqActiveHumanPlayer)) {
            firstSeqActiveHumanPlayer = pkPlayer->GetID();
        }
    }

    if (firstSeqActiveHumanPlayer != PlayerTypes::NO_PLAYER) {
        for (Player::Instance * pkPlayer : Context::Globals::GetPlayerManager().EditAlive()) {
            if (!pkPlayer->IsHuman() || pkPlayer->IsSimultaneousTurns()) continue;
            if (pkPlayer->IsTurnActive() && pkPlayer->GetID() != firstSeqActiveHumanPlayer) {
                LOG_TURN(247, "Deactivating Duplicate Turn Active Sequential Human Player %i\r\n", pkPlayer->GetID());
                Player::Processor::SetTurnActive(*pkPlayer, false);
                Player::Processor::SetNeedsTurnActivate(*pkPlayer, true);
            }
            if (kGameConfig.IsPlayByCloud() &&
                pkPlayer->GetID() > firstSeqActiveHumanPlayer &&
                !Player::Processor::NeedsTurnActivate(*pkPlayer)) {
                LOG_TURN(257, "Setting NeedsTurnActivate for Human Player %i to sync up with future "
                              "FiraxisLive Turn Order.\r\n", pkPlayer->GetID());
                Player::Processor::SetNeedsTurnActivate(*pkPlayer, true);
            }
        }
    }

    if (!ms_bTurnComplete && !ms_bAdvanceTurn && !ms_bNewGame) {
        for (Player::Instance * pkPlayer : Context::Globals::GetPlayerManager().EditAlive()) {
            if (pkPlayer->IsHuman() && Player::Processor::NeedsSimultaneousActivate(*pkPlayer)) {
                LOG_TURN(274, "Setting Simultaneous Turn Mode Player %i to Turn Active.\r\n", pkPlayer->GetID());
                Player::Processor::SetTurnActive(*pkPlayer, true);
            }
        }
    }

    kGameConfig.SetLastTurnPhaseType(curPhaseType);
    GameCore::Reporting::ConfigurationEvent::Send(
        GameCore::Reporting::ConfigurationEvent::Type(0x2e6f8494u, Configuration::Game::Key_LastTurnPhaseType),
        kGameConfig.EditRootValues());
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
        Player::Processor::SetSimultaneousTurns(pkPlayer->GetID(), (!pkPlayer->IsHuman() ||
            !pkPlayer->GetDiplomacy().IsAtWarWithHumans()));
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
    GameCore::Reporting::Event::Send(0x1e39e493u,
        Context::Globals::GetGame()->m_iCurrentTurn.get() + static_cast<int>(ms_bAdvanceTurn));
    Player::Processor::BeginTurn();
    Phase::Processor::BeginTurn();
    if (ms_bAdvanceTurn) {
        GameCore::Game::Instance * game = Context::Globals::GetGame();
        int nextTurn = game->m_iCurrentTurn.get() + 1;
        game->m_iCurrentTurn = std::move(nextTurn);
    }

    LOG_TURN(525, "Game Turn: %i\r\n", Context::Globals::GetGame()->m_iCurrentTurn.get());

    GameCore::Game::Instance * game = Context::Globals::GetGame();
    game->DoBeginTurn();
    GameCore::Reporting::Event::Send(0x21535587u,
        Context::Globals::GetGame()->m_iCurrentTurn.get());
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

    LOG_TURN(551, "Game Turn Ended: %i\r\n", Context::Globals::GetGame()->m_iCurrentTurn.get());

    GameCore::Reporting::Event::Send(0x66ade3b3u,
        Context::Globals::GetGame()->m_iCurrentTurn.get());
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
    GameCore::Stopwatch kStopwatch("Game::Processor::Update", 0x239a5f04u, nullptr, 0, false, true);
    Game::Autoplay::Manager::Update();
    ms_bNeedsUpdate = false;
    bool bShowProfile = false;
    bool bDone = false;

    if (IsNewTurn()) {
        BeginTurn();
        GameCore::Game::PlayerArray kPlayersToProcess;
        GetPlayersToProcess(kPlayersToProcess);
        for (auto itr = kPlayersToProcess.begin(); itr != kPlayersToProcess.end(); ++itr) {
            const Player::Instance & kPlayer = Context::Globals::GetPlayer(*itr);
            if (kPlayer.IsHuman() && kPlayer.IsAlive()) bDone = true;
        }
        bShowProfile = true;
    }

    int iLoop = 0;
    while (!bDone) {
        GameCore::Game::PlayerArray kPlayersToProcess;
        GetPlayersToProcess(kPlayersToProcess);
        for (auto itr = kPlayersToProcess.begin(); itr != kPlayersToProcess.end(); ++itr) {
            Player::Instance & kPlayer = Context::Globals::GetPlayer(*itr);
            if (kPlayer.IsHuman()) bDone = true;
            bShowProfile |= kPlayer.IsAlive() && !kPlayer.IsHuman();
            Player::Processor::Update(kPlayer);
        }

        // XP2 constructs both arrays, then clears and reuses kPlayersToProcess
        // for the deactivation pass at Game_Processor.cpp line 689.
        GameCore::Game::PlayerArray kPlayersToDeactivate;
        GetPlayersToDeactivate(kPlayersToProcess);
        for (auto itr = kPlayersToProcess.begin(); itr != kPlayersToProcess.end(); ++itr) {
            Player::Instance & kPlayer = Context::Globals::GetPlayer(*itr);
            bShowProfile |= kPlayer.IsAlive() && !kPlayer.IsHuman();
            Player::Processor::DoTurnDeactivate(kPlayer);
        }

        if (Player::Processor::GetActivePlayerCount() == 0) {
            const bool hasProgressedPhase = ActivateNextPlayer();
            if (Player::Manager::GetInstance().GetAliveMajorIDs().size() == 0) {
                LOG_TURN(707, "Game Processor Update, all major civs are dead, game will not advance to next turn.\r\n");
            }
            if (Player::Processor::GetActivePlayerCount() == 0 && !hasProgressedPhase &&
                Player::Manager::GetInstance().GetAliveMajorIDs().size() != 0) {
                if (Player::Processor::GetUnprocessedAutomationCount(true) != 0) {
                    AutoVariableString unprocessedPlayerList;
                    unprocessedPlayerList << Player::Processor::GetUnprocessedAutomationIDList();
                    LOG_TURN(719, "Unprocessed Automation At End of Game Turn! ActivePlayerCount: %i, "
                                  "UnprocessedAutomationPlayers: %s\r\n",
                             Player::Processor::GetActivePlayerCount(), unprocessedPlayerList.c_str());
                }
                bShowProfile = true;
                EndTurn();
            }
            bDone = !hasProgressedPhase;
        }

        Context::Globals::GetGame()->GetGlobalAi().WaitForJobs();
        if (!bDone) {
            if (!Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
                for (const Player::Instance * pkPlayer : Player::Manager::GetInstance().GetAlive()) {
                    if (pkPlayer->IsTurnActive()) {
                        const PlayerTypes ePlayer = pkPlayer->GetID();
                        if (Diplomacy::Manager::HasPendingSessionStatements(ePlayer, Diplomacy::ANY_DIRECTION) ||
                            Diplomacy::Manager::HasPendingAction(ePlayer, Diplomacy::ANY_DIRECTION) ||
                            Diplomacy::Manager::HasOpenSession(ePlayer, PlayerTypes::NO_PLAYER) ||
                            Diplomacy::Manager::HasPendingDeal(ePlayer, Diplomacy::ANY_DIRECTION) ||
                            Diplomacy::Manager::HasPendingSessionStatements(PlayerControlTypes::AI_CONTROL,
                                                                             Diplomacy::OUTGOING)) {
                            bDone = true;
                            break;
                        }
                    }
                }
            }
        }
        if (!bDone) {
            ++iLoop;
            if (iLoop >= 100) break;
        }
    }

    kStopwatch.SetDisabled(!bShowProfile);
    Game::Autoplay::Manager::Update();
}

#undef LOG_TURN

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
