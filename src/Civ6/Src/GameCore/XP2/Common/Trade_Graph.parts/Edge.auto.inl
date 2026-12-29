#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"

inline int GameCore::Trade::Edge::GetID() { return m_iID.get(); }

namespace GameCore::Trade {
inline GameCore::Trade::Edge & Edge::operator=(const GameCore::Trade::Edge & other) { return Assign(other); }
}
