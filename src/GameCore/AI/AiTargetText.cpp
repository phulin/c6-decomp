#include "AutoVariableString.hpp"
#include "GameCore/AI/AiTarget.hpp"

// Linux XP2 RVA 0x21a85f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::AiTarget & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("Type %i at %i, %i", readFrom.TargetType, readFrom.Location.x, readFrom.Location.y);
    return saveTo;
}
