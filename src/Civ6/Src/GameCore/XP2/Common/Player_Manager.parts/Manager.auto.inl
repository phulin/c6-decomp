#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_FirstMeeting.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/String/Common/String_Base.h"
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
