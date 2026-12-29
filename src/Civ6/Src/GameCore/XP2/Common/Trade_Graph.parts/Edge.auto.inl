#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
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
namespace GameCore::Trade {
inline GameCore::Trade::Edge & Edge::operator=(const GameCore::Trade::Edge & other) { return Assign(other); }
}
namespace GameCore::Trade {
inline bool Edge::IsValid() const {
    return m_iID != -1 && m_kFromVertex.get().IsValid() && m_kToVertex.get().IsValid();
}
}
