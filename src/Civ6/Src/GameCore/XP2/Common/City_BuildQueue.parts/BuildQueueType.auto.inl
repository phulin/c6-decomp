#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::City {
inline AutoVariableString BuildQueueType::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("size=%i", GetSize());
    return text;
}
}
