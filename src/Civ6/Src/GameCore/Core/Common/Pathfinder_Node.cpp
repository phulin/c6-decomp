#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "au/GameCore/Pathfinder/ResultNodeText.cpp.h"

namespace GameCore::Pathfinder {

} // namespace GameCore::Pathfinder

// Linux XP2 RVA 0x2a53910
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Pathfinder::ResultNode & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
