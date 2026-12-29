#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
namespace GameCore::AI {
inline MoveList::const_iterator MoveList::begin() const { return m_moves.begin(); }
}
namespace GameCore::AI {
inline MoveList::const_iterator MoveList::end() const { return m_moves.end(); }
}
namespace GameCore::AI {
inline MoveList::iterator MoveList::begin() { return m_moves.begin(); }
}
namespace GameCore::AI {
inline MoveList::iterator MoveList::end() { return m_moves.end(); }
}
