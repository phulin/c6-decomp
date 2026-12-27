#include "AutoVariableString.hpp"
#include "GameCore/AI/BarbarianKnowledge.hpp"
#include "au/GameCore/AI/BarbarianKnowledgeText.cpp.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x1ffd930
AutoVariableString BarbarianKnowledge::toString() const {
    AutoVariableString text;
    text.sprintf("Loc %d %d, Last Seen %d, Guard %d",
        m_campLocation.x, m_campLocation.y, m_turnsSinceObservation, m_guard);
    return text;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x1ffd8e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::BarbarianKnowledge & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
