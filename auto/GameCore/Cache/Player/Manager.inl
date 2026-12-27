#pragma once
#include "GameCore/Cache/Player/Manager.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Cache/Player/Instance.hpp"
#include "GameCore/Cache/Player/Manager.inl"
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
