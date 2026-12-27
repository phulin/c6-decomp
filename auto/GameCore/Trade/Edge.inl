#pragma once
#include "GameCore/Trade/Edge.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoArchive.hpp"
#include "GameCore/Player/Trade.hpp"
namespace GameCore::Trade {
inline FAutoArchive & Edge::GetAutoArchive() { return m_syncArchive; }
}
inline int GameCore::Trade::Edge::GetID() { return m_iID.get(); }
namespace GameCore::Trade {
inline void Edge::AttachAutoArchive() {
    m_syncArchive.SetID(Player::ComponentID(PlayerTypes::NO_PLAYER, m_iID.get(), Player::ComponentID::GAME_TRADEEDGE).GetBits());
}
}
namespace GameCore::Trade {
inline void Edge::AddNewPath(const PlotIndexArray & pathPlots) {
    m_vMostRecentPath.edit().clear();
    m_vMostRecentPath = pathPlots;
}
}
