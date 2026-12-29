#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "au/GameCore/AI/AiTargetText.cpp.h"

// Linux XP2 RVA 0x21a85f0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::AiTarget & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("Type %i at %i, %i", readFrom.TargetType, readFrom.Location.x, readFrom.Location.y);
    return saveTo;
}
