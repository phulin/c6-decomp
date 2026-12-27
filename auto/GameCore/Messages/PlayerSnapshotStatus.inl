#pragma once
#include "GameCore/Messages/PlayerSnapshotStatus.hpp"
#include "GameCore/Messages/BaseMessage.inl"
namespace GameCore::Messages {
inline PlayerSnapshotStatus::PlayerSnapshotStatus(
    GameCore::PlayerTypes ePlayer, bool snapshotProcessed,
    GameCore::SnapshotTypes snapshotType, bool isHost)
    : BaseMessage(HashValue, GetInstanceName()),
      m_ePlayer(ePlayer),
      m_snapShotProcessed(snapshotProcessed),
      m_snapShotType(snapshotType),
      m_isHost(isHost) {}
}
