#include "GameCore/Game/VictoryManager.hpp"

#include "ASL/StdLib/Sort.inl"
#include "Data/TypedVariant.hpp"
#include "Data/VariantManager.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Defeat.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definition/Victory.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Reporting/Value.hpp"
#include "GameCore/Unit/IInstance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/IRequirementSet.hpp"
#include "GameEffects/Logging/Functions.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/String.hpp"

#include <algorithm>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

// Linux XP2 RVA 0x2003830
const GameCore::Game::VictoryManager::VictoryRequirementVector &
GameCore::Game::VictoryManager::GetVictoryRequirements() const {
    return m_VictoryRequirements;
}

namespace GameCore::Game {

// Linux XP2 RVA 0x2a31aa0
VictoryManager::VictoryManager()
    : m_Initialized(false),
      m_WinningTeam(static_cast<GameCore::TeamTypes>(-1)),
      m_WinningVictoryType(static_cast<GameCore::VictoryTypes>(-1)) {}

// Linux XP2 RVA 0x2a31af0
VictoryManager::~VictoryManager() = default;

// Linux XP2 RVA 0x2a31b30
bool VictoryManager::Initialize() {
    if (m_Initialized) {
        return true;
    }

    GameCore::Game::Instance * pGame = GameCore::Context::Globals::GetGame();
    if (pGame) {
        // Linux XP2 RVA 0x2a34340
        auto listener = [this](const GameCore::Player::Instance * player) {
            InitializePlayer(player);
        };
        m_OnPlayerRevivedEventHandle = pGame->GetSignals().OnPlayerRevived.Subscribe(listener);
    }

    m_WinningTeam = static_cast<GameCore::TeamTypes>(-1);
    m_WinningVictoryType = static_cast<GameCore::VictoryTypes>(-1);
    const GameCore::Configuration::Game::Instance * pConfig =
        GameCore::Context::Globals::GetConfiguration();
    const Data::TypedVariantMap & values = pConfig->GetGameValues();

    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> &
        defeatDefinitions = GameCore::Definitions::GetDefeatDefinitions();
    m_EnabledDefeats.clear();
    m_EnabledDefeats.resize(defeatDefinitions.GetCount(), false);
    for (GameCore::Definition::Defeat * const & defeat : defeatDefinitions) {
        const unsigned int key = Data::VariantManager::DefaultKeyCreator(defeat->GetTypeName());
        const Data::TypedVariant * variant = values.FindVariant(key);
        const bool enable = variant ? static_cast<bool>(variant->GetValue())
                                    : defeat->IsEnabledByDefault();
        m_EnabledDefeats[defeat->GetCollectionIndex()] = enable;
    }

    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> &
        victoryDefinitions = GameCore::Definitions::GetVictoryDefinitions();
    m_EnabledVictories.clear();
    m_EnabledVictories.resize(victoryDefinitions.GetCount(), false);
    for (GameCore::Definition::Victory * const & victory : victoryDefinitions) {
        const unsigned int key = Data::VariantManager::DefaultKeyCreator(victory->GetTypeName());
        const Data::TypedVariant * variant = values.FindVariant(key);
        const bool enable = variant ? static_cast<bool>(variant->GetValue())
                                    : victory->IsEnabledByDefault();
        m_EnabledVictories[victory->GetCollectionIndex()] = enable;
    }

    m_Initialized = true;
    return true;
}

// Linux XP2 RVA 0x2a31db0
bool VictoryManager::IsInitialized() const { return m_Initialized; }

// Linux XP2 RVA 0x2a31dc0
void VictoryManager::Uninitialize() {
    if (!m_Initialized) {
        return;
    }

    m_Initialized = false;
    if (GameCore::Context::Globals::GetGame()) {
        m_OnPlayerRevivedEventHandle.Unsubscribe();
    }

    m_EnabledDefeats.clear();
    m_EnabledVictories.clear();
    m_VictoryProgress.clear();

    for (DefeatRequirement & defeat : m_DefeatRequirements) {
        defeat.RequirementSet->GetOnStateChanged().Unsubscribe(
            defeat.RequirementSetEventHandle);
    }
    m_DefeatRequirements.clear();

    for (VictoryRequirement & victory : m_VictoryRequirements) {
        victory.RequirementSet->GetOnStateChanged().Unsubscribe(
            victory.RequirementSetEventHandle);
    }
    m_VictoryRequirements.clear();
}

// Linux XP2 RVA 0x2a31f00
bool VictoryManager::InitializeGlobalDefeats() {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> &
        defeatDefinitions = GameCore::Definitions::GetDefeatDefinitions();
    GameCore::Game::Instance * game = GameCore::Context::Globals::GetGame();
    GameEffects::Instance * gameEffects = game->GetGameEffects();
    GameEffects::RequirementSystem & requirementSystem = gameEffects->GetRequirementSystem();
    GameEffects::ModifierObjectReference gameObject =
        GameEffects::MakeGameObject(GameEffects::GameSubType::Base, 0);

    char szLogMsg[256] = {};
    GameEffects::Logging::LogMessage(std::string(szLogMsg));
    Platform::sprintf(szLogMsg, "Creating global defeat conditions.");
    GameEffects::Logging::LogMessage(std::string(szLogMsg));

    for (GameCore::Definition::Defeat * const & defeat : defeatDefinitions) {
        if (defeat->IsGlobal() && m_EnabledDefeats[defeat->GetCollectionIndex()]) {
            GameEffects::Logging::LogMessage(std::string(defeat->GetTypeName()));

            const GameCore::DefeatTypes defeatType =
                static_cast<GameCore::DefeatTypes>(defeat->GetCollectionIndex());
            GameEffects::RequirementSetReference requirement =
                requirementSystem.GetRequirementSet(
                    gameObject, gameObject, std::string(defeat->GetRequirementSetId()));
            if (requirement) {
                GameCore::Message::Signal<void (const GameEffects::IRequirementSet *,
                    GameEffects::RequirementState, GameEffects::RequirementState),
                    GameCore::Message::SignalBase::CollectorDefault<void> > & signal =
                    requirement->GetOnStateChanged();
                // Linux XP2 RVA 0x2a34420
                auto listener = [this, defeatType](
                    const GameEffects::IRequirementSet * changed, GameEffects::RequirementState,
                    GameEffects::RequirementState) {
                    if (changed && changed->IsMet()) {
                        HandleGlobalDefeat(defeatType);
                    }
                };
                GameCore::Message::Handle handle = signal.Subscribe(listener);

                DefeatRequirement entry;
                entry.PlayerId = static_cast<GameCore::PlayerTypes>(-1);
                entry.DefeatType = defeatType;
                entry.RequirementSet = requirement;
                entry.RequirementSetEventHandle = std::move(handle);
                m_DefeatRequirements.emplace_back(std::move(entry));
            }
        }
    }

    CullRequirements();
    return true;
}

// Linux XP2 RVA 0x2a32320
void VictoryManager::CullRequirements() {
    for (DefeatRequirement & defeat : m_DefeatRequirements) {
        if (defeat.RequirementSet->GetState() == GameEffects::RequirementState::NeverMet) {
            defeat.RequirementSet->GetOnStateChanged().Unsubscribe(
                defeat.RequirementSetEventHandle);
        }
    }
    m_DefeatRequirements.erase(
        std::remove_if(m_DefeatRequirements.begin(), m_DefeatRequirements.end(),
            // Linux XP2 RVA 0x2a346d0
            [](const DefeatRequirement & defeat) {
                return defeat.RequirementSet->GetState() == GameEffects::RequirementState::NeverMet;
            }),
        m_DefeatRequirements.end());

    for (VictoryRequirement & victory : m_VictoryRequirements) {
        if (victory.RequirementSet->GetState() == GameEffects::RequirementState::NeverMet) {
            victory.RequirementSet->GetOnStateChanged().Unsubscribe(
                victory.RequirementSetEventHandle);
        }
    }
    m_VictoryRequirements.erase(
        std::remove_if(m_VictoryRequirements.begin(), m_VictoryRequirements.end(),
            // Linux XP2 RVA 0x2a346f0
            [](const VictoryRequirement & victory) {
                return victory.RequirementSet->GetState() == GameEffects::RequirementState::NeverMet;
            }),
        m_VictoryRequirements.end());
}

// Linux XP2 RVA 0x2a32420
bool VictoryManager::InitializePlayer(const GameCore::Player::Instance * player) {
    if (GameCore::WorldBuilder::Manager::GetInstance().IsActive()
        || player->IsBarbarian() || player->IsFreeCities()) {
        return true;
    }
    if (!player->IsValid()) {
        return false;
    }

    const GameCore::PlayerTypes playerId = player->GetID();
    const GameCore::TeamTypes teamId = player->GetTeam();
    GameCore::Game::Instance * game = GameCore::Context::Globals::GetGame();
    GameEffects::Instance * gameEffects = game->GetGameEffects();
    GameEffects::RequirementSystem & requirementSystem = gameEffects->GetRequirementSystem();
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> &
        defeatDefinitions = GameCore::Definitions::GetDefeatDefinitions();
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> &
        victoryDefinitions = GameCore::Definitions::GetVictoryDefinitions();
    GameEffects::ModifierObjectReference playerObject = GameEffects::MakeObject(player);

    char szLogMsg[256] = {};
    GameEffects::Logging::LogMessage(std::string(szLogMsg));

    if (player->IsMajor() && m_WinningTeam == static_cast<GameCore::TeamTypes>(-1)) {
        bool alreadyHasTeamReqs = std::find_if(
            m_VictoryRequirements.begin(), m_VictoryRequirements.end(),
            // Linux XP2 RVA 0x2a34460
            [&teamId](const VictoryRequirement & victory) {
                return victory.TeamId == teamId;
            }) != m_VictoryRequirements.end();
        if (!alreadyHasTeamReqs) {
            Platform::sprintf(szLogMsg, "Creating Team VictoryRequirements - Team %i",
                              static_cast<int>(teamId));
            GameEffects::Logging::LogMessage(std::string(szLogMsg));

            GameEffects::ModifierObjectReference teamObject = GameEffects::MakeObject(teamId);
            for (GameCore::Definition::Victory * const & victory : victoryDefinitions) {
                if (m_EnabledVictories[victory->GetCollectionIndex()]) {
                    GameEffects::Logging::LogMessage(std::string(victory->GetTypeName()));

                    const GameCore::VictoryTypes victoryType =
                        static_cast<GameCore::VictoryTypes>(victory->GetCollectionIndex());
                    GameEffects::RequirementSetReference requirement =
                        requirementSystem.GetRequirementSet(
                            teamObject, teamObject, std::string(victory->GetRequirementSetId()));
                    if (requirement) {
                        GameCore::Message::Signal<void (const GameEffects::IRequirementSet *,
                            GameEffects::RequirementState, GameEffects::RequirementState),
                            GameCore::Message::SignalBase::CollectorDefault<void> > & signal =
                            requirement->GetOnStateChanged();
                        // Linux XP2 RVA 0x2a34540
                        auto listener = [this, teamId, victoryType](
                            const GameEffects::IRequirementSet * changed,
                            GameEffects::RequirementState, GameEffects::RequirementState) {
                            if (changed && changed->IsMet()) {
                                HandleTeamVictory(teamId, victoryType);
                            }
                        };
                        GameCore::Message::Handle handle = signal.Subscribe(listener);

                        VictoryRequirement entry;
                        entry.TeamId = teamId;
                        entry.VictoryType = victoryType;
                        entry.RequiresMultipleTeams = victory->IsRequiresMultipleTeams();
                        entry.RequirementSet = requirement;
                        entry.RequirementSetEventHandle = std::move(handle);
                        m_VictoryRequirements.emplace_back(std::move(entry));
                    }
                }
            }
        }
    }

    Platform::sprintf(szLogMsg, "Creating Player Defeat Requirements - Player %i",
                      static_cast<int>(playerId));
    GameEffects::Logging::LogMessage(std::string(szLogMsg));
    for (GameCore::Definition::Defeat * const & defeat : defeatDefinitions) {
        if (!defeat->IsGlobal() && m_EnabledDefeats[defeat->GetCollectionIndex()]) {
            GameEffects::Logging::LogMessage(std::string(defeat->GetTypeName()));

            const GameCore::DefeatTypes defeatType =
                static_cast<GameCore::DefeatTypes>(defeat->GetCollectionIndex());
            GameEffects::RequirementSetReference requirement =
                requirementSystem.GetRequirementSet(
                    playerObject, playerObject, std::string(defeat->GetRequirementSetId()));
            if (requirement) {
                GameCore::Message::Signal<void (const GameEffects::IRequirementSet *,
                    GameEffects::RequirementState, GameEffects::RequirementState),
                    GameCore::Message::SignalBase::CollectorDefault<void> > & signal =
                    requirement->GetOnStateChanged();
                // Linux XP2 RVA 0x2a34650
                auto listener = [this, playerId, defeatType](
                    const GameEffects::IRequirementSet * changed, GameEffects::RequirementState,
                    GameEffects::RequirementState) {
                    if (changed && changed->IsMet()) {
                        HandlePlayerDefeat(playerId, defeatType);
                    }
                };
                GameCore::Message::Handle handle = signal.Subscribe(listener);

                DefeatRequirement entry;
                entry.PlayerId = playerId;
                entry.DefeatType = defeatType;
                entry.RequirementSet = requirement;
                entry.RequirementSetEventHandle = std::move(handle);
                m_DefeatRequirements.emplace_back(std::move(entry));
            }
        }
    }

    GameEffects::Logging::LogMessage(
        std::string("Finished creating victory/defeat requirements for player."));
    CullRequirements();
    return true;
}

// Linux XP2 RVA 0x2a32d40
bool VictoryManager::IsDefeatEnabled(GameCore::DefeatTypes defeat) const {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> &
        definitions = GameCore::Definitions::GetDefeatDefinitions();
    const GameCore::Definition::Defeat * const definition =
        definitions.Find(static_cast<unsigned int>(defeat));
    return definition && m_EnabledDefeats[definition->GetCollectionIndex()];
}

// Linux XP2 RVA 0x2a32d90
bool VictoryManager::IsVictoryEnabled(GameCore::VictoryTypes victory) const {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> &
        definitions = GameCore::Definitions::GetVictoryDefinitions();
    const GameCore::Definition::Victory * const definition =
        definitions.Find(static_cast<unsigned int>(victory));
    return definition && m_EnabledVictories[definition->GetCollectionIndex()];
}

// Linux XP2 RVA 0x2a32de0
void VictoryManager::RetirePlayer(GameCore::PlayerTypes player) {
    HandlePlayerDefeat(player, static_cast<GameCore::DefeatTypes>(0));
}

// Linux XP2 RVA 0x2a32df0
void VictoryManager::HandlePlayerDefeat(GameCore::PlayerTypes defeatedPlayer,
                                        GameCore::DefeatTypes defeatType) {
    GameCore::Player::Manager & kPlayerManager = GameCore::Player::Manager::GetInstance();
    const GameCore::Player::Instance * pDefeatedPlayer =
        kPlayerManager.GetValidPlayer(defeatedPlayer);
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> &
        defeats = GameCore::Definitions::GetDefeatDefinitions();
    const GameCore::Definition::Defeat * defeat =
        defeats.At(static_cast<unsigned int>(defeatType));
    if (!pDefeatedPlayer || !defeat) {
        return;
    }

    bool bShowDefeatDiplo = false;
    if (kPlayerManager.WasEverAlive(defeatedPlayer)) {
        GameCore::PlotCoord kDefeatLocation;
        const GameCore::City::Instance * pkCapital =
            pDefeatedPlayer->GetCities().GetCapitalCity();
        if (pkCapital) {
            kDefeatLocation = pkCapital->GetLocation();
        }
        if (!kDefeatLocation.IsValid() && pDefeatedPlayer->GetUnits().GetCount()) {
            for (const GameCore::City::Instance & kCity : pDefeatedPlayer->GetCities()) {
                kDefeatLocation = kCity.GetLocation();
                if (kDefeatLocation.IsValid()) {
                    break;
                }
            }
        }
        if (!kDefeatLocation.IsValid() && pDefeatedPlayer->GetUnits().GetCount()) {
            for (const GameCore::Unit::Instance & kUnit : pDefeatedPlayer->GetUnits()) {
                kDefeatLocation = kUnit.GetLocation();
                if (kDefeatLocation.IsValid()) {
                    break;
                }
            }
        }

        const GameCore::Player::List & alivePlayers = kPlayerManager.GetAlive();
        for (GameCore::Player::Instance * pkOtherPlayer : alivePlayers) {
            if (pkOtherPlayer->GetID() == defeatedPlayer || !pkOtherPlayer->IsHuman()) {
                continue;
            }

            Localization::String szMessage;
            Localization::String szSummary;
            if (pkOtherPlayer->GetDiplomacy().HasMet(defeatedPlayer)) {
                szMessage = static_cast<const Localization::String &>(Localization::Lookup("LOC_NOTIFICATION_PLAYER_DEFEATED_MESSAGE"));
                szMessage << pDefeatedPlayer->GetName();
                szSummary = static_cast<const Localization::String &>(Localization::Lookup("LOC_NOTIFICATION_PLAYER_DEFEATED_SUMMARY"));
                szSummary << pDefeatedPlayer->GetName();

                const bool atWar = pkOtherPlayer->GetDiplomacy().IsAtWarWith(defeatedPlayer);
                const GameCore::PlayerTypes notificationPlayer = pkOtherPlayer->GetID();
                const bool isRemote = notificationPlayer != kPlayerManager.GetLocalPlayer();
                if (atWar && !isRemote) {
                    bShowDefeatDiplo = true;
                }
                const GameCore::Reporting::Notification::Type type(0x85ace716);
                const GameCore::Reporting::Value locationValue(0x8c468e3c, kDefeatLocation);
                const GameCore::Reporting::Value playerValue(0xf06a2af2,
                    static_cast<int>(defeatedPlayer));
                const GameCore::Reporting::Value metValue(0xa4e45887, true);
                const GameCore::Reporting::Value warValue(0x2c48e22f, atWar && isRemote);
                GameCore::Reporting::Notification::Send(notificationPlayer, type,
                    szMessage, szSummary, locationValue, playerValue, metValue, warValue);
            } else {
                szMessage = static_cast<const Localization::String &>(Localization::Lookup(
                    "LOC_NOTIFICATION_UNMET_PLAYER_DEFEATED_MESSAGE"));
                if (pDefeatedPlayer->IsMinor()) {
                    szSummary = static_cast<const Localization::String &>(Localization::Lookup(
                        "LOC_NOTIFICATION_UNMET_CITY_STATE_DEFEATED_SUMMARY"));
                } else {
                    szSummary = static_cast<const Localization::String &>(Localization::Lookup(
                        "LOC_NOTIFICATION_UNMET_PLAYER_DEFEATED_SUMMARY"));
                }
                const GameCore::Reporting::Notification::Type type(0x85ace716);
                const GameCore::PlotCoord location;
                GameCore::Reporting::Notification::Send(pkOtherPlayer->GetID(),
                    type, location, szMessage, szSummary);
            }
        }
    }

    for (DefeatRequirement & entry : m_DefeatRequirements) {
        if (entry.PlayerId == defeatedPlayer) {
            entry.RequirementSetEventHandle.Unsubscribe();
        }
    }

    const GameCore::TeamTypes teamId = pDefeatedPlayer->GetTeam();
    bool destroyVictoryRequirements = true;
    for (GameCore::Player::Instance * pkOtherPlayer : kPlayerManager.GetAlive()) {
        if (pkOtherPlayer->GetTeam() == teamId && pkOtherPlayer->GetID() != defeatedPlayer) {
            destroyVictoryRequirements = false;
            break;
        }
    }
    if (destroyVictoryRequirements) {
        for (VictoryRequirement & victory : m_VictoryRequirements) {
            if (victory.TeamId == teamId) {
                victory.RequirementSet->GetOnStateChanged().Unsubscribe(
                    victory.RequirementSetEventHandle);
            }
        }
        m_VictoryRequirements.erase(
            std::remove_if(m_VictoryRequirements.begin(), m_VictoryRequirements.end(),
                // Linux XP2 RVA 0x2a34710
                [teamId](const VictoryRequirement & victory) {
                    return victory.TeamId == teamId;
                }),
            m_VictoryRequirements.end());
    }

    m_DefeatRequirements.erase(
        std::remove_if(m_DefeatRequirements.begin(), m_DefeatRequirements.end(),
            // Linux XP2 RVA 0x2a34720
            [defeatedPlayer](const DefeatRequirement & entry) {
                return entry.PlayerId == defeatedPlayer;
            }),
        m_DefeatRequirements.end());

    {
        const GameCore::Player::List & aliveMajors = kPlayerManager.GetAliveMajors();
        std::vector<GameCore::TeamTypes> teams;
        teams.reserve(aliveMajors.size());
        for (GameCore::Player::Instance * pkOtherPlayer : aliveMajors) {
            if (!pkOtherPlayer->IsAlive() || pkOtherPlayer->GetID() == defeatedPlayer) {
                continue;
            }
            teams.emplace_back(pkOtherPlayer->GetTeam());
        }
        ASL::StdLib::Sort::sort(teams.begin(), teams.end());
        teams.erase(std::unique(teams.begin(), teams.end()), teams.end());
        if (teams.size() <= 1) {
            for (VictoryRequirement & victory : m_VictoryRequirements) {
                if (victory.RequiresMultipleTeams) {
                    victory.RequirementSet->GetOnStateChanged().Unsubscribe(
                        victory.RequirementSetEventHandle);
                }
            }
            m_VictoryRequirements.erase(
                std::remove_if(m_VictoryRequirements.begin(), m_VictoryRequirements.end(),
                    // Linux XP2 RVA 0x2a34730
                    [](const VictoryRequirement & victory) {
                        return victory.RequiresMultipleTeams;
                    }),
                m_VictoryRequirements.end());
        }
    }

    GameCore::Context::Globals::GetGame()->GetSignals().PlayerDefeated.Dispatch(
        defeatedPlayer, defeatType);
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x81a4085d),
        static_cast<int>(defeatedPlayer), static_cast<int>(defeatType));
    if (bShowDefeatDiplo) {
        const GameCore::PlayerTypes localPlayer = GameCore::Context::Globals::GetLocalPlayer();
        GameCore::Diplomacy::Manager::RequestSession(
            defeatedPlayer, localPlayer,
            static_cast<GameCore::Diplomacy::Statement::Types::Type>(0x07ad627c), nullptr);
    }
}

// Linux XP2 RVA 0x2a337a0
bool VictoryManager::SetWinningTeam(GameCore::TeamTypes team,
                                    GameCore::VictoryTypes victoryType) {
    if (team == static_cast<GameCore::TeamTypes>(-1)
        || victoryType == static_cast<GameCore::VictoryTypes>(-1)
        || m_WinningTeam != static_cast<GameCore::TeamTypes>(-1)) {
        return false;
    }
    HandleTeamVictory(team, victoryType);
    return true;
}

// Linux XP2 RVA 0x2a33790
GameCore::TeamTypes VictoryManager::GetWinningTeam() const { return m_WinningTeam; }

// Linux XP2 RVA 0x2a337c0
void VictoryManager::HandleTeamVictory(GameCore::TeamTypes team,
                                       GameCore::VictoryTypes victoryType) {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> &
        victories = GameCore::Definitions::GetVictoryDefinitions();
    const GameCore::Definition::Victory * definition =
        victories.At(static_cast<unsigned int>(victoryType));
    if (!definition) {
        return;
    }

    const GameCore::VictoryTypes victory_index =
        static_cast<GameCore::VictoryTypes>(definition->GetCollectionIndex());
    if (definition->IsRequiresMultipleTeams()) {
        GameCore::Player::Manager & kPlayerManager = GameCore::Player::Manager::GetInstance();
        const GameCore::Player::List & aliveMajors = kPlayerManager.GetAliveMajors();
        std::vector<GameCore::TeamTypes> teams;
        teams.reserve(aliveMajors.size());
        for (GameCore::Player::Instance * pkOtherPlayer : aliveMajors) {
            teams.emplace_back(pkOtherPlayer->GetTeam());
        }
        ASL::StdLib::Sort::sort(teams.begin(), teams.end());
        teams.erase(std::unique(teams.begin(), teams.end()), teams.end());
        if (teams.size() <= 1) {
            return;
        }
    }

    for (VictoryRequirement & victory : m_VictoryRequirements) {
        int current = 0;
        int total = 0;
        if (!victory.RequirementSet->GetProgress(current, total)) {
            current = 0;
            total = 0;
        }
        m_VictoryProgress.emplace_back(victory.TeamId, victory.VictoryType,
                                      current, total);
        victory.RequirementSet->GetOnStateChanged().Unsubscribe(
            victory.RequirementSetEventHandle);
    }
    m_VictoryRequirements.clear();

    m_WinningTeam = team;
    m_WinningVictoryType = victory_index;
    GameCore::Context::Globals::GetGame()->GetSignals().TeamVictorious.Dispatch(
        GetWinningTeam(), victory_index);
    GameCore::Reporting::Event::Send(
        GameCore::Reporting::Event::Type(0x1c79a5d4),
        static_cast<int>(GetWinningTeam()), static_cast<int>(victory_index));
}

// Linux XP2 RVA 0x2a33ac0
GameCore::VictoryTypes VictoryManager::GetWinningVictoryType() const {
    return m_WinningVictoryType;
}

// Linux XP2 RVA 0x2a33ad0
GameEffects::RequirementSetReference VictoryManager::GetDefeatRequirements(
    GameCore::DefeatTypes defeat, GameCore::PlayerTypes player) {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Defeat> &
        definitions = GameCore::Definitions::GetDefeatDefinitions();
    const GameCore::Definition::Defeat * const definition =
        definitions.Find(static_cast<unsigned int>(defeat));
    if (definition) {
        const GameCore::DefeatTypes defeat_index =
            static_cast<GameCore::DefeatTypes>(definition->GetCollectionIndex());
        const auto it = std::find_if(m_DefeatRequirements.begin(), m_DefeatRequirements.end(),
            // Linux XP2 RVA 0x2a34690
            [player, defeat_index](const DefeatRequirement & entry) {
                return entry.PlayerId == player && entry.DefeatType == defeat_index;
            });
        if (it != m_DefeatRequirements.end()) {
            return it->RequirementSet;
        }
    }
    return GameEffects::RequirementSetReference();
}

// Linux XP2 RVA 0x2a33b80
GameEffects::RequirementSetReference VictoryManager::GetVictoryRequirements(
    GameCore::VictoryTypes victory, GameCore::TeamTypes team) {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> &
        definitions = GameCore::Definitions::GetVictoryDefinitions();
    const GameCore::Definition::Victory * const definition =
        definitions.Find(static_cast<unsigned int>(victory));
    if (definition) {
        const GameCore::VictoryTypes victory_index =
            static_cast<GameCore::VictoryTypes>(definition->GetCollectionIndex());
        const auto it = std::find_if(m_VictoryRequirements.begin(), m_VictoryRequirements.end(),
            // Linux XP2 RVA 0x2a346b0
            [team, victory_index](const VictoryRequirement & entry) {
                return entry.TeamId == team && entry.VictoryType == victory_index;
            });
        if (it != m_VictoryRequirements.end()) {
            return it->RequirementSet;
        }
    }
    return GameEffects::RequirementSetReference();
}

// Linux XP2 RVA 0x2a33c40
bool VictoryManager::GetVictoryProgress(GameCore::TeamTypes eTeam,
                                        GameCore::VictoryTypes eVictory,
                                        int & current, int & total) const {
    const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> &
        definitions = GameCore::Definitions::GetVictoryDefinitions();
    const GameCore::Definition::Victory * const definition =
        definitions.Find(static_cast<unsigned int>(eVictory));
    if (definition) {
        const GameCore::VictoryTypes victory_index =
            static_cast<GameCore::VictoryTypes>(definition->GetCollectionIndex());
        for (const VictoryRequirement & victory : m_VictoryRequirements) {
            if (victory.TeamId == eTeam && victory.VictoryType == victory_index) {
                if (!victory.RequirementSet->GetProgress(current, total)) {
                    current = 0;
                    total = 0;
                }
                return true;
            }
        }
        for (const auto & cache : m_VictoryProgress) {
            if (std::get<0>(cache) == eTeam && std::get<1>(cache) == victory_index) {
                current = std::get<2>(cache);
                total = std::get<3>(cache);
                return true;
            }
        }
    }
    current = 0;
    total = 0;
    return false;
}

// Linux XP2 RVA 0x2a33e00
void VictoryManager::HandleGlobalDefeat(GameCore::DefeatTypes defeatType) {
    GameCore::Player::Manager & kPlayerManager = GameCore::Player::Manager::GetInstance();
    for (VictoryRequirement & victory : m_VictoryRequirements) {
        victory.RequirementSet->GetOnStateChanged().Unsubscribe(
            victory.RequirementSetEventHandle);
    }
    m_VictoryRequirements.clear();

    const GameCore::Player::List & aliveMajors = kPlayerManager.GetAliveMajors();
    GameCore::Player::List livingPlayers(aliveMajors);
    for (GameCore::Player::Instance * player : livingPlayers) {
        HandlePlayerDefeat(player->GetID(), defeatType);
    }
}

// Linux XP2 RVA 0x2a340b0
void VictoryManager::Fill(GameCore::Game::VictoryProgressVector & kProgress) const {
    kProgress.clear();

    const GameCore::Player::Manager & kPlayerManager = GameCore::Player::Manager::GetInstance();
    const GameCore::Player::TeamMap & kTeams = kPlayerManager.GetTeamPlayersMap();
    for (auto kTeamItr = kTeams.begin(); kTeamItr != kTeams.end(); ++kTeamItr) {
        GameCore::TeamTypes eTeam = (*kTeamItr).first;
        const GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Victory> &
            victories = GameCore::Definitions::GetVictoryDefinitions();
        for (GameCore::Definition::Victory * def : victories) {
            if (!def) {
                continue;
            }
            GameCore::VictoryTypes eVictoryType =
                static_cast<GameCore::VictoryTypes>(def->GetCollectionIndex());
            for (const VictoryRequirement & victory : m_VictoryRequirements) {
                if (victory.TeamId == eTeam && victory.VictoryType == eVictoryType) {
                    int current;
                    int total;
                    if (!victory.RequirementSet->GetProgress(current, total)) {
                        current = 0;
                        total = 0;
                    }
                    kProgress.emplace_back(eTeam, eVictoryType, current, total);
                    break;
                }
            }
        }
    }
}

} // namespace GameCore::Game
