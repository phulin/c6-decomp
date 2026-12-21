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
#include "GameCore/Configuration/Predicates.hpp"
#include "Platform/Memory.hpp"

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
extern Data::VariantKey Key_MaxTurns;
extern Data::VariantKey Key_QuickMovement;
extern Data::VariantKey Key_RuleSet;
extern Data::VariantKey Key_StartYear;
extern Data::VariantKey Key_TurnTimerType;
extern Data::VariantKey Key_WorldBuilder;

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
