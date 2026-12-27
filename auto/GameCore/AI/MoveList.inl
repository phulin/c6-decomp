#pragma once
#include "GameCore/AI/MoveList.hpp"
namespace GameCore::AI {
inline MoveList::const_iterator MoveList::begin() const { return m_moves.begin(); }
}
namespace GameCore::AI {
inline MoveList::const_iterator MoveList::end() const { return m_moves.end(); }
}
