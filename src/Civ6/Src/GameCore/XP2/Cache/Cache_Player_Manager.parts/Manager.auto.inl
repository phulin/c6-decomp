#pragma once
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Manager.parts/Manager.inl"
namespace GameCore::Cache::Player {
inline const GameCore::Cache::Player::Instance & Manager::GetPlayer(GameCore::PlayerTypes ePlayer) const {
    return *m_aIDToPlayer[static_cast<int>(ePlayer)];
}
}
namespace GameCore::Cache::Player {
inline const GameCore::Cache::Player::Instance * Manager::GetValidPlayer(GameCore::PlayerTypes ePlayer) const {
    return IsValid(ePlayer) ? m_aIDToPlayer[static_cast<int>(ePlayer)] : nullptr;
}
}
namespace GameCore::Cache::Player {
inline const int * Manager::GetPlayerToIndex() const {
    return m_aIDToIndex.data();
}
}
namespace GameCore::Cache::Player {
inline void Manager::DeallocateInstance(GameCore::PlayerTypes ePlayer, GameCore::Cache::Player::Instance * pkInstance) {
    if (ePlayer == PlayerTypes::NO_PLAYER || !pkInstance) return;
    const int iIndex = m_aIDToIndex[static_cast<unsigned int>(ePlayer)];
    if (iIndex >= 0) {
        m_aIndexToPlayer[iIndex] = nullptr;
        m_aAllocatedPlayers[iIndex].reset();
    } else {
        delete pkInstance;
    }
    m_aIDToPlayer[static_cast<int>(ePlayer)] = nullptr;
    m_aIDToIndex[static_cast<unsigned int>(ePlayer)] = -1;
    m_aIDToID[static_cast<unsigned int>(ePlayer)] = PlayerTypes::NO_PLAYER;
}
}
namespace GameCore::Cache::Player {
inline PlayerTypes Manager::GetLocalPlayer() const { return m_eLocalPlayer; }
}
namespace GameCore::Cache::Player {
inline PlayerTypes Manager::GetLocalObserver() const { return m_eLocalObserver; }
}
namespace GameCore::Cache::Player {
inline Instance& Manager::EditPlayer(PlayerTypes ePlayer) { return *m_aIDToPlayer[static_cast<int>(ePlayer)]; }
}
namespace GameCore::Cache::Player {
inline bool Manager::ObserverCanSeePlayer(PlayerTypes ePlayer) const {
    return GetLocalObserver() == ePlayer || GetLocalObserver() == static_cast<PlayerTypes>(1000);
}
}
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"
namespace GameCore::Cache::Player {
inline bool Manager::IsInitialized() const {
    return m_bIsInitialized;
}
}
