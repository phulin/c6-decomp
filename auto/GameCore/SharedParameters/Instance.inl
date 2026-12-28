#pragma once
#include "GameCore/SharedParameters/Instance.hpp"
#include "GameCore/SharedParameters/Instance.inl"
#include "AutoVariableString.hpp"
namespace GameCore::SharedParameters {
inline AutoVariableString Instance::toString() const {
    AutoVariableString result;
    result.reserve(128);
    result.sprintf("uiModifiers: %u", uiModifiers);
    return result;
}
}
