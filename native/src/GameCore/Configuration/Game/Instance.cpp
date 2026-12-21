#include "GameCore/AI/Functions.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/CultureAi.hpp"
#include "GameCore/AI/Diplomatic.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Homeland.hpp"
#include "GameCore/AI/InfluenceMap.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Planning/Manager.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/AI/Research.hpp"
#include "GameCore/AI/Tactical.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Repository.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/VictoryManager.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Lua/GameSignals.hpp"
#include "GameCore/Map/Generator.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/WorldBuilder/Player/Serializer.hpp"
#include "GameEffects/Instance.hpp"
#include "Localization/String.hpp"
#include "Data/VariantKey.hpp"
#include "Data/TypedVariantVector.hpp"
#include "GameCore/Configuration/Predicates.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/StartEra.hpp"
#include "Platform/Memory.hpp"
#include "Platform/Logging.hpp"
#include "Platform/String.hpp"

namespace Localization { String Lookup(const char* key); }

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x28e4460
Instance::Instance() : m_pkRootVariants(nullptr), m_bOwnsValues(false) { Initialize(); }

// Linux XP2 RVA 0x28e4d50
bool Instance::IsSynchronousMultiplayer() const {
    return IsHotseat() || IsPlayByCloud();
}

} // namespace GameCore::Configuration::Game

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x28e46d0
Instance::~Instance() {
    if (m_bOwnsValues) delete m_pkRootVariants;
}

} // namespace GameCore::Configuration::Game

// Linux XP2 RVA 0x263da90
const GameCore::Configuration::Game::PlayerInstanceList & GameCore::Configuration::Game::Instance::GetPlayers() const { return m_aPlayerConfigurations; }

// Linux XP2 RVA 0x28e8a80
const GameCore::Configuration::Map::Instance & GameCore::Configuration::Game::Instance::GetMapConfiguration() const { return m_kMapConfiguration; }

// Linux XP2 RVA 0x2003e70
const GameCore::Configuration::Game::PlayerIDList & GameCore::Configuration::Game::Instance::GetParticipantsIDs() const { return m_aParticipantIDs; }

// Linux XP2 RVA 0x2792270
const GameCore::Configuration::Game::PlayerList & GameCore::Configuration::Game::Instance::GetParticipants() const { return m_aParticipants; }

// Linux XP2 RVA 0x263d830
GameCore::Configuration::Game::PlayerInstanceList & GameCore::Configuration::Game::Instance::EditPlayers() { return m_aPlayerConfigurations; }

// Linux XP2 RVA 0x28eabf0
GameCore::Configuration::Map::Instance & GameCore::Configuration::Game::Instance::EditMapConfiguration() { return m_kMapConfiguration; }

namespace GameCore::Configuration::Game {

extern Data::VariantKey Key_Game;
extern Data::VariantKey Key_GameMode;
extern Data::VariantKey Key_GameHandicap;
extern Data::VariantKey Key_GameRealism;
extern Data::VariantKey Key_EnabledMods;
extern Data::VariantKey Key_ModID;
extern Data::VariantKey Key_ModTitle_Loc;
extern Data::VariantKey Key_LastTurnPhaseType;
extern Data::VariantKey Key_MaxTurns;
extern Data::VariantKey Key_QuickMovement;
extern Data::VariantKey Key_RuleSet;
extern Data::VariantKey Key_StartEra;
extern Data::VariantKey Key_StartTurn;
extern Data::VariantKey Key_StartYear;
extern Data::VariantKey Key_SyncRandomSeed;
extern Data::VariantKey Key_TurnLimitType;
extern Data::VariantKey Key_TurnPhaseType;
extern Data::VariantKey Key_TurnTimerType;
extern Data::VariantKey Key_GameSpeedType;
extern Data::VariantKey Key_CalendarType;
extern Data::VariantKey Key_WorldBuilder;

// Linux XP2 RVA 0x28e47b0
int Instance::GetStartTurn() const {
    return m_pkGameVariants->GetVariant(Key_StartTurn);
}

// Linux XP2 RVA 0x28e47d0
int Instance::GetStartYear() const {
    return m_pkGameVariants->GetVariant(Key_StartYear);
}

// Linux XP2 RVA 0x28e4810
GameCore::TurnLimitTypes Instance::GetTurnLimitType() const {
    return GameCore::TurnLimitTypes(int(m_pkGameVariants->GetVariant(Key_TurnLimitType)));
}

// Linux XP2 RVA 0x28e4870
GameCore::TurnPhaseTypes Instance::GetTurnPhaseType() const {
    if (!IsNetworkMultiplayer()) return GameCore::TurnPhaseTypes::TURNPHASE_SINGLEPLAYER;
    return GameCore::TurnPhaseTypes(int(m_pkGameVariants->GetVariant(Key_TurnPhaseType)));
}

// Linux XP2 RVA 0x28e4910
GameCore::TurnPhaseTypes Instance::GetLastTurnPhaseType() const {
    const auto* value = m_pkGameVariants->FindVariant(Key_LastTurnPhaseType);
    if (value) return GameCore::TurnPhaseTypes(int(*value));
    return GameCore::TurnPhaseTypes::NO_TURN_PHASE;
}

// Linux XP2 RVA 0x28e4940
void Instance::SetLastTurnPhaseType(GameCore::TurnPhaseTypes newType) {
    m_pkGameVariants->SetVariant(Key_LastTurnPhaseType, int(newType));
}

// Linux XP2 RVA 0x28e4960
GameCore::GameSpeedTypes Instance::GetGameSpeedType() const {
    return GameCore::GameSpeedTypes(int(m_pkGameVariants->GetVariant(Key_GameSpeedType)));
}

// Linux XP2 RVA 0x28e4980
GameCore::CalendarTypes Instance::GetCalendarType() const {
    return GameCore::CalendarTypes(int(m_pkGameVariants->GetVariant(Key_CalendarType)));
}

// Linux XP2 RVA 0x28e49a0
GameCore::EraTypes Instance::GetStartEra() const {
    return GameCore::EraTypes(int(m_pkGameVariants->GetVariant(Key_StartEra)));
}

// Linux XP2 RVA 0x28e49c0
void Instance::SetStartEra(GameCore::EraTypes era) {
    const auto* startEra = GameCore::Definitions::GetStartEraDefinitions().Find(uint(era));
    if (startEra) m_pkGameVariants->SetVariant(Key_StartEra, int(startEra->GetEraTypeHash()));
}

// Linux XP2 RVA 0x28e4a20
uint32 Instance::GetSyncRandomSeed() const {
    unsigned long loggingEnabled = 1;
    unsigned long loggingOptions = 1;
    Platform::DateTime time;
    char message[0x117];
    Platform::GetLoggingOptions(loggingEnabled, loggingOptions);
    if (loggingEnabled) {
        Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());

        uint messageLength = Platform::vscprintf_dargs(
            "Random Sync Seed: %u\r\n",
            static_cast<uint>(m_pkGameVariants->GetVariant(Key_SyncRandomSeed)));
        const uint timeLength = Platform::snprintf(
            message, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t", time.Year,
            time.Month, time.Day, time.Hour, time.Minute, time.Second);
        messageLength += timeLength;
        if (messageLength >= 0x118) {
            const uint allocationSize = messageLength + 1;
            const unsigned long bufferSize = allocationSize;
            char* event = static_cast<char*>(Platform::Malloc(
                bufferSize, "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Configuration_Game.cpp",
                0xa9, 3, 0));
            char* fullMessage = static_cast<char*>(Platform::Malloc(
                bufferSize, "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Configuration_Game.cpp",
                0xa9, 3, 0));
            Platform::memset(event, 0, bufferSize);
            Platform::memset(fullMessage, 0, bufferSize);
            Platform::snprintf(
                event, messageLength, "Random Sync Seed: %u\r\n",
                static_cast<uint>(m_pkGameVariants->GetVariant(Key_SyncRandomSeed)));
            Platform::strncat(fullMessage, message, bufferSize);
            Platform::strncat(fullMessage, event, bufferSize);
            Platform::LogEvent(L"net_message_debug", fullMessage, messageLength);
            Platform::Free(event);
            Platform::Free(fullMessage);
        } else {
            char event[0x100];
            Platform::snprintf(
                event, sizeof(event), "Random Sync Seed: %u\r\n",
                static_cast<uint>(m_pkGameVariants->GetVariant(Key_SyncRandomSeed)));
            Platform::strncat(message, event, 0x117 - timeLength);
            Platform::LogEvent(L"net_message_debug", message, messageLength);
        }
    } else {
        const int eventLength = Platform::snprintf(
            message, sizeof(message), "Random Sync Seed: %u\r\n",
            static_cast<uint>(m_pkGameVariants->GetVariant(Key_SyncRandomSeed)));
        Platform::LogEvent(L"net_message_debug", message,
                           static_cast<unsigned int>(eventLength));
    }
    return m_pkGameVariants->GetVariant(Key_SyncRandomSeed);
}

// Linux XP2 RVA 0x28e4cb0
GameCore::HandicapTypes Instance::GetHandicapType() const {
    return GameCore::HandicapTypes(int(m_pkGameVariants->GetVariant(Key_GameHandicap)));
}

// Linux XP2 RVA 0x28e4dd0
bool Instance::IsTeamInUse(GameCore::TeamTypes team) const {
    for (const auto& player : m_aPlayerConfigurations) {
        if (player.IsParticipant() && player.GetTeam() == team) return true;
    }
    return false;
}

// Linux XP2 RVA 0x28e4e30
GameCore::RealismSettingTypes Instance::GetRealism() const {
    const auto* value = m_pkGameVariants->FindVariant(Key_GameRealism);
    if (value) return GameCore::RealismSettingTypes(int(*value));
    return GameCore::RealismSettingTypes(2);
}

// Linux XP2 RVA 0x28e4ea0
const GameCore::Configuration::Player::Instance& Instance::GetPlayerConfiguration(uint playerIndex) const {
    if (playerIndex >= 64) return m_kEmptyPlayerConfiguration;
    return m_aPlayerConfigurations[playerIndex];
}

// Linux XP2 RVA 0x28e4ed0
uint Instance::GetParticipatingPlayerCount(bool fullCivsOnly) const {
    uint count = 0;
    for (const auto& player : m_aPlayerConfigurations) {
        if (player.IsParticipant() &&
            (!fullCivsOnly || player.GetCivilizationLevelTypeID() ==
                                  GameCore::CivilizationLevelTypes::CIVILIZATION_LEVEL_FULL_CIV)) {
            ++count;
        }
    }
    return count;
}

// Linux XP2 RVA 0x28e4fa0
GameCore::PlayerTypes Instance::GetFirstAvailablePlayer() const {
    for (const auto& player : m_aPlayerConfigurations) {
        if (player.IsAvailable()) return player.GetID();
    }
    return GameCore::PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x28e5010
GameCore::PlayerTypes Instance::GetFirstNotInUsePlayer() const {
    for (const auto& player : m_aPlayerConfigurations) {
        if (!player.IsInUse()) return player.GetID();
    }
    return GameCore::PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x28e5170
uint Instance::GetHiddenPlayerCount() const {
    uint count = 0;
    for (const auto& player : m_aPlayerConfigurations) count += player.IsHidden();
    return count;
}

// Linux XP2 RVA 0x28e52f0
Localization::String Instance::GetTeamName(GameCore::TeamTypes team) const {
    if (team == GameCore::TeamTypes::NO_TEAM)
        return Localization::Lookup("LOC_TEAM_UNKNOWN_NAME");

    Localization::String name = Localization::Lookup("LOC_TEAM_GENERIC_NAME");
    name.PushArgument(int(team));
    return name;
}

// Linux XP2 RVA 0x28e57e0
std::vector<std::pair<const char*, const char*>> Instance::GetEnabledMods() const {
    std::vector<std::pair<const char*, const char*>> mods;
    const auto* enabledMods = m_pkGameVariants->FindVariant(Key_EnabledMods);
    if (enabledMods) {
        const auto* entries = static_cast<const Data::TypedVariantVector*>(*enabledMods);
        if (entries) {
            const uint count = entries->GetSize();
            mods.reserve(count);
            for (uint index = 0; index < count; ++index) {
                const auto* entry = entries->GetVariant(index);
                if (!entry) continue;
                const auto* fields = static_cast<const Data::TypedVariantMap*>(*entry);
                if (!fields) continue;

                const auto* idValue = fields->FindVariant(Key_ModID);
                if (!idValue) continue;
                const char* id = *idValue;
                if (!id) continue;

                const auto* titleValue = fields->FindVariant(Key_ModTitle_Loc);
                const char* title = "";
                if (titleValue && static_cast<const char*>(*titleValue)) title = *titleValue;
                mods.emplace_back(id, title);
            }
        }
    }
    return mods;
}

// Linux XP2 RVA 0x28e8990
const Instance::MapType& Instance::GetGameValues() const {
    return *m_pkGameVariants;
}

// Linux XP2 RVA 0x29fbd20
GameCore::Configuration::Player::Instance& Instance::EditPlayerConfiguration(uint playerIndex) {
    return m_aPlayerConfigurations[playerIndex];
}

// Linux XP2 RVA 0x29fbd50
Instance::MapType& Instance::EditGameValues() {
    return *m_pkGameVariants;
}

// Linux XP2 RVA 0x263d8a0
Instance::MapType& Instance::EditRootValues() {
    return *m_pkRootVariants;
}

// Linux XP2 RVA 0x2c7e600
const Instance::MapType& Instance::GetRootValues() const {
    return *m_pkRootVariants;
}

// Linux XP2 RVA 0x28e4750
const char* Instance::GetRuleSet() const {
    return m_pkGameVariants->GetVariant(Key_RuleSet);
}

// Linux XP2 RVA 0x28e4770
void Instance::SetRuleSet(const char* pszRuleset) {
    if (pszRuleset) m_pkGameVariants->SetVariant(Key_RuleSet, pszRuleset);
    else m_pkGameVariants->RemoveVariant(Key_RuleSet);
}

// Linux XP2 RVA 0x28e47f0
bool Instance::HasStartYear() const {
    return m_pkGameVariants->FindVariant(Key_StartYear) != nullptr;
}

// Linux XP2 RVA 0x28e4830
int Instance::GetMaxTurns() const {
    return m_pkGameVariants->GetVariant(Key_MaxTurns);
}

// Linux XP2 RVA 0x28e4850
TurnTimerTypes Instance::GetTurnTimerType() const {
    return TurnTimerTypes(int(m_pkGameVariants->GetVariant(Key_TurnTimerType)));
}

// Linux XP2 RVA 0x28e4cd0
bool Instance::IsQuickMovement() const {
    return m_pkGameVariants->GetVariant(Key_QuickMovement);
}

// Linux XP2 RVA 0x28e4cf0
bool Instance::IsAnyMultiplayer() const {
    const auto mode = GameModeTypes(uint(m_pkGameVariants->GetVariant(Key_GameMode)));
    return mode != GameModeTypes::SINGLEPLAYER;
}

// Linux XP2 RVA 0x28e48b0
bool Instance::IsNetworkMultiplayer() const {
    const auto mode = GameModeTypes(uint(m_pkGameVariants->GetVariant(Key_GameMode)));
    return mode == GameModeTypes::CROSSPLAY || mode == GameModeTypes::LAN ||
           mode == GameModeTypes::NETWORKMULTIPLAYER || mode == GameModeTypes::INTERNET;
}

// Linux XP2 RVA 0x28e4d70
bool Instance::IsHotseat() const {
    const auto mode = GameModeTypes(uint(m_pkGameVariants->GetVariant(Key_GameMode)));
    return mode == GameModeTypes::HOTSEAT;
}

// Linux XP2 RVA 0x28e4d20
bool Instance::IsLAN() const {
    const auto mode = GameModeTypes(uint(m_pkGameVariants->GetVariant(Key_GameMode)));
    return mode == GameModeTypes::LAN;
}

// Linux XP2 RVA 0x28e4da0
bool Instance::IsPlayByCloud() const {
    const auto mode = GameModeTypes(uint(m_pkGameVariants->GetVariant(Key_GameMode)));
    return mode == GameModeTypes::PLAYBYCLOUD;
}

// Linux XP2 RVA 0x28e4e60
GameModeTypes Instance::GetGameMode() const {
    return GameModeTypes(int(m_pkGameVariants->GetVariant(Key_GameMode)));
}

// Linux XP2 RVA 0x28e4e80
bool Instance::IsWorldBuilderEditor() const {
    return m_pkGameVariants->GetVariant(Key_WorldBuilder);
}

// Linux XP2 RVA 0x28e5350
Instance& Instance::operator=(const Data::TypedVariantMap& rhs) {
    AllocateMap();
    *m_pkRootVariants = rhs;
    Initialize();
    return *this;
}

// Linux XP2 RVA 0x28e55a0
void Instance::UpdateMissingTeams() {
    int next = 0;
    for (auto& player : m_aPlayerConfigurations) {
        if (!player.IsParticipant()) continue;
        while (player.GetTeam() == TeamTypes::NO_TEAM) {
            if (!IsTeamInUse(TeamTypes(next))) player.SetTeam(TeamTypes(next));
            ++next;
        }
    }
}

// Linux XP2 RVA 0x28e5420
void Instance::UpdatePlayerLists() {
    m_aParticipantIDs.clear();
    m_aParticipants.clear();
    for (const auto& player : m_aPlayerConfigurations) {
        if (!player.IsParticipant()) continue;
        using PlayerIDVector = eastl::vector<
            GameCore::PlayerTypes,
            eastl::fixed_vector_allocator<sizeof(GameCore::PlayerTypes), 64,
                                           alignof(GameCore::PlayerTypes), 0, true, eastl::allocator>>;
        using PlayerVector = eastl::vector<
            const GameCore::Configuration::Player::Instance *,
            eastl::fixed_vector_allocator<sizeof(const GameCore::Configuration::Player::Instance *), 64,
                                           alignof(const GameCore::Configuration::Player::Instance *),
                                           0, true, eastl::allocator>>;
        static_cast<PlayerIDVector &>(m_aParticipantIDs).push_back(player.GetID());
        static_cast<PlayerVector &>(m_aParticipants).push_back(&player);
    }
}

// Linux XP2 RVA 0x28e4540
void Instance::Initialize() {
    AllocateMap();
    m_aPlayerConfigurations.resize(uint(PlayerTypes::MAX_PLAYERS));
    int index = 0;
    for (auto& player : m_aPlayerConfigurations)
        player.Initialize(this, PlayerTypes(index++), *m_pkRootVariants);
    m_kEmptyPlayerConfiguration.Initialize(this, PlayerTypes::NO_PLAYER, m_kEmptyConfigurationMap);
    m_kMapConfiguration.Initialize(*m_pkRootVariants);
    UpdatePlayerLists();
    InitializeGameVariants();
}

// Linux XP2 RVA 0x28e54d0
void Instance::InitializeGameVariants() {
    if (auto* game = m_pkRootVariants->FindVariant(Key_Game)) {
        m_pkGameVariants = *game;
        return;
    }
    m_pkGameVariants = new (Platform::GetMemBlockType(),
                            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Configuration_Game.cpp",
                            483, 51, 0) MapType;
    m_pkRootVariants->SetVariant(Key_Game, m_pkGameVariants);
}

// Linux XP2 RVA 0x28e5390
void Instance::AllocateMap() {
    if (m_pkRootVariants) return;
    m_pkRootVariants = new (Platform::GetMemBlockType(),
                            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Configuration_Game.cpp",
                            448, 51, 0) MapType;
    m_bOwnsValues = true;
}

} // namespace GameCore::Configuration::Game
