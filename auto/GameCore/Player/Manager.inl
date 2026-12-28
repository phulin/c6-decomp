#pragma once
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Manager.inl"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Map/Player/Visibility/Manager.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/InitializationParameters.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/ManagerTeams.inl"
#include "GameCore/Player/ManagerMinorIDs.inl"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/ManagerLocalPlayer.inl"
#include "Data/TypedVariantKeyedContainer.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Context/Globals.hpp"
#include "String/BasicT.hpp"
#include "GameCore/Diplomacy/Statement/FirstMeeting.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "Localization/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/CivilizationLevelTypes.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "GameCore/Reporting/ConfigurationEvent/Type.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Unit/Placement.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Functions.hpp"
#include "Platform/Memory.hpp"
#include "String/Functions.hpp"
namespace GameCore::Player {
inline bool Manager::ObserverCanSeePlayer(GameCore::PlayerTypes ePlayer) const {
    return m_eLocalObserver == ePlayer || static_cast<int>(m_eLocalObserver) == 1000;
}
}
namespace GameCore::Player {
inline GameCore::PlayerTypes Manager::GetLocalObserver() const {
    return m_eLocalObserver;
}
}
inline const GameCore::Player::IDList & GameCore::Player::Manager::GetWasEverAliveIDs() const { return m_aWasEverAlivePlayerIDs; }
inline const GameCore::Player::IDList & GameCore::Player::Manager::GetWasEverAliveMajorIDs() const { return m_aWasEverAliveMajorCivIDs; }
inline const GameCore::Player::List & GameCore::Player::Manager::GetWasEverAliveMinors() const { return m_aWasEverAliveMinorCivs; }
inline const GameCore::Player::List & GameCore::Player::Manager::GetAliveFreeCities() const { return m_aAliveFreeCityCivs; }
inline const GameCore::Player::List & GameCore::Player::Manager::GetAliveBarbarians() const { return m_aAliveBarbarianCivs; }
namespace GameCore::Player {
inline Instance* Manager::GetScratchPlayer(bool bInitialize) {
    Instance* player = m_aIDToPlayer[static_cast<int>(PlayerTypes::SCRATCH_PLAYER)];
    if (!player || bInitialize) {
        InitializationParameters params;
        params.m_ePlayer = PlayerTypes::SCRATCH_PLAYER;
        params.m_bIsScratch = true;
        player = InitializePlayer(params);
    }
    return m_aIDToPlayer[static_cast<int>(PlayerTypes::SCRATCH_PLAYER)];
}
}
namespace GameCore::Player {
inline void Manager::ReleaseScratchPlayer() {
    if (m_aIDToPlayer[static_cast<int>(PlayerTypes::SCRATCH_PLAYER)])
        UninitializePlayer(PlayerTypes::SCRATCH_PLAYER);
}
}
namespace GameCore::Player {
inline const Instance * Manager::GetValidPlayer(PlayerTypes ePlayer) const {
    return IsValid(ePlayer) ? m_aIDToPlayer[static_cast<int>(ePlayer)] : nullptr;
}
}
namespace GameCore::Player {
inline Instance * Manager::EditValidPlayer(PlayerTypes ePlayer) {
    return IsValid(ePlayer) ? m_aIDToPlayer[static_cast<int>(ePlayer)] : nullptr;
}
}
namespace GameCore::Player {
inline const int * Manager::GetPlayerToIndex() const {
    return m_aIDToIndex.data();
}
}
namespace GameCore::Player {
inline const PlayerTypes * Manager::GetPlayerToID() const {
    return m_aIDToID.data();
}
}
namespace GameCore::Player {
inline bool Manager::IsValid(PlayerTypes ePlayer) const {
    return IsValidRange(ePlayer) && m_aIDToIndex[static_cast<int>(ePlayer)] != -1;
}
}
namespace GameCore::Player {
inline bool Manager::IsFreeCities(PlayerTypes ePlayer) const {
    return IsValid(ePlayer) && GetPlayer(ePlayer).IsFreeCities();
}
}
namespace GameCore::Player {
inline int Manager::GetAliveMajorsCount() const {
    return static_cast<int>(m_aAliveMajorCivs.size());
}
}
namespace GameCore::Player {
inline int Manager::GetWasEverAliveCount() const {
    return static_cast<int>(m_aWasEverAlivePlayerIDs.size());
}
}
namespace GameCore::Player {
inline int Manager::GetAliveMinorsCount() const {
    return static_cast<int>(m_aAliveMinorCivs.size());
}
}
namespace GameCore::Player {
inline int Manager::GetWasEverAliveMajorsCount() const {
    return static_cast<int>(m_aWasEverAliveMajorCivs.size());
}
}
namespace GameCore::Player {
inline int Manager::GetWasEverAliveMinorsCount() const {
    return static_cast<int>(m_aWasEverAliveMinorCivs.size());
}
}
namespace GameCore::Player {
inline int Manager::GetAliveBarbariansCount() const {
    return static_cast<int>(m_aAliveBarbarianCivs.size());
}
}
namespace GameCore::Player {
inline const char* Manager::GetCivilizationName(PlayerTypes ePlayer) const {
    if (IsValid(ePlayer)) {
        const auto& config = Context::Globals::GetContext()->GetConfiguration();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(
            static_cast<uint>(config.GetPlayerConfiguration(static_cast<uint>(ePlayer)).GetCivilizationTypeID()));
        if (civilization) return civilization->GetTypeName();
    }
    return "Unknown Civ";
}
}
inline void GameCore::Player::Manager::CreateComponents() {}
namespace GameCore::Player {
inline List & Manager::EditTeamPlayers(TeamTypes eTeam) {
    return m_aTeamPlayersMap[eTeam];
}
}
namespace GameCore::Player {
inline bool Manager::SetLocalPlayerToObserver() {
    if (m_eLocalPlayer != PlayerTypes::NO_PLAYER) SetAsAI(m_eLocalPlayer);
    return true;
}
}
