#pragma once
#include "GameCore/City/Operations/Build.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/City/Operations/Build.inl"
#include "GameCore/City/Operations/Operation.hpp"
#include "GameCore/City/Operations/XP2/Build.hpp"
namespace GameCore::City::Operations {
inline GameCore::City::Operations::Build::ClassParameters * Build::EditParameters(
    GameCore::City::Operations::Operation & kOperation) {
    return static_cast<ClassParameters *>(kOperation.pkParameters.get());
}
}
