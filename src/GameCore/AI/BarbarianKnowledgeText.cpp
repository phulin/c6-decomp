#include "AutoVariableString.hpp"
#include "GameCore/AI/BarbarianKnowledge.hpp"
#include "au/GameCore/AI/BarbarianKnowledgeText.cpp.h"

namespace GameCore::AI {



} // namespace GameCore::AI

// Linux XP2 RVA 0x1ffd8e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::BarbarianKnowledge & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
