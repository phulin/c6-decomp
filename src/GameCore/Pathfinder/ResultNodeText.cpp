#include "FixedPointT.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Pathfinder/ResultNode.hpp"
#include "au/GameCore/Pathfinder/ResultNodeText.cpp.h"

namespace GameCore::Pathfinder {



} // namespace GameCore::Pathfinder

// Linux XP2 RVA 0x2a53910
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Pathfinder::ResultNode & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
