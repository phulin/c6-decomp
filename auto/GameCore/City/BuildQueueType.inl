#pragma once
#include "GameCore/City/BuildQueueType.hpp"
#include "AutoVariableString.hpp"
namespace GameCore::City {
inline AutoVariableString BuildQueueType::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("size=%i", GetSize());
    return text;
}
}
