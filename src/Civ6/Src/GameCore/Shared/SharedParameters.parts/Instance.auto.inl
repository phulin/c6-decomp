#pragma once
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::SharedParameters {
inline AutoVariableString Instance::toString() const {
    AutoVariableString result;
    result.reserve(128);
    result.sprintf("uiModifiers: %u", uiModifiers);
    return result;
}
}
