#include "Reconstruction/inc/GameCore/Configuration/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/Analysis/Analysis_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_GameSignals.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Map_Generator.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Rules_Manager.h"
#include "Civ6/Src/GameCore/Shared/Scripting_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Player_Serializer.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantKey.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantType.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantVector.hpp"
#include "Reconstruction/src/GameCore/Configuration/Predicates.hpp"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Platform/Logging.hpp"
#include "Reconstruction/src/Platform/String.hpp"
#include "au/GameCore/Configuration/Game/Instance.cpp.h"
#include "Reconstruction/inc/GameCore/Configuration/Player/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "au/GameCore/Configuration/Game/Functions.cpp.h"

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x28e4460
Instance::Instance() : m_pkRootVariants(nullptr), m_bOwnsValues(false) { Initialize(); }

// Linux XP2 RVA 0x28e4d50
bool Instance::IsSynchronousMultiplayer() const {
    return IsHotseat() || IsPlayByCloud();
}

// Linux XP2 RVA 0x28e46d0
Instance::~Instance() {
    if (m_bOwnsValues) delete m_pkRootVariants;
}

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
    char szTmp[0x117];
    uint64 globalTimestampEnable = 1;
    uint64 globalDisplayAssertEnable = 1;
    Platform::GetLoggingOptions(globalTimestampEnable, globalDisplayAssertEnable);
    if (globalTimestampEnable) {
        Platform::DateTime time;
        Platform::LocalTimeFromEpoch(&time, Platform::GetSecondsSinceEpoch());

        uint uiLen = Platform::vscprintf_dargs(
            "Random Sync Seed: %u\r\n",
            static_cast<uint>(m_pkGameVariants->GetVariant(Key_SyncRandomSeed)));
        const uint uiTimestampLength = Platform::snprintf(
            szTmp, 0x17, "[%04d-%02d-%02d %02d:%02d:%02d]\t", time.Year,
            time.Month, time.Day, time.Hour, time.Minute, time.Second);
        const uint uiFullLength = uiLen + uiTimestampLength;
        const uint uiMaxBufferSize = 0x118;
        if (uiFullLength >= uiMaxBufferSize) {
            const uint uiTotalLength = uiFullLength + 1;
            char* szHeapTmp = static_cast<char*>(Platform::Malloc(
                uiTotalLength,
                C6_SRC_XP2_COMMON("Configuration_Game.cpp"),
                0xa9, 3, 0));
            char* szHeapTmp2 = static_cast<char*>(Platform::Malloc(
                uiTotalLength,
                C6_SRC_XP2_COMMON("Configuration_Game.cpp"),
                0xa9, 3, 0));
            Platform::memset(szHeapTmp, 0, uiTotalLength);
            Platform::memset(szHeapTmp2, 0, uiTotalLength);
            Platform::snprintf(
                szHeapTmp, uiFullLength, "Random Sync Seed: %u\r\n",
                static_cast<uint>(m_pkGameVariants->GetVariant(Key_SyncRandomSeed)));
            Platform::strncat(szHeapTmp2, szTmp, uiFullLength);
            Platform::strncat(szHeapTmp2, szHeapTmp, uiFullLength);
            Platform::LogEvent(L"net_message_debug.log", szHeapTmp2, uiFullLength);
            Platform::Free(szHeapTmp);
            Platform::Free(szHeapTmp2);
        } else {
            char szTmp2[0x100];
            Platform::snprintf(
                szTmp2, sizeof(szTmp2), "Random Sync Seed: %u\r\n",
                static_cast<uint>(m_pkGameVariants->GetVariant(Key_SyncRandomSeed)));
            Platform::strncat(szTmp, szTmp2, 0x117 - uiTimestampLength);
            Platform::LogEvent(L"net_message_debug.log", szTmp, uiFullLength);
        }
    } else {
        const int uiLen = Platform::snprintf(
            szTmp, sizeof(szTmp), "Random Sync Seed: %u\r\n",
            static_cast<uint>(m_pkGameVariants->GetVariant(Key_SyncRandomSeed)));
        Platform::LogEvent(L"net_message_debug.log", szTmp,
                           static_cast<unsigned int>(uiLen));
    }
    return m_pkGameVariants->GetVariant(Key_SyncRandomSeed);
}

// Linux XP2 RVA 0x28e4cb0
GameCore::HandicapTypes Instance::GetHandicapType() const {
    return GameCore::HandicapTypes(int(m_pkGameVariants->GetVariant(Key_GameHandicap)));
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
    for (const auto& player : m_aPlayerConfigurations) if (player.IsHidden()) ++count;
    return count;
}

// Linux XP2 RVA 0x28e52f0
Localization::String Instance::GetTeamName(GameCore::TeamTypes team) const {
    Localization::String name = team == GameCore::TeamTypes::NO_TEAM
        ? Localization::Lookup("LOC_TEAM_UNKNOWN_NAME")
        : Localization::Lookup("LOC_TEAM_GENERIC_NAME");
    if (team != GameCore::TeamTypes::NO_TEAM) name.PushArgument(int(team));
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

                const char* title = "";
                const auto* titleValue = fields->FindVariant(Key_ModTitle_Loc);
                if (titleValue && static_cast<const char*>(*titleValue)) title = *titleValue;
                mods.emplace_back(id, title);
            }
        }
    }
    return mods;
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
    if (mode != GameModeTypes::SINGLEPLAYER) return true;
    return false;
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
    if (mode == GameModeTypes::PLAYBYCLOUD) return true;
    return false;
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
                            C6_SRC_XP2_COMMON("Configuration_Game.cpp"),
                            483, 51, 0) MapType;
    m_pkRootVariants->SetVariant(Key_Game, m_pkGameVariants);
}

// Linux XP2 RVA 0x28e5390
void Instance::AllocateMap() {
    if (m_pkRootVariants) return;
    m_pkRootVariants = new (Platform::GetMemBlockType(),
                            C6_SRC_XP2_COMMON("Configuration_Game.cpp"),
                            448, 51, 0) MapType;
    m_bOwnsValues = true;
}

// Linux XP2 RVA 0x28e45f0
Instance::Instance(GameCore::Configuration::Game::Instance::MapType * pkVariants, bool bOwnsValues) {
    m_pkRootVariants = pkVariants;
    m_bOwnsValues = bOwnsValues;
    Initialize();
}

} // namespace GameCore::Configuration::Game

namespace Data {
::Serialization::IStream& operator>>(::Serialization::IStream&, TypedVariantMap&);
}

namespace GameCore::Configuration::Game {

// Linux XP2 RVA 0x28e5630
const Instance& GetInstance() {
    return *Context::Globals::GetConfiguration();
}

// Linux XP2 RVA 0x28e5640
Instance& EditInstance() {
    return *Context::Globals::EditConfiguration();
}

// Linux XP2 RVA 0x28e5a10
::Serialization::IStream& operator>>(
    ::Serialization::IStream& loadFrom, Instance& writeTo) {
    int iVersion;
    loadFrom >> iVersion;
    writeTo.AllocateMap();
    Data::operator>>(loadFrom, *writeTo.m_pkRootVariants);
    writeTo.Initialize();

    uint uiCount;
    loadFrom >> uiCount;
    if (uiCount > 0) {
        for (auto& kPlayerConfig : writeTo.m_aPlayerConfigurations) {
            loadFrom >> kPlayerConfig;
            if (--uiCount == 0) break;
        }
    }

    writeTo.UpdatePlayerLists();
    writeTo.UpdateMissingTeams();
    return loadFrom;
}

} // namespace GameCore::Configuration::Game
